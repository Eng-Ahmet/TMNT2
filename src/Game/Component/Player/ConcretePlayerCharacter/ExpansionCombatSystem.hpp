#pragma once

#include "Game/Component/GameMain/Training.hpp"
#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/AreaID.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/Player/PlayerID.hpp"
#include "Game/Component/Player/PlayerTypes.hpp"


//
//  Reusable Combat Energy, Sequential Combo Unlocking & Progression Framework
//  for all expansion characters (Shredder, Miyamoto Usagi, Elite Guard, Hun, and future characters).
//
//  - Synchronized with TMNT2's real crystal progression (SecretRecord) and stage progression (AreaID).
//  - Manages a clamped [0..100] per-player combat energy pool with 3 distinct energy tiers:
//      Level 1 (Basic)        :  30 energy
//      Level 2 (Intermediate) :  65 energy
//      Level 3 (Advanced)     : 100 energy
//  - Energy accumulates from landing melee/special hits, crystal pickups, and holding D to charge.
//  - Abilities strictly verify and consume energy according to their tier; no ability activates
//    without meeting both its progression and energy requirements.
//
namespace ExpansionCombat
{
    static const float ENERGY_MAX    = 100.0f;
    static const float ENERGY_LEVEL1 =  30.0f;
    static const float ENERGY_LEVEL2 =  65.0f;
    static const float ENERGY_LEVEL3 = 100.0f;

    struct PLAYER_ENERGY_STATE
    {
        float m_fEnergy;
        int32 m_nHighestTier;
    };

    inline PLAYER_ENERGY_STATE& State(int32 nPlayerNo)
    {
        static PLAYER_ENERGY_STATE s_aState[GAMETYPES::PLAYERS_MAX] =
        {
            { 35.0f, 0 }, { 35.0f, 0 }, { 35.0f, 0 }, { 35.0f, 0 },
        };
        const int32 slot = ((nPlayerNo >= 0) && (nPlayerNo < GAMETYPES::PLAYERS_MAX)) ? nPlayerNo : 0;
        static PLAYER_ENERGY_STATE practice[GAMETYPES::PLAYERS_MAX] = {};
        return Training::Active() ? practice[slot] : s_aState[slot];
    };

    inline bool IsExpansionCharacter(PLAYERID::VALUE idPlayer)
    {
        return (idPlayer >= PLAYERID::ID_HOMELANDER) && (idPlayer < PLAYERID::ID_MAX);
    };

    // Progressive stage tier (0 = Early, 1 = Intermediate, 2 = Advanced, 3 = Final / Nexus)
    inline int32 GetStageTier(void)
    {
        const AREAID::VALUE idArea = CGameData::PlayParam().GetArea();
        if ((idArea >= AREAID::ID_AREA48) && (idArea <= AREAID::ID_AREA58))
            return 3;
        if ((idArea >= AREAID::NEXUSSTART) && (idArea < AREAID::NEXUSMAX))
            return 3;
        if ((idArea >= AREAID::ID_AREA25) && (idArea <= AREAID::ID_AREA47))
            return 2;
        if ((idArea >= AREAID::ID_AREA12) && (idArea <= AREAID::ID_AREA24))
            return 1;
        return 0;
    };

    // Combined progression tier (0..3): takes into account stage progression, red/orange crystal
    // levels, and monotonic session high-water mark so unlocked moves never unexpectedly vanish.
    inline int32 GetProgressionTier(int32 nPlayerNo)
    {
        int32 tier = GetStageTier();

        const int32 atkLv = CGameData::Record().Secret().GetAttackLevel();
        const int32 chgLv = CGameData::Record().Secret().GetChargeLevel();
        const int32 defLv = CGameData::Record().Secret().GetDefenceLevel();
        const int32 airLv = CGameData::Record().Secret().GetAerialLevel();

        if (atkLv > tier) tier = atkLv;
        if (chgLv > tier) tier = chgLv;
        if (defLv > tier) tier = defLv;
        if (airLv > tier) tier = airLv;
        if (tier > 3)     tier = 3;

        PLAYER_ENERGY_STATE& rState = State(nPlayerNo);
        if (tier > rState.m_nHighestTier)
            rState.m_nHighestTier = tier;

        return rState.m_nHighestTier;
    };

