#pragma once

#include "Game/Component/Player/PlayerID.hpp"


//
//  Per-character carry (lift) attachment configuration for the four expansion characters.
//
//  WHY THIS EXISTS
//  ---------------
//  Turtles carry objects at `liftinfo.m_vPosition = world position of bone 3` (their LEFT HAND),
//  because their Nage* motion set raises the hands overhead. The expansion characters reuse enemy rigs
//  that have NO "carry overhead" animation, so the hand bone stays at waist height while carrying.
//  Their anchor is therefore derived from each character's OWN skeleton instead:
//
//      anchor = world position of the HEAD bone (animated -> follows lean / jump / turn)
//               + fAboveHeadBone (up axis)
//
//  fAboveHeadBone = (top of head mesh - head joint) + clearance
//
//  Numbers were measured offline from the bind pose in TMNT.DAT (see .agent/carry-system.md and
//  scratch/dump_skeleton.ps1 for the parser):
//
//      character   head bone   head joint Y   mesh top Y   (top-joint)   clearance   fAboveHeadBone
//      Shredder    id 10       2.040          2.388        0.348         0.152       0.500
//      Usagi       id 10       1.244          1.899 (ears) 0.655         0.121       0.776
//      Elite Guard id 10       1.715          1.959 (hat)  0.244         0.124       0.368
//      Hun         id 11       2.554          2.787        0.233         0.177       0.410
//
//  Clearance = 6.3% of the character height. That ratio comes from the Raphael reference rig:
//  shoulder(1.322) + 0.85 * arm length(0.535) = 1.777 overhead reach vs head top 1.671 -> 0.106 / 1.671.
//  (Mesh top = max bind-pose vertex Y minus min vertex Y, i.e. feet at 0.)
//
namespace CarryConfig
{
    struct ENTRY
    {
        PLAYERID::VALUE m_idPlayer;
        int32           m_idHeadBone;
        float           m_fAboveHeadBone;        // vertical offset above head bone when carrying a CHARACTER
        float           m_fGimmickAboveHead;     // vertical offset above head bone when carrying a GIMMICK (gimmick adds fOffsetH)
        bool            m_bHasNativeLiftMotion;  // enemy rig owns a Nage1 grab motion with a THROW-type hit
    };

    static const ENTRY s_aEntry[] =
    {
        { PLAYERID::ID_HOMELANDER,  10, 0.450f, 0.280f, true  },    // Shredder
        { PLAYERID::ID_USAGI,       10, 0.550f, 0.320f, false },    // Usagi (ears)
        { PLAYERID::ID_ELITE_GUARD, 10, 0.380f, 0.280f, false },    // Elite Guard (kasa hat)
        { PLAYERID::ID_HUN,         11, 0.400f, 0.280f, true  },    // Hun
    };

    static inline const ENTRY* Find(PLAYERID::VALUE idPlayer)
    {
        for (int32 i = 0; i < static_cast<int32>(sizeof(s_aEntry) / sizeof(s_aEntry[0])); ++i)
        {
            if (s_aEntry[i].m_idPlayer == idPlayer)
                return &s_aEntry[i];
        };

        return nullptr;
    };
};
