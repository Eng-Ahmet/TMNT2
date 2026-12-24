#pragma once

#include "SceneQA.hpp"
#include <direct.h>
#include <cwchar>

// Release capture only. Never enter a viewer from a normal installation, or
// combine input from this run with the roster, enemy or gameplay replays.
namespace GalleryQA
{
    inline int Requested()
    {
        if (!SceneQA::Enabled() || !CConfigure::CheckArg("galleryqa") ||
            SceneQA::Roster() || CConfigure::CheckArg("enemyqa")) return 0;
        wchar_t cwd[1024];
        const wchar_t suffix[]=L"\\UltraAudit\\game";
        const size_t n=std::wcslen(suffix);
        if (!_wgetcwd(cwd,1024) || std::wcslen(cwd)<n ||
            _wcsicmp(cwd+std::wcslen(cwd)-n,suffix)) return 0;
        if (CConfigure::CheckArg("galleryall")) return 1;
        const char* label=nullptr;
        if (!CConfigure::CheckArgValue("galleryid",&label) || !label) return 0;
        if (!std::strcmp(label,"1")) return 1;   // Leonardo
        if (!std::strcmp(label,"6")) return 6;   // Casey
        if (!std::strcmp(label,"22")) return 22; // Hun
        return 0;
    }
    inline int First(){ static const int id=Requested(); return id; }
    inline bool Enabled(){ return First()!=0; }
    inline bool All(){ static const bool all=Enabled() && CConfigure::CheckArg("galleryall"); return all; }
    constexpr int finalViewer=39, expectedPages=295;

    struct Run
    {
        int draws=0, captures=0;
        int viewer=1, sheet=0, lastCapture=0;
        bool advance=false, switching=false;
        bool entered=false, mismatch=false, ready=false, closed=false;
    };
    inline Run& State(){ static Run run; return run; }
    inline int Viewer(){ return All() ? State().viewer : First(); }
    inline int Sheet(){ return All() ? State().sheet : (Viewer()==6 ? 8 : 0); }
    // Called only during PHASE_RUN. An acknowledged GPU readback advances the
    // cursor once. The normal viewer lifecycle unloads a finished dictionary.
    inline bool Update(int32& cursor,int count)
    {
        auto& run=State();
        if (!run.advance || run.closed) return false;
        run.advance=false;
        run.ready=false;
        run.draws=0;
        if (run.sheet+1<count)
        {
            cursor=++run.sheet;
            return false;
        }
        run.switching=true;
        return true;
    }

    inline bool NextViewer()
    {
        auto& run=State();
        if (!All() || !run.switching || run.viewer>=finalViewer) return false;
        ++run.viewer;
        run.sheet=0;
        run.switching=false;
        return true;
    }
    inline void Presented(int viewer,int sheet)
    {
        auto& run=State();
        if (run.switching || run.closed) return;
        if (!run.entered || Viewer()!=viewer || Sheet()!=sheet)
        {
            run.mismatch=true;
            return;
        }
        run.ready=true;
        ++run.draws;
    }
}
