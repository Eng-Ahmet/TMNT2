#pragma once
#include "SceneQA.hpp"
#include <cstdio>
#include <cstdlib>
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
#include <direct.h>
#include <cwchar>

#endif

namespace TrainingQA
{
    inline bool Enabled()
    {
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
        static const bool enabled = [] {
            if (!SceneQA::Enabled() || !CConfigure::CheckArg("trainingqa")) return false;
            wchar_t cwd[1024];
            const wchar_t suffix[] = L"\\UltraAudit\\game";
            const size_t n = std::wcslen(suffix);
            return _wgetcwd(cwd,1024) && std::wcslen(cwd)>=n &&
                !_wcsicmp(cwd+std::wcslen(cwd)-n,suffix);
        }();
        return enabled;
#else
        return false;
#endif
    }

    inline bool Jump()
    {
        static const bool test=Enabled() && CConfigure::CheckArg("jumpqa");
        return test;
    }

    inline bool RosterLan()
    {
        static const bool test=Enabled() && CConfigure::CheckArg("lanqa") && std::getenv("TMNT_QA_ROSTER");
        return test;
    }
    inline bool Catalog()
    {
        static const bool test=Enabled() && CConfigure::CheckArg("catalogqa");
        return test;
    }
    inline bool Gauntlet()
    {
        static const bool test=Catalog() && CConfigure::CheckArg("waveqa");
        return test;
    }
    inline bool Viewer()
    {
        static const bool test=Catalog() && CConfigure::CheckArg("viewerqa");
        return test;
    }
    inline int& Visits() { static int v=0;return v; }

    inline bool Entities()
    {
        static const bool test=Enabled() && CConfigure::CheckArg("entityqa");
        return test;
    }
    inline bool Strikes()
    {
        static const bool test=Entities() && CConfigure::CheckArg("strikeqa");
        return test;
    }
    struct StrikeSample
    {
        int frame=-45,index=0,range=0,window=0,frames=0,contact=0,damage=0,shots=0,effects=0,sleep=0,bind=0,thrown=0,phase=0,warp=0;
        bool active=false,done=false;
        char clip[64]={},actual[64]={};
    };
    inline StrikeSample& Sample(){static StrikeSample s;return s;}
    inline int Slot(const char* key,int fallback)
    {
        const auto* v=std::getenv(key);
        return Entities() && v?std::atoi(v):fallback;
    }
    inline int& Replay(){ static int frame=-1;return frame; }
    inline int Photo()
    {
        if (!Entities() || Strikes() || Replay()<0 || Replay()>=90) return -1;
        return Replay()<60 ? 0:1;
    }

    inline bool Coop()
    {
        static const bool active = Enabled() && CConfigure::CheckArg("coopqa");
        return active;
    }

    inline bool FullRace()
    {
        static const bool full = Enabled() && CConfigure::CheckArg("raceqa") &&
            std::getenv("TMNT_QA_FULL_RACE")!=nullptr;
        return full;
    }

    inline bool MapSweep()
    {
        static const bool active = Enabled() && CConfigure::CheckArg("mapqa");
        return active;
    }

    inline int FirstMap()
    {
        int first = 0;
        if (FILE* f = std::fopen("map-start.txt", "r"))
        {
            if (std::fscanf(f, "%d", &first) != 1) first = 0;
            std::fclose(f);
        }
        return first;
    }

    struct Run { int map = 0, frames = -1; bool captured = false; int menu=-1; bool selected=false, returned=false; };
    inline Run& State() { static Run run; return run; }
}
