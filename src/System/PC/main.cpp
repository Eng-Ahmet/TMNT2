#include "System/PC/PCLan.hpp"
#include "PCTypedefs.hpp"
#include "PCDebug.hpp"
#include "PCSpecific.hpp"
#include "PCSetting.hpp"
#include "PCPaths.hpp"
#include "PCFramework.hpp"

#include "System/Common/Configure.hpp"


// Ask hybrid GPU drivers to select their high performance adapter.
extern "C"
{
    __declspec(dllexport) unsigned long NvOptimusEnablement = 1;
    __declspec(dllexport) int AmdPowerXpressRequestHighPerformance = 1;
}

//#define VLDCHECK

#ifdef VLDCHECK
#include "vld.h"
#endif /* VLDCHECK */


int32 APIENTRY
_tWinMain(
    _In_     HINSTANCE	hInstance,
    _In_opt_ HINSTANCE	hPrevInstance,
    _In_     LPTSTR		lpCmdLine,
    _In_     int32		iCmdShow
)
{
#ifdef VLDCHECK    
    VLDEnable();
#endif /* VLDCHECK */

    // Let Windows report physical pixels even on mixed-DPI desktops.
    using SetDpiContext = BOOL (WINAPI*)(HANDLE);
    auto dpi = reinterpret_cast<SetDpiContext>(
        GetProcAddress(GetModuleHandleW(L"user32.dll"), "SetProcessDpiAwarenessContext"));
    if (!dpi || !dpi(reinterpret_cast<HANDLE>(static_cast<INT_PTR>(-4)))) SetProcessDPIAware();
    if (!PCPaths::EnterGameDirectory())
    {
        MessageBoxW(nullptr,L"Cannot open the game data folder. Check the game location or -afspath.",
                    L"TMNT 2",MB_OK|MB_ICONERROR);
        return EXIT_FAILURE;
    }
    bool bEnableDebug = false;
    for (int32 i = 1; i < __argc; ++i)
    {
        if (__argv[i] && (std::strcmp(__argv[i], "-dbg") == 0))
            bEnableDebug = true;
    };

#if defined(_DEBUG)
    bEnableDebug = true;
#endif

    if (bEnableDebug)
        CPCDebug::Initialize();
    else
        CDebug::Fatal = CPCDebug::Fatal;

    CConfigure::SetLaunchMode(TYPEDEF::CONFIG_LAUNCH_NORMAL);
    CConfigure::InitArgs(__argc, __argv);

    CPCSetting::Initialize();
    CPCSpecific::m_hInstance = hInstance;
    
    bool bResult = CPCFramework::StartAndRun();

    CPCSetting::Terminate();

    if (bEnableDebug)
        CPCDebug::Terminate();
    else
        CDebug::Fatal = nullptr;

    if (Lan::ExitCode()) return Lan::ExitCode();
    return (bResult ? EXIT_SUCCESS : EXIT_FAILURE);
};
