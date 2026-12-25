#include "EditionArt.hpp"
#include "PCTypedefs.hpp"
#include "resources.hpp"
#include "System/Common/Configure.hpp"
#include "rwcore.h"
// Only WIC 1.0 is needed. The legacy DirectX SDK precedes the Windows SDK
// in this target and its DXGI headers lack the newer JPEG/D2D declarations.
#pragma push_macro("_WIN32_WINNT")
#undef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
struct DXGI_JPEG_AC_HUFFMAN_TABLE;
struct DXGI_JPEG_DC_HUFFMAN_TABLE;
struct DXGI_JPEG_QUANTIZATION_TABLE;
#include <wincodec.h>
#pragma pop_macro("_WIN32_WINNT")
#include <bcrypt.h>
#include <cstring>

#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "bcrypt.lib")

namespace
{
    struct Resource
    {
        const BYTE* bytes = nullptr;
        DWORD size = 0;
        explicit Resource(int id)
        {
            HMODULE module = GetModuleHandleW(nullptr);
            HRSRC res = FindResourceW(module, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10));
            if (!res) return;
            bytes = static_cast<const BYTE*>(LockResource(LoadResource(module, res)));
            if (bytes) size = SizeofResource(module, res);
        }
    };

    // Decode the embedded PNG directly to RenderWare RGBA. No temporary file
    // and no separate dependency on the installed version of the image ZIP.
    RwImage* Decode(int id, UINT width, UINT height)
    {
        const Resource png(id);
        if (!png.size) return nullptr;
        const HRESULT init = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
        if (FAILED(init) && init != RPC_E_CHANGED_MODE) return nullptr;
        IWICImagingFactory* factory = nullptr;
        IWICStream* stream = nullptr;
        IWICBitmapDecoder* decoder = nullptr;
        IWICBitmapFrameDecode* frame = nullptr;
        IWICFormatConverter* converter = nullptr;
        RwImage* image = nullptr;
        UINT w = 0, h = 0;
        if (SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,IID_PPV_ARGS(&factory))) &&
            SUCCEEDED(factory->CreateStream(&stream)) &&
            SUCCEEDED(stream->InitializeFromMemory(const_cast<BYTE*>(png.bytes),png.size)) &&
            SUCCEEDED(factory->CreateDecoderFromStream(stream,nullptr,WICDecodeMetadataCacheOnLoad,&decoder)) &&
            SUCCEEDED(decoder->GetFrame(0,&frame)) && SUCCEEDED(frame->GetSize(&w,&h)) &&
            w == width && h == height && SUCCEEDED(factory->CreateFormatConverter(&converter)) &&
            SUCCEEDED(converter->Initialize(frame,GUID_WICPixelFormat32bppRGBA,WICBitmapDitherTypeNone,
                                           nullptr,0.0,WICBitmapPaletteTypeCustom)))
        {
            image = RwImageCreate(w,h,32);
            if (image && (!RwImageAllocatePixels(image) ||
                FAILED(converter->CopyPixels(nullptr,RwImageGetStride(image),h*RwImageGetStride(image),RwImageGetPixels(image)))))
            {
                RwImageDestroy(image);
                image = nullptr;
            }
        }
        if (converter) converter->Release();
        if (frame) frame->Release();
        if (decoder) decoder->Release();
        if (stream) stream->Release();
        if (factory) factory->Release();
        if (SUCCEEDED(init)) CoUninitialize();
        return image;
    }

    bool Digest(BYTE* data, DWORD size, BYTE (&out)[32])
    {
        BCRYPT_ALG_HANDLE alg = nullptr;
        if (BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,0) < 0) return false;
        BCRYPT_HASH_HANDLE hash = nullptr;
        bool ok = BCryptCreateHash(alg,&hash,nullptr,0,nullptr,0,0) >= 0 &&
                  BCryptHashData(hash,data,size,0) >= 0 &&
                  BCryptFinishHash(hash,out,sizeof(out),0) >= 0;
        if (hash) BCryptDestroyHash(hash);
        BCryptCloseAlgorithmProvider(alg,0);
        return ok;
    }

    DWORD Word(const BYTE* data)
    {
        DWORD n;
        std::memcpy(&n,data,sizeof(n));
        return n;
    }
}

RwImage* EditionArt::Portrait(int slot)
{
    return slot>=0 && slot<12 ? Decode(IDR_CARD_FIRST+slot,512,896) : nullptr;
}

RwImage* EditionArt::Material(int sheet)
{
    return sheet>=0 && sheet<5 ? Decode(IDR_MATERIAL_FIRST+sheet,1254,1254) : nullptr;
}

void EditionArt::ApplyPackage(void* buffer, unsigned int size)
{
    if (!buffer || size<64 || std::memcmp(buffer,"LPAC",4) ||
        !CConfigure::CheckArg("detail2x") || CConfigure::CheckArg("native") ||
        CConfigure::CheckArg("originalskins")) return;

    static const Resource table(IDR_PACKAGE_CURVES);
    const unsigned int header = 4+20*256;
    if (table.size<header || std::memcmp(table.bytes,"LP01",4)) return;
    BYTE* bytes = static_cast<BYTE*>(buffer);
    BYTE digest[32];
    DWORD hashedSize = 0;
    const BYTE* record = table.bytes+header;
    const BYTE* end = table.bytes+table.size;
    while (end-record>=40)
    {
        const DWORD count = Word(record+4);
        const BYTE* ranges = record+40;
        if (count>static_cast<DWORD>(end-ranges)/12) return;
        const DWORD length = Word(record);
        // ADX can report a full final sector, even though AFS records the
        // unpadded member length. Hash only the exact, indexed content.
        if (length>=64 && length<=size && (length==size || (size-length<2048 && size%2048==0)))
        {
            if (hashedSize!=length && !Digest(bytes,length,digest)) return;
            hashedSize = length;
            if (std::memcmp(record+8,digest,32)==0)
            {
                // Refuse the whole package before touching a single byte if
                // any range is outside the verified LPAC or overlaps another.
                DWORD previous = 64;
                for (DWORD i=0;i<count;++i)
                {
                    const BYTE* r = ranges+i*12;
                    const DWORD off = Word(r), n = Word(r+4);
                    if (off<previous || off>length || n>(length-off)/4 || Word(r+8)>=20) return;
                    previous=off+n*4;
                }
                for (DWORD i=0;i<count;++i)
                {
                    const BYTE* r = ranges+i*12;
                    const BYTE* curve = table.bytes+4+Word(r+8)*256;
                    BYTE* pixel = bytes+Word(r);
                    const DWORD n = Word(r+4);
                    for (DWORD j=0;j<n;++j,pixel+=4)
                    {
                        if (!pixel[3]) continue;
                        for (unsigned int c=0;c<3;++c) pixel[c]=curve[pixel[c]];
                    }
                }
                OUTPUT("[Edition] LPAC bytes=%u buffer=%u upgraded=%u\n",length,size,count);
                return;
            }
        }
        record=ranges+count*12;
    }
    OUTPUT("[Edition] LPAC unchanged buffer=%u\n",size);
}
