#pragma once
namespace RemotePlay
{
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
    bool Start();
    bool Hosting();
    void AllowInput(bool allow);
    unsigned int ReadPad(unsigned port);
    void Present();
    void ReleaseVideo();
    void Stop();
#else
    inline bool Start() { return false; }
    inline bool Hosting() { return false; }
    inline void AllowInput(bool) {}
    inline unsigned int ReadPad(unsigned) { return 0; }
    inline void Present() {}
    inline void Stop() {}
#endif
}
