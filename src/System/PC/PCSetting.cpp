#include "PCSetting.hpp"
#include "PCPaths.hpp"
#include "System/Common/TrainingQA.hpp"
#include "PCSpecific.hpp"
#include "PCGraphicsDevice.hpp"

#include "System/Common/Configure.hpp"


/*static*/ const PC::VIDEOMODE CPCSetting::VIDEOMODE_DEFAULT = { 640, 480, 32 };
/*static*/ PC::VIDEOMODE CPCSetting::m_videomode;
/*static*/ bool CPCSetting::m_bWindowMode;
/*static*/ bool CPCSetting::m_bDesktop;


/*static*/ void CPCSetting::Initialize(void)
{
    m_videomode = VIDEOMODE_DEFAULT;
#ifdef _DEBUG    
    m_bWindowMode = true;
#else
    m_bWindowMode = CConfigure::CheckArg("wnd");
#endif    

    Load();
    m_bDesktop = CConfigure::CheckArg("desktop") ||
        (!CConfigure::CheckArg("wnd") && !CConfigure::CheckArg("qhd") && !TrainingQA::MapSweep());
    if (m_bDesktop)
        m_bWindowMode = true;
    else if (CConfigure::CheckArg("qhd"))
        m_videomode = {2560,1440,32};
    else if (TrainingQA::MapSweep()) m_videomode = {1280,720,32};
};


/*static*/ void CPCSetting::Terminate(void)
{
    if (!m_bDesktop && !CConfigure::CheckArg("qhd") && !TrainingQA::MapSweep()) Save();
};


/*static*/ void CPCSetting::Load(void)
{
    std::wstring path=GetIniPath();
    if (path.empty()) return;
    if (GetFileAttributesW(path.c_str())==INVALID_FILE_ATTRIBUTES)
        path=path.substr(0,path.find_last_of(L"\\/")+1)+L"TMNT2.ini";

    m_videomode.w=GetPrivateProfileIntW(L"SCREEN",L"WIDTH",640,path.c_str());
    m_videomode.h=GetPrivateProfileIntW(L"SCREEN",L"HEIGHT",480,path.c_str());
    m_videomode.d=GetPrivateProfileIntW(L"SCREEN",L"DEPTH",32,path.c_str());
};


/*static*/ void CPCSetting::Save(void)
{
    const std::wstring path=GetIniPath();
    if (path.empty()) return;
    WritePrivateProfileStringW(L"SCREEN",L"WIDTH",std::to_wstring(m_videomode.w).c_str(),path.c_str());
    WritePrivateProfileStringW(L"SCREEN",L"HEIGHT",std::to_wstring(m_videomode.h).c_str(),path.c_str());
    WritePrivateProfileStringW(L"SCREEN",L"DEPTH",std::to_wstring(m_videomode.d).c_str(),path.c_str());
};


/*static*/ std::wstring CPCSetting::GetIniPath()
{
    const std::wstring module=PCPaths::ModuleFile();
    if (module.empty()) return {};
    return module.substr(0,module.find_last_of(L'.'))+L".ini";
};
