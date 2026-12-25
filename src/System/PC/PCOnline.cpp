#include "System/PC/PCLan.hpp"
#include "PCOnline.hpp"
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
#include "PCSpecific.hpp"
#include "System/Common/Configure.hpp"
#include <d3d9.h>
#include <cstdio>
#include <cstring>
#include <vector>

// The game has no network listener. The local Rust host owns the room,
// receives game pixels only and sends one controller bitmap per update.
namespace RemotePlay
{
    namespace
    {
        HANDLE channel = INVALID_HANDLE_VALUE;
        bool hosting = false, allowed = false;
        DWORD lastKeys = 0, lastFrame = 0;
        unsigned short keys = 0, width = 960, height = 540;
        IDirect3DSurface9 *resolved = nullptr, *scaledSurface = nullptr, *staging = nullptr;
        std::vector<unsigned char> buffer;
        DWORD offset = 0;

        void ReleaseSurfaces()
        {
            if (resolved) resolved->Release();
            if (scaledSurface) scaledSurface->Release();
            if (staging) staging->Release();
            resolved = scaledSurface = staging = nullptr;
        }

        bool Send(const void* data, DWORD size, DWORD& sent)
        {
            if (WriteFile(channel, data, size, &sent, nullptr)) return true;
            if (GetLastError() != ERROR_NO_DATA) Stop();
            sent = 0;
            return false;
        }

        bool Capture(IDirect3DDevice9* device, IDirect3DSurface9* back)
        {
            D3DSURFACE_DESC d = {};
            if (FAILED(back->GetDesc(&d)) ||
                (d.Format != D3DFMT_X8R8G8B8 && d.Format != D3DFMT_A8R8G8B8)) return false;
            auto* src = back;
            if (d.MultiSampleType != D3DMULTISAMPLE_NONE)
            {
                if (!resolved && FAILED(device->CreateRenderTarget(d.Width, d.Height, d.Format,
                    D3DMULTISAMPLE_NONE, 0, FALSE, &resolved, nullptr))) return false;
                if (FAILED(device->StretchRect(src, nullptr, resolved, nullptr, D3DTEXF_NONE))) return false;
                src = resolved;
            }
            if (d.Width != width || d.Height != height)
            {
                if (!scaledSurface && FAILED(device->CreateRenderTarget(width, height, d.Format,
                    D3DMULTISAMPLE_NONE, 0, FALSE, &scaledSurface, nullptr))) return false;
                if (FAILED(device->StretchRect(src, nullptr, scaledSurface, nullptr, D3DTEXF_LINEAR))) return false;
                src = scaledSurface;
            }
            if (!staging && FAILED(device->CreateOffscreenPlainSurface(width,height,d.Format,
                D3DPOOL_SYSTEMMEM,&staging,nullptr))) return false;
            if (FAILED(device->GetRenderTargetData(src, staging))) return false;
            D3DLOCKED_RECT lock = {};
            if (FAILED(staging->LockRect(&lock, nullptr, D3DLOCK_READONLY))) return false;
            buffer.resize(width * height * 4);
            for (unsigned y = 0; y < height; ++y)
                std::memcpy(&buffer[y*width*4], static_cast<const unsigned char*>(lock.pBits)+lock.Pitch*y, width*4);
            staging->UnlockRect();
            offset = 0;
            return true;
        }
    }

    void ReleaseVideo() { ReleaseSurfaces(); }

    bool Start()
    {
        if (Lan::Start()) { hosting = true; return true; }
        char id[33] = {};
        if (GetEnvironmentVariableA("TMNT_GAME_PIPE", id, sizeof(id)) != 32 ||
            std::strspn(id, "0123456789abcdef") != 32) return false;
        SetEnvironmentVariableA("TMNT_GAME_PIPE", nullptr);
        char name[80];
        std::snprintf(name, sizeof(name), "\\\\.\\pipe\\tmnt-%s", id);
        channel = CreateFileA(name, GENERIC_READ|GENERIC_WRITE, 0, nullptr, OPEN_EXISTING,
            SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION, nullptr);
        if (channel == INVALID_HANDLE_VALUE) return false;
        DWORD mode = PIPE_READMODE_BYTE | PIPE_NOWAIT, sent = 0;
        if (CConfigure::CheckArg("guestqhd")) { width = 2560; height = 1440; }
        const unsigned short size[] = {width, height};
        if (!SetNamedPipeHandleState(channel, &mode, nullptr, nullptr) ||
            !Send(size, sizeof(size), sent) || sent != sizeof(size))
        {
            Stop();
            return false;
        }
        OUTPUT("[Online] Controller 2 registered, guest video %ux%u\n", width, height);
        hosting = true;
        return true;
    }

    bool Hosting() { return hosting; }
    void AllowInput(bool allow) { allowed = allow; keys = 0; }

    unsigned int ReadPad(unsigned port)
    {
        if (Lan::Active()) return allowed ? Lan::Pad(port) : 0;
        if (channel == INVALID_HANDLE_VALUE) return 0;
        DWORD available = 0;
        if (!PeekNamedPipe(channel, nullptr, 0, nullptr, &available, nullptr)) { Stop(); return 0; }
        unsigned short pressed = 0;
        if (available >= 2)
        {
            unsigned short data[128];
            DWORD count = 0;
            if (!ReadFile(channel, data, Min(available & ~1ul, DWORD(sizeof(data))), &count, nullptr))
                return 0;
            for (DWORD i = 0; i < count/2; ++i)
            {
                if ((keys ^ data[i]) & 0x8000)
                    OUTPUT("[Online] Guest %s\n", (data[i] & 0x8000) ? "connected" : "disconnected");
                keys = data[i];
                pressed |= keys;
            }
            lastKeys = GetTickCount();
        }
        if (GetTickCount() - lastKeys > 400) keys = 0;
        if (!allowed || !(keys & 0x8000)) return 0;
        return (keys | pressed) & 0x2eff;
    }

    void Present()
    {
        if (channel == INVALID_HANDLE_VALUE) return;
        // Never block the simulation on a slow client. Finish a partial
        // frame before starting another, even if the guest disconnects.
        if (offset >= buffer.size())
        {
            DWORD now = GetTickCount();
            if (!(keys & 0x8000) || now - lastFrame < 33) return;
            lastFrame = now;
            auto* device = static_cast<IDirect3DDevice9*>(RwD3D9GetCurrentD3DDevice());
            IDirect3DSurface9* back = nullptr;
            if (!device || FAILED(device->GetBackBuffer(0,0,D3DBACKBUFFER_TYPE_MONO,&back))) return;
            bool ok = Capture(device, back);
            back->Release();
            if (!ok) { ReleaseSurfaces(); return; }
        }
        DWORD sent = 0;
        if (Send(&buffer[offset], DWORD(buffer.size())-offset, sent)) offset += sent;
    }

    void Stop()
    {
        Lan::Stop();
        if (channel != INVALID_HANDLE_VALUE) CloseHandle(channel);
        channel = INVALID_HANDLE_VALUE;
        keys = 0;
        offset = 0;
        buffer.clear();
        ReleaseSurfaces();
    }
}
#endif
