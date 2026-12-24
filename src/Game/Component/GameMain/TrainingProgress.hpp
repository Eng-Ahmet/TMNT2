#pragma once
#include "Training.hpp"
#include "Game/Component/GameData/GameData.hpp"

namespace Training
{
    // One award per defeated form. Do not write expansion IDs to save arrays.
    inline AREAID::VALUE BossArea(int enemy)
    {
        using namespace AREAID;
        switch (enemy)
        {
        case 70: case 71: case 72: case 73: return ID_AREA18;
        case 74: return ID_AREA30;
        case 75: return ID_AREA42;
        case 76: case 92: return ID_AREA52;
        case 77: case 93: return ID_AREA53;
        case 78: case 94: return ID_AREA54;
        case 79: case 95: return ID_AREA55;
        case 80: return ID_AREA44;
        case 81: return ID_AREA31;
        case 82: return ID_AREA02;
        case 83: return ID_AREA56;
        case 84: return ID_AREA57;
        case 86: return ID_AREA47;
        case 87: return ID_AREA20;
        case 88: return ID_AREA40;
        case 89: return ID_AREA38;
        case 90: return ID_AREA58;
        default: return ID_NONE;
        }
    }

    inline bool Earned(int pick)
    {
        const auto* e=Entry(pick);
        if (!e) return pick>=0 && pick<4;
        const auto area=BossArea(e->enemy);
        if (area!=AREAID::ID_NONE)
            return CGameData::Record().Area().GetAreaState(area)==CAreaRecord::STATE_CLEAR;
        const int round=e->enemy==85?9:e->enemy==91?10:e->enemy==96?7:0;
        return round && CGameData::Record().Nexus().GetStageClearCount(GAMETYPES::NEXUSID_BATTLE_NEXUS,round-1)>0;
    }
    constexpr auto GauntletGate=AREAID::ID_AREA02;
    inline bool ChallengeOpen()
    {
        return CGameData::Record().Area().GetAreaState(GauntletGate)==CAreaRecord::STATE_CLEAR;
    }
}