    // Maximum energy level (1..3) unlocked for the current progression tier.
    inline int32 GetUnlockedMaxEnergyLevel(int32 nPlayerNo)
    {
        const int32 chgLv = CGameData::Record().Secret().GetChargeLevel();
        const int32 tier  = GetProgressionTier(nPlayerNo);
        int32 maxLv = 1;
        if ((chgLv >= 1) || (tier >= 1)) maxLv = 2;
        if ((chgLv >= 2) || (tier >= 2)) maxLv = 3;
        return maxLv;
    };

    inline float GetEnergy(int32 nPlayerNo)
    {
        return State(nPlayerNo).m_fEnergy;
    };

    inline void AddEnergy(int32 nPlayerNo, float fDelta)
    {
        PLAYER_ENERGY_STATE& rState = State(nPlayerNo);
        rState.m_fEnergy = Clamp(rState.m_fEnergy + fDelta, 0.0f, ENERGY_MAX);
    };

    inline float GetEnergyCost(int32 nLevel)
    {
        switch (nLevel)
        {
        case 1:  return ENERGY_LEVEL1;
        case 2:  return ENERGY_LEVEL2;
        case 3:  return ENERGY_LEVEL3;
        default: return 0.0f;
        };
    };

    inline int32 GetAvailableEnergyLevel(int32 nPlayerNo)
    {
        const float fEnergy = GetEnergy(nPlayerNo);
        const int32 nMaxLv  = GetUnlockedMaxEnergyLevel(nPlayerNo);
        if ((nMaxLv >= 3) && (fEnergy >= ENERGY_LEVEL3)) return 3;
        if ((nMaxLv >= 2) && (fEnergy >= ENERGY_LEVEL2)) return 2;
        if ((nMaxLv >= 1) && (fEnergy >= ENERGY_LEVEL1)) return 1;
        return 0;
    };

    // Resolves the highest valid energy level <= requested level that satisfies BOTH progression
    // and accumulated energy, then consumes that level's exact energy cost.
    inline int32 ConsumeEnergyForLevel(int32 nPlayerNo, int32 nRequestedLevel)
    {
        if (nRequestedLevel <= 0)
            return 0;

        const int32 nAvail = GetAvailableEnergyLevel(nPlayerNo);
        const int32 nActual = (nRequestedLevel < nAvail) ? nRequestedLevel : nAvail;
        if (nActual > 0)
        {
            const float fCost = GetEnergyCost(nActual);
            AddEnergy(nPlayerNo, -fCost);
            OUTPUT("[DBG][Combat] P%d consumed energy Lv%d (cost=%.0f, rem=%.0f)\n",
                   nPlayerNo + 1, nActual, fCost, GetEnergy(nPlayerNo));
        };
        return nActual;
    };

    // Progressive combo unlock rules:
    //   Tier 0 (Early):        F, F->F, F->F->F, F->F->D, Moving-F, Energy Lv1
    //   Tier 1 (Intermediate): F->D->F, D(tap)->F->F, F->F->D->D, Energy Lv2
    //   Tier 2 (Advanced):     F->F->F->D, F->F->D->(F+D), Energy Lv3
    //   Tier 3 (Final/Nexus):  5-hit master finishers (AABBB) & energy-empowered ultimate finishers (AABBC)
    inline bool IsMixupComboUnlocked(int32 nPlayerNo)     { return GetProgressionTier(nPlayerNo) >= 1; };
    inline bool IsHeavyChainUnlocked(int32 nPlayerNo)     { return GetProgressionTier(nPlayerNo) >= 1; };
    inline bool IsAdvancedFinisherUnlocked(int32 nPlayerNo){ return GetProgressionTier(nPlayerNo) >= 2; };
    inline bool IsMasterFinisherUnlocked(int32 nPlayerNo) { return GetProgressionTier(nPlayerNo) >= 2; };
};
