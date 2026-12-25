#pragma once

#include "PCTypedefs.hpp"


class CPCSetting
{
public:
    static const PC::VIDEOMODE VIDEOMODE_DEFAULT;
    static PC::VIDEOMODE m_videomode;
    static bool m_bWindowMode;
    static bool m_bDesktop;

public:
    static void Initialize(void);
    static void Terminate(void);
    static void Load(void);
    static void Save(void);
    static std::wstring GetIniPath();
};
