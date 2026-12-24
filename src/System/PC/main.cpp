#include "PCTypedefs.hpp"
#include "PCDebug.hpp"
#include "PCSpecific.hpp"
#include "PCSetting.hpp"
#include "PCFramework.hpp"

#include "System/Common/Configure.hpp"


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

    SetProcessDPIAware();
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

    return (bResult ? EXIT_SUCCESS : EXIT_FAILURE);
};