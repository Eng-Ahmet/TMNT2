#pragma once
#include "Game/Component/Player/PlayerID.hpp"


namespace RIDETYPES
{
    // Story slots on the expansion page have no board or ship package.
    // Keep the selected character in the campaign and use its column's rig.
    inline PLAYERID::VALUE RideModel(PLAYERID::VALUE id)
    {
        if (id>=PLAYERID::ID_HOMELANDER && id<=PLAYERID::ID_HUN)
            return PLAYERID::VALUE(id-PLAYERID::ID_HOMELANDER);
        return id;
    }

    enum SCOREKIND
    {
        SCOREKIND_SILVER = 0,
        SCOREKIND_GOLD,
        
        SCOREKINDNUM,
    };

    enum
    {
        MESSAGEID_SCORE_INC = 301,
        MESSAGEID_SHOT_EOL,
        MESSAGEID_SHOT_HIT,
    };
};