#pragma once
#include "System/Common/Configure.hpp"
#include <cstring>
namespace SceneQA {
    inline bool Enabled() { static const bool active=CConfigure::CheckArg("sceneqa"); return active; }
    inline bool Faces(){ static const bool active=Enabled() && CConfigure::CheckArg("faceqa"); return active; }
    inline bool Roster(){ static const bool active=Enabled() && (Faces() || CConfigure::CheckArg("rosterqa")); return active; }
    inline int FaceRow(){ static const int row=CConfigure::CheckArg("facerow2") ? 2 : CConfigure::CheckArg("facerow1") ? 1 : 0; return row; }
    inline int RosterStart(){ return Faces() ? 180 : 480; }

    // Request a view only after the actual player has switched and is idle.
    // The D3D frame readback consumes the request after a successful map draw.
    struct FaceRun
    {
        enum View { GAME, BODY, FRONT, ANGLE, COUNT };
        int slot=0, view=GAME, settled=0;
        int id=-1;
        bool ready=false, invalidRoster=false;
    };
    inline FaceRun& Face(){ static FaceRun run; return run; }
    inline int& Scene(){ static int scene=0; return scene; }
    inline int& Frame(){ static int frame=0; return frame; }
    inline void Loaded(const char* set)
    {
        if (!Enabled()) return;
        int scene=!std::strcmp(set,"Title") ? 1 : !std::strcmp(set,"charselect") ? 2 :
                  !std::strcmp(set,"area_common") ? 3 : !std::strcmp(set,"maptex") ? 4 : 0;
        if (scene>Scene()){ Scene()=scene; Frame()=0; }
    }
}
