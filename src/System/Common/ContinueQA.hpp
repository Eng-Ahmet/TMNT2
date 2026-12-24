#pragma once
#include "SceneQA.hpp"
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
#include <direct.h>
#include <cwchar>
#endif

// Observe the menu and controller state. No synthetic sequence changes,
// save mutations, unlock flags or cursor assignments for this route.
namespace ContinueQA
{
    inline bool Requested()
    {
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
        if (!SceneQA::Roster() || SceneQA::Faces() || !CConfigure::CheckArg("continueqa") ||
            CConfigure::CheckArg("enemyqa") || CConfigure::CheckArg("galleryqa")) return false;
        wchar_t cwd[1024];
        const wchar_t suffix[]=L"\\UltraAudit\\game";
        const size_t n=std::wcslen(suffix);
        return _wgetcwd(cwd,1024) && std::wcslen(cwd)>=n &&
               !_wcsicmp(cwd+std::wcslen(cwd)-n,suffix);
#else
        return false;
#endif
    }

    inline bool Enabled() { static const bool enabled=Requested(); return enabled; }
    struct Drawn
    {
        int frame=-1, picked=-1, id=-1;
        float width=0, height=0, y=0;
        bool modal=false;
    };
    struct Run
    {
        int menu=-1, highlighted=-1, enter=-1, joined=-1;
        bool continued=false, failed=false;
        Drawn drawn, reference;
        int matched=0, naturalFour=-1;
    };
    inline Run& State() { static Run run; return run; }

    // MeasureScene increments Frame after the current card has been drawn.
    // The preview changes only the presentation for one frame per team size.
    inline int Expected(int frame)
    {
        // Leave time after each D3D readback for an ordinary freshly drawn frame.
        constexpr int sample[]={478,498,538,578,616};
        for (int i=0;i<5;++i) if (sample[i]==frame) return i;
        return -1;
    }

    inline bool Preview()
    {
        return Enabled() && SceneQA::Scene()==2 && Expected(SceneQA::Frame()+1)>=0;
    }

    inline void Observe(int frame,int picked,int id,float width,float height,float y,bool modal)
    {
        State().drawn={frame,picked,id,width,height,y,modal};
    }
}
