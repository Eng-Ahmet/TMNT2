#pragma once

#include "Game/Component/Enemy/Enemy.hpp"
#include "Game/Component/Enemy/EnemyCharacter.hpp"
#include "Game/Component/Enemy/CharacterCompositor.hpp"
#include "Game/Component/Enemy/EnemyUtils.hpp"
#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerID.hpp"
#include "Game/Component/Player/PlayerTypes.hpp"
#include "Game/Component/Player/ConcretePlayerCharacter/ExpansionCombatSystem.hpp"


//
//  ELITE_GUARD-Reference Advanced AI Intelligence & Adaptive Combat System
//  Shared reusable tactical brain for all expansion characters (Shredder, Miyamoto Usagi,
//  Elite Guard, Hun, and future expansion characters).
//
//  Reference Metrics (extracted directly from 076EliteFootA.cpp, BaseEliteAI.cpp, BaseEliteFootAI.cpp):
//      - Thinking / reaction cadence : 0.20s baseline (1.0 - 0.8), scaled by difficulty & stage tier (0.13s..0.26s)
//      - Movement profile            : ApplyEliteGuardMovementStandard (Walk 2.8, Run 7.0, Dash 17.5, Jump 7.6)
//      - Attack & threat geometry    : 2.0m ideal melee range, 3.6m incoming-attack danger radius, 70 deg attack cone
//      - Guard / Evade / Dash rates  : Easy/Normal/Hard progression without cheating stats, energy, or ammo
//      - Multi-AI coordination       : shared target registry prevents multiple AI teammates crowding one enemy
//
namespace ExpansionAI
{
    enum MOVE_CMD
    {
        MOVE_NONE = 0,
        MOVE_WALK,
        MOVE_RUN,
    };

    enum ATTACK_CMD
    {
        ATK_NONE = 0,
        ATK_A,      // F
        ATK_B,      // D
        ATK_C,      // F + D
    };

    struct AI_ACTION
    {
        MOVE_CMD    move;
        float       direction;
        bool        dash;
        bool        jump;
        ATTACK_CMD  attack;
        bool        holdCharge;
        bool        useR;
        bool        guard;
        bool        recover;
        bool        passive;
    };

    struct AI_PERSONALITY
    {
        float fIdealDist;       // Preferred melee spacing (ELITE_GUARD ref: 2.0f)
        float fEngageDist;      // Maximum melee strike initiation distance
        float fMidMinDist;      // Mid-range special / dash-close minimum distance
        float fMidMaxDist;      // Mid-range special maximum distance
        float fDashProb;        // Gap-closing / flanking dash likelihood
        float fGuardProb;       // Defensive guard probability vs incoming threat
        float fEvadeProb;       // Side/back-dash evade probability vs incoming threat
        float fSpecialProb;     // Energy ability / R tactical willingness
        float fCounterProb;     // Immediate counterattack willingness after defense
        float fPreferRangedLv1; // Preference for using Lv1 energy at mid-range (Shredder/EliteGuard)
        float fPreferCloseLv2;  // Preference for Lv2 energy in close/mid brawls (Usagi/Hun)
        float fAggression;      // Attack cadence & combo extension factor
    };

    inline const AI_PERSONALITY& GetPersonality(PLAYERID::VALUE idPlayer)
    {
        // Primary reference: ELITE_GUARD (tactical shadow assassin)
        static const AI_PERSONALITY s_EliteGuard =
        {
            2.00f, 2.55f, 3.60f, 8.20f,
            0.55f, 0.38f, 0.38f, 0.48f, 0.68f,
            0.70f, 0.55f, 0.80f
        };
        // HUN: heavy adaptive bruiser & gap-closer
        static const AI_PERSONALITY s_Hun =
        {
            2.15f, 2.75f, 3.50f, 7.20f,
            0.48f, 0.28f, 0.24f, 0.52f, 0.62f,
            0.25f, 0.85f, 0.88f
        };
        // SHREDDER: relentless tactical warlord (close pressure + ranged energy domination)
        static const AI_PERSONALITY s_Shredder =
        {
            2.25f, 2.85f, 4.20f, 10.50f,
            0.60f, 0.40f, 0.30f, 0.56f, 0.72f,
            0.85f, 0.75f, 0.85f
        };
        // MIYAMOTO USAGI: precision counter-samurai (highest guard/evade/counter discipline)
        static const AI_PERSONALITY s_Usagi =
        {
            1.90f, 2.45f, 3.40f, 7.80f,
            0.65f, 0.52f, 0.46f, 0.48f, 0.82f,
            0.35f, 0.80f, 0.78f
        };

        switch (idPlayer)
        {
        case PLAYERID::ID_ELITE_GUARD: return s_EliteGuard;
        case PLAYERID::ID_HUN:         return s_Hun;
        case PLAYERID::ID_HOMELANDER:  return s_Shredder;
        case PLAYERID::ID_USAGI:       return s_Usagi;
        default:                       return s_EliteGuard;
        };
    };

    // Shared lightweight coordination table so multiple active AI characters
    // spread across targets instead of interfering with each other.
    inline CEnemyCharacter** TargetRegistry(void)
    {
        static CEnemyCharacter* s_apTargets[GAMETYPES::PLAYERS_MAX] = { nullptr, nullptr, nullptr, nullptr };
        return s_apTargets;
    };

    inline bool IsEnemyAttacking(const CEnemyCharacter* pEnemy)
    {
        if (!pEnemy)
            return false;

        const ENEMYTYPES::STATUS st = pEnemy->GetStatus();
        if (CEnemyUtils::IsAttackStateNormal(st))
            return true;

        return (st == ENEMYTYPES::STATUS_ATTACK_A)
            || (st == ENEMYTYPES::STATUS_ATTACK_AA)
            || (st == ENEMYTYPES::STATUS_ATTACK_AAA)
            || (st == ENEMYTYPES::STATUS_ATTACK_B)
            || (st == ENEMYTYPES::STATUS_ATTACK_C)
            || (st == ENEMYTYPES::STATUS_ATTACK_RUN)
            || (st == ENEMYTYPES::STATUS_FIRE_A)
            || (st == ENEMYTYPES::STATUS_FIRE_B)
            || (st == ENEMYTYPES::STATUS_FIRE_C)
            || (st == ENEMYTYPES::STATUS_FIRE_AA)
            || (st == ENEMYTYPES::STATUS_FIRE_BB)
            || (st == ENEMYTYPES::STATUS_FIRE_CC)
            || (st == ENEMYTYPES::STATUS_JUMP_ATTACK)
            || (st == ENEMYTYPES::STATUS_THROW);
    };

    inline bool IsEnemyVulnerable(const CEnemyCharacter* pEnemy)
    {
        if (!pEnemy)
            return false;

        const ENEMYTYPES::STATUS st = pEnemy->GetStatus();
        return (st == ENEMYTYPES::STATUS_KNOCK)
            || (st == ENEMYTYPES::STATUS_KNOCK_FRONT)
            || (st == ENEMYTYPES::STATUS_KNOCK_BACK)
            || (st == ENEMYTYPES::STATUS_DINDLE)
            || (st == ENEMYTYPES::STATUS_STUN)
            || (st == ENEMYTYPES::STATUS_SLEEP)
            || (st == ENEMYTYPES::STATUS_BIND)
            || (st == ENEMYTYPES::STATUS_FREEZE)
            || (st == ENEMYTYPES::STATUS_COUNTERACT);
    };

    inline float NormalizeAngleDiff(float fDiff)
    {
        while (fDiff >  MATH_PI) fDiff -= MATH_PI2;
        while (fDiff < -MATH_PI) fDiff += MATH_PI2;
        return fDiff;
    };

    inline float StepAngleSmooth(float fCurrent, float fTarget, float fMaxDelta)
    {
        float fDiff = NormalizeAngleDiff(fTarget - fCurrent);
        if (fDiff >  fMaxDelta) fDiff =  fMaxDelta;
        if (fDiff < -fMaxDelta) fDiff = -fMaxDelta;
        return fCurrent + fDiff;
    };

    inline float Rand01(void)
    {
        return static_cast<float>(Math::RandRange(0, 1000)) * 0.001f;
    };


    class CExpansionAIController
    {
    public:
        enum TACTIC_MODE
        {
            TACTIC_IDLE = 0,
            TACTIC_APPROACH,
            TACTIC_STRAFE,
            TACTIC_RETREAT,
            TACTIC_GUARD,
            TACTIC_ATTACK_COMBO,
            TACTIC_CHARGE_ENERGY,
        };

        enum COMBO_PLAN
        {
            PLAN_NONE = 0,
            PLAN_FFF,       // F -> F -> F
            PLAN_FFD,       // F -> F -> D
            PLAN_FDF,       // F -> D -> F (Tier >= 1)
            PLAN_DFF,       // D(tap) -> F -> F (Tier >= 1)
            PLAN_FFFD,      // F -> F -> F -> D (Tier >= 1; AABBC empowered at Tier >= 2 + energy)
            PLAN_FFDD,      // F -> F -> D -> D (Tier >= 1)
            PLAN_MASTER,    // F -> F -> F -> F -> D / F (Tier >= 2)
            PLAN_RUN_F,     // Walk/Run + F moving strike
        };

    public:
        CExpansionAIController(void)
        : m_mode(TACTIC_IDLE)
        , m_comboPlan(PLAN_NONE)
        , m_lastComboPlan(PLAN_NONE)
        , m_pTarget(nullptr)
        , m_fThinkTimer(0.0f)
        , m_fTargetLockTimer(0.0f)
        , m_fModeTimer(0.0f)
        , m_fAttackCooldown(0.0f)
        , m_fDashCooldown(0.0f)
        , m_fRCooldown(0.0f)
        , m_fCounterWindow(0.0f)
        , m_fStrafeSign(1.0f)
        , m_fSmoothedDir(0.0f)
        , m_bDirInit(false)
        , m_nDesiredChargeLv(0)
        , m_nComboStepsSent(0)
        , m_statusLastAttack(PLAYERTYPES::STATUS_INVALID)
        {
            ;
        };

        void Reset(int32 nPlayerNo)
        {
            m_mode             = TACTIC_IDLE;
            m_comboPlan        = PLAN_NONE;
            m_pTarget          = nullptr;
            m_fThinkTimer      = 0.0f;
            m_fTargetLockTimer = 0.0f;
            m_fModeTimer       = 0.0f;
            m_fCounterWindow   = 0.0f;
            m_nDesiredChargeLv = 0;
            m_nComboStepsSent  = 0;
            m_statusLastAttack = PLAYERTYPES::STATUS_INVALID;
            SetRegisteredTarget(nPlayerNo, nullptr);
        };

        void ThinkAndDecide(CPlayerCharacter& rChr, AI_ACTION& rOut)
        {
            std::memset(&rOut, 0, sizeof(rOut));

            const float dt = CGameProperty::GetElapsedTime();
            const int32 nPlr = rChr.GetPlayerNo();
            const PLAYERTYPES::STATUS st = rChr.GetStatus();
            const AI_PERSONALITY& rPers = GetPersonality(rChr.GetID());

            if (!m_bDirInit)
            {
                m_fSmoothedDir = rChr.GetDirection();
                m_bDirInit = true;
            };

            // Update cooldowns
            if (m_fThinkTimer      > 0.0f) m_fThinkTimer      -= dt;
            if (m_fTargetLockTimer > 0.0f) m_fTargetLockTimer -= dt;
            if (m_fModeTimer       > 0.0f) m_fModeTimer       -= dt;
            if (m_fAttackCooldown  > 0.0f) m_fAttackCooldown  -= dt;
            if (m_fDashCooldown    > 0.0f) m_fDashCooldown    -= dt;
            if (m_fRCooldown       > 0.0f) m_fRCooldown       -= dt;
            if (m_fCounterWindow   > 0.0f) m_fCounterWindow   -= dt;

            // 1. Immediate recovery / defensive reflexes while knocked down, bound, or airborne
            if ((st == PLAYERTYPES::STATUS_FLYAWAY_BOUND_FRONT) ||
                (st == PLAYERTYPES::STATUS_FLYAWAY_BOUND_BACK))
            {
                rOut.passive = true;
                return;
            };

            if ((st == PLAYERTYPES::STATUS_DINDLE) ||
                (st == PLAYERTYPES::STATUS_STUN)   ||
                (st == PLAYERTYPES::STATUS_BIND)   ||
                (st == PLAYERTYPES::STATUS_SLEEP))
            {
                rOut.recover = true;
                return;
            };

            // 2. Perception: scan battlefield for targets, nearby crowd, and immediate threats
            RwV3d vMyPos = Math::VECTOR3_ZERO;
            rChr.GetFootPosition(&vMyPos);

            CEnemyCharacter* pThreat = nullptr;
            float fThreatDist = 999.0f;
            int32 nNearbyCount = 0;

            UpdateTargetAndThreats(rChr, vMyPos, pThreat, fThreatDist, nNearbyCount);

            if (!m_pTarget)
            {
                m_mode = TACTIC_IDLE;
                m_comboPlan = PLAN_NONE;
                SetRegisteredTarget(nPlr, nullptr);
                rOut.direction = m_fSmoothedDir;
                return;
            };

            SetRegisteredTarget(nPlr, m_pTarget);

            RwV3d vTarPos = Math::VECTOR3_ZERO;
            m_pTarget->Compositor().GetFootPosition(&vTarPos);
            const float dx = vTarPos.x - vMyPos.x;
            const float dz = vTarPos.z - vMyPos.z;
            const float fDist = std::sqrt(dx * dx + dz * dz);
            const float fYDiff = vTarPos.y - vMyPos.y;
            const float fDirToTarget = Math::ATan2(dx, dz);

            // Compute progression & difficulty intelligence scaling (ELITE_GUARD 0.20s baseline)
            const GAMETYPES::DIFFICULTY diff = CGameProperty::GetDifficulty();
            const int32 nTier = ExpansionCombat::GetProgressionTier(nPlr);
            const float fThinkInterval = ComputeThinkInterval(diff, nTier);
            const float fSkillScale    = ComputeSkillScale(diff, nTier);

            const float fHpRate = GetPlayerHpRatio(nPlr);
            const bool  bLowHp  = (fHpRate < 0.35f);

            // 3. Handle active charging state (STATUS_ATTACK_B_CHARGE)
            if (st == PLAYERTYPES::STATUS_ATTACK_B_CHARGE)
            {
                const int32 nPhaseNow = static_cast<int32>(rChr.GetChargePhase());
                const int32 nMaxLv    = ExpansionCombat::GetUnlockedMaxEnergyLevel(nPlr);
                const int32 nTargetLv = (m_nDesiredChargeLv <= nMaxLv) ? m_nDesiredChargeLv : nMaxLv;

                // Release early if an attacker closes right into melee danger or if desired level reached
                const bool bDangerClose = (pThreat != nullptr) && (fThreatDist < 2.4f);
                const bool bReached     = (nTargetLv <= 0) || (nPhaseNow >= nTargetLv);
                const bool bTooLong     = (rChr.GetStatusDuration() >= 2.1f);

                if (!bReached && !bDangerClose && !bTooLong)
                {
                    rOut.holdCharge = true;
                }
                else
                {
                    m_mode = TACTIC_IDLE;
                    m_nDesiredChargeLv = 0;
                    m_fAttackCooldown = 0.28f;
                };
                rOut.direction = fDirToTarget;
                return;
            };

            // 4. Handle active airborne states (simultaneous jump + attack when aligned with target)
            if ((st == PLAYERTYPES::STATUS_JUMP)        ||
                (st == PLAYERTYPES::STATUS_JUMP_2ND)    ||
                (st == PLAYERTYPES::STATUS_AERIAL)      ||
                (st == PLAYERTYPES::STATUS_AERIAL_MOVE))
            {
                rOut.move = MOVE_RUN;
                rOut.direction = fDirToTarget;
                if ((fDist <= rPers.fEngageDist + 0.8f) && (std::fabs(fYDiff) <= 1.8f))
                    rOut.attack = ATK_A;
                return;
            };

            // 5. Handle active combo continuation during melee attack states
            if (IsInComboAttackState(st))
            {
                rOut.direction = fDirToTarget;
                rOut.move = (fDist > rPers.fIdealDist * 0.7f) ? MOVE_WALK : MOVE_NONE;
                DriveActiveCombo(rChr, st, fDist, nNearbyCount, rPers, rOut);
                return;
            };

            // 6. Handle active guard state — release smoothly once threat ends and launch counterattack!
            if ((st == PLAYERTYPES::STATUS_GUARD_READY) || (st == PLAYERTYPES::STATUS_GUARD))
            {
                if (pThreat && (fThreatDist <= 3.8f) && (m_fModeTimer > 0.0f))
                {
                    RwV3d vThreatPos = Math::VECTOR3_ZERO;
                    pThreat->Compositor().GetFootPosition(&vThreatPos);
                    rOut.direction = Math::ATan2(vThreatPos.x - vMyPos.x, vThreatPos.z - vMyPos.z);
                    rOut.guard = true;
                    return;
                }
                else
                {
                    // Threat passed or blocked -> open counterattack window!
                    m_mode = TACTIC_IDLE;
                    m_fCounterWindow = 0.50f;
                    m_fAttackCooldown = 0.0f;
                    m_fThinkTimer = 0.0f;
                };
            };

            // 7. Only issue new major combat/movement decisions at ELITE_GUARD reaction cadence
            //    (or immediately when in a counterattack window or facing an imminent threat).
            const bool bThreatImminent = (pThreat != nullptr) && (fThreatDist <= 3.6f);
            if ((m_fThinkTimer <= 0.0f) || (m_fCounterWindow > 0.0f) || (bThreatImminent && (m_mode != TACTIC_GUARD)))
            {
                m_fThinkTimer = fThinkInterval;

                // 7a. Defensive reaction against incoming enemy attack within ELITE_GUARD 3.6m danger radius
                if (bThreatImminent && (m_fCounterWindow <= 0.0f))
                {
                    const float fGuardChance = Clamp(rPers.fGuardProb * fSkillScale * (bLowHp ? 1.35f : 1.0f), 0.10f, 0.85f);
                    const float fEvadeChance = Clamp(rPers.fEvadeProb * fSkillScale * (bLowHp ? 1.30f : 1.0f), 0.10f, 0.75f);
                    const float roll = Rand01();

                    RwV3d vThreatPos = Math::VECTOR3_ZERO;
                    pThreat->Compositor().GetFootPosition(&vThreatPos);
                    const float fDirToThreat = Math::ATan2(vThreatPos.x - vMyPos.x, vThreatPos.z - vMyPos.z);

                    if ((m_fDashCooldown <= 0.0f) && (roll < fEvadeChance))
                    {
                        // Side-flank or back-dash evade (ELITE_GUARD smooth movement, never teleport)
                        m_fStrafeSign = (Rand01() < 0.5f) ? 1.0f : -1.0f;
                        const float fEvadeDir = bLowHp
                                              ? (fDirToThreat + MATH_PI)
                                              : (fDirToThreat + m_fStrafeSign * (MATH_PI * 0.55f));
                        m_fSmoothedDir = fEvadeDir;
                        rOut.direction = fEvadeDir;
                        rOut.move      = MOVE_RUN;
                        rOut.dash      = true;
                        m_fDashCooldown  = 0.95f;
                        m_fCounterWindow = 0.50f;
                        m_mode           = TACTIC_STRAFE;
                        m_fModeTimer     = 0.30f;
                        return;
                    }
                    else if (roll < (fEvadeChance + fGuardChance))
                    {
                        m_fSmoothedDir = fDirToThreat;
                        rOut.direction = fDirToThreat;
                        rOut.guard     = true;
                        m_mode         = TACTIC_GUARD;
                        m_fModeTimer   = 0.45f;
                        return;
                    };
                };

                // 7b. Offensive decision: Counterattack, Energy Ability, Limited R, Jump+Attack, or Combo
                if (m_fAttackCooldown <= 0.0f)
                {
                    const bool bTargetVuln = IsEnemyVulnerable(m_pTarget);

                    // Airborne target -> Jump + Air Attack
                    if ((fYDiff > 0.85f) && (fDist <= 3.2f) && (st != PLAYERTYPES::STATUS_JUMP_READY))
                    {
                        m_fSmoothedDir = fDirToTarget;
                        rOut.direction = fDirToTarget;
                        rOut.move      = MOVE_RUN;
                        rOut.jump      = true;
                        m_fAttackCooldown = 0.45f;
                        return;
                    };

                    // Smart Energy Ability decision (strictly respects unlocked tiers & real energy pool!)
                    int32 nEnergyLv = ChooseEnergyAbilityLevel(rChr, fDist, nNearbyCount, bTargetVuln, bThreatImminent, rPers, fSkillScale);
                    if (nEnergyLv > 0)
                    {
                        m_nDesiredChargeLv = nEnergyLv;
                        m_mode             = TACTIC_CHARGE_ENERGY;
                        m_fSmoothedDir     = fDirToTarget;
                        rOut.direction     = fDirToTarget;
                        rOut.attack        = ATK_B;
                        rOut.holdCharge    = true;
                        m_fCounterWindow   = 0.0f;
                        return;
                    };

                    // Smart Limited R decision (strictly respects real GetShurikenNum() > 0!)
                    if (ShouldUseRAbility(rChr, fDist, bTargetVuln, rPers, fSkillScale))
                    {
                        m_fSmoothedDir    = fDirToTarget;
                        rOut.direction    = fDirToTarget;
                        rOut.useR         = true;
                        m_fRCooldown      = 2.6f;
                        m_fAttackCooldown = 0.55f;
                        m_fCounterWindow  = 0.0f;
                        return;
                    };

                    // Close-range melee combo initiation (only when target is truly within attack reach!)
                    if (fDist <= rPers.fEngageDist)
                    {
                        m_comboPlan = ChooseComboPlan(rChr, fDist, nNearbyCount, bTargetVuln, rPers);
                        m_lastComboPlan = m_comboPlan;
                        m_nComboStepsSent = 0;
                        m_statusLastAttack = PLAYERTYPES::STATUS_INVALID;
                        m_mode = TACTIC_ATTACK_COMBO;
                        m_fSmoothedDir = fDirToTarget;
                        rOut.direction = fDirToTarget;

                        if (m_comboPlan == PLAN_DFF)
                        {
                            // Quick-tap D -> F -> F
                            rOut.attack     = ATK_B;
                            rOut.holdCharge = false;
                        }
                        else if (m_comboPlan == PLAN_RUN_F)
                        {
                            // Moving F strike (ensures running momentum into Walk+F)
                            rOut.move   = MOVE_RUN;
                            rOut.attack = ATK_A;
                        }
                        else
                        {
                            // Standing F starter (F -> F -> ...)
                            rOut.move   = MOVE_NONE;
                            rOut.attack = ATK_A;
                        };

                        m_fAttackCooldown = ComputeAttackCooldown(diff, nTier, rPers);
                        m_fCounterWindow  = 0.0f;
                        return;
                    };

                    // Medium-range Walk+F rush strike if already running toward target at ~3.0m
                    if ((st == PLAYERTYPES::STATUS_RUN) && (fDist <= rPers.fEngageDist + 0.65f) && (Rand01() < 0.45f))
                    {
                        m_comboPlan        = PLAN_RUN_F;
                        m_nComboStepsSent  = 0;
                        m_statusLastAttack = PLAYERTYPES::STATUS_INVALID;
                        m_mode             = TACTIC_ATTACK_COMBO;
                        m_fSmoothedDir     = fDirToTarget;
                        rOut.direction     = fDirToTarget;
                        rOut.move          = MOVE_RUN;
                        rOut.attack        = ATK_A;
                        m_fAttackCooldown  = ComputeAttackCooldown(diff, nTier, rPers);
                        return;
                    };
                };

                // 7c. Tactical Movement & Distance Management (Approach / Dash-Close / Strafe / Retreat)
                if (bLowHp && (fDist < rPers.fIdealDist * 0.9f) && (m_fAttackCooldown > 0.1f))
                {
                    m_mode = TACTIC_RETREAT;
                    m_fModeTimer = 0.40f;
                }
                else if (fDist > rPers.fEngageDist)
                {
                    m_mode = TACTIC_APPROACH;
                    m_fModeTimer = 0.35f;

                    // ELITE_GUARD dash-close for medium-to-long gaps (1.0s dash cooldown)
                    if ((fDist > rPers.fMidMinDist) && (m_fDashCooldown <= 0.0f) &&
                        (Rand01() < (rPers.fDashProb * fSkillScale)))
                    {
                        m_fSmoothedDir  = fDirToTarget;
                        rOut.direction  = fDirToTarget;
                        rOut.move       = MOVE_RUN;
                        rOut.dash       = true;
                        m_fDashCooldown = 1.05f;
                        return;
                    };
                }
                else if (m_fAttackCooldown > 0.05f)
                {
                    // Maintain fighting spacing via tactical strafe instead of standing still or twitching
                    if (m_mode != TACTIC_STRAFE)
                        m_fStrafeSign = (Rand01() < 0.5f) ? 1.0f : -1.0f;
                    m_mode = TACTIC_STRAFE;
                    m_fModeTimer = 0.35f;
                }
                else
                {
                    m_mode = TACTIC_APPROACH;
                };
            };

            // 8. Execute active movement mode smoothly (with wall-slide awareness and no direction jitter)
            float fDesiredDir = fDirToTarget;
            MOVE_CMD eMove    = MOVE_NONE;

            switch (m_mode)
            {
            case TACTIC_APPROACH:
                fDesiredDir = fDirToTarget;
                eMove       = (fDist > (rPers.fIdealDist * 0.80f)) ? MOVE_RUN : MOVE_WALK;
                break;

            case TACTIC_STRAFE:
                // Orbit smoothly around ideal distance without oscillating back and forth
                fDesiredDir = fDirToTarget + (m_fStrafeSign * (MATH_PI * 0.42f));
                eMove       = (fDist > rPers.fEngageDist) ? MOVE_RUN : MOVE_WALK;
                break;

            case TACTIC_RETREAT:
                fDesiredDir = fDirToTarget + MATH_PI;
                eMove       = MOVE_RUN;
                break;

            default:
                eMove = (fDist > rPers.fEngageDist) ? MOVE_RUN : MOVE_NONE;
                break;
            };

            // Obstacle / wall avoidance: steer smoothly along the wall tangent
            const CCharacter::COLLISIONWALLINFO* pWall = rChr.GetCollisionWall();
            if (pWall && pWall->m_bHit && (eMove != MOVE_NONE))
            {
                const float fWallAway = Math::ATan2(pWall->m_vNormal.x, pWall->m_vNormal.z);
                fDesiredDir = fWallAway + (m_fStrafeSign * (MATH_PI * 0.38f));
            };

            m_fSmoothedDir = StepAngleSmooth(m_fSmoothedDir, fDesiredDir, dt * 11.5f);
            rOut.direction = m_fSmoothedDir;
            rOut.move      = eMove;
        };

    private:
        static void SetRegisteredTarget(int32 nPlayerNo, CEnemyCharacter* pTarget)
        {
            if ((nPlayerNo >= 0) && (nPlayerNo < GAMETYPES::PLAYERS_MAX))
                TargetRegistry()[nPlayerNo] = pTarget;
        };

        static bool IsTargetClaimedByOtherAI(int32 nSelfPlayerNo, const CEnemyCharacter* pCand)
        {
            CEnemyCharacter** ppReg = TargetRegistry();
            for (int32 i = 0; i < GAMETYPES::PLAYERS_MAX; ++i)
            {
                if ((i != nSelfPlayerNo) && (ppReg[i] == pCand))
                    return true;
            };
            return false;
        };

        static float GetPlayerHpRatio(int32 nPlayerNo)
        {
            IGamePlayer* pGP = CGameProperty::Player(nPlayerNo);
            if (!pGP)
                return 1.0f;
            const int32 hpMax = pGP->GetHPMax();
            if (hpMax <= 0)
                return 1.0f;
            return static_cast<float>(pGP->GetHP()) / static_cast<float>(hpMax);
        };

        static float ComputeThinkInterval(GAMETYPES::DIFFICULTY diff, int32 nTier)
        {
            // ELITE_GUARD baseline: 0.20s (1.0f - 0.8f); scales intelligently across difficulty & stage tier
            float fBase = 0.20f;
            switch (diff)
            {
            case GAMETYPES::DIFFICULTY_EASY:   fBase = 0.26f; break;
            case GAMETYPES::DIFFICULTY_NORMAL: fBase = 0.20f; break;
            case GAMETYPES::DIFFICULTY_HARD:   fBase = 0.15f; break;
            default:                           fBase = 0.20f; break;
            };
            fBase -= static_cast<float>(nTier) * 0.015f;
            return Clamp(fBase, 0.13f, 0.28f);
        };

        static float ComputeSkillScale(GAMETYPES::DIFFICULTY diff, int32 nTier)
        {
            float fScale = 1.0f;
            switch (diff)
            {
            case GAMETYPES::DIFFICULTY_EASY:   fScale = 0.70f; break;
            case GAMETYPES::DIFFICULTY_NORMAL: fScale = 1.00f; break;
            case GAMETYPES::DIFFICULTY_HARD:   fScale = 1.25f; break;
            default:                           fScale = 1.00f; break;
            };
            fScale += static_cast<float>(nTier) * 0.08f;
            return Clamp(fScale, 0.65f, 1.45f);
        };

        static float ComputeAttackCooldown(GAMETYPES::DIFFICULTY diff, int32 nTier, const AI_PERSONALITY& rPers)
        {
            float fBase = 0.42f;
            if (diff == GAMETYPES::DIFFICULTY_EASY)      fBase = 0.58f;
            else if (diff == GAMETYPES::DIFFICULTY_HARD) fBase = 0.28f;
            fBase -= static_cast<float>(nTier) * 0.03f;
            fBase /= Max(0.5f, rPers.fAggression);
            return Clamp(fBase + (Rand01() * 0.12f), 0.18f, 0.70f);
        };

        static bool IsInComboAttackState(PLAYERTYPES::STATUS st)
        {
            return (st == PLAYERTYPES::STATUS_ATTACK_A)
                || (st == PLAYERTYPES::STATUS_ATTACK_AA)
                || (st == PLAYERTYPES::STATUS_ATTACK_AAB)
                || (st == PLAYERTYPES::STATUS_ATTACK_AAC)
                || (st == PLAYERTYPES::STATUS_ATTACK_AABB)
                || (st == PLAYERTYPES::STATUS_ATTACK_RUN)
                || (st == PLAYERTYPES::STATUS_ATTACK_B);
        };

        void UpdateTargetAndThreats(CPlayerCharacter& rChr,
                                    const RwV3d& rvMyPos,
                                    CEnemyCharacter*& rpThreatOut,
                                    float& rfThreatDistOut,
                                    int32& rnNearbyOut)
        {
            const int32 nSelfPlr = rChr.GetPlayerNo();
            const int32 nEnemyMax = CGameProperty::GetEnemyMax();

            bool bCurrentAlive = false;
            CEnemyCharacter* pBest = nullptr;
            float fBestScore = 1e9f;

            rpThreatOut     = nullptr;
            rfThreatDistOut = 999.0f;
            rnNearbyOut     = 0;

            for (int32 i = 0; i < nEnemyMax; ++i)
            {
                CEnemy* pGE = CGameProperty::GetEnemy(i);
                if (!pGE)
                    continue;

                CEnemyCharacter* pCand = &pGE->Character();
                if (!pCand || !pCand->IsHostileEnemy())
                    continue;

                if (pCand == m_pTarget)
                    bCurrentAlive = true;

                RwV3d vPos = Math::VECTOR3_ZERO;
                pCand->Compositor().GetFootPosition(&vPos);
                const float dx = vPos.x - rvMyPos.x;
                const float dz = vPos.z - rvMyPos.z;
                const float fDist = std::sqrt(dx * dx + dz * dz);

                if (fDist <= 4.2f)
                    ++rnNearbyOut;

                // Track closest actively attacking enemy for defensive reactions
                if (IsEnemyAttacking(pCand) && (fDist < rfThreatDistOut))
                {
                    rfThreatDistOut = fDist;
                    rpThreatOut     = pCand;
                };

                // Target scoring: distance + attacking priority + finish-off bonus + multi-AI spread
                float fScore = fDist;
                if (IsEnemyAttacking(pCand) && (fDist < 5.0f))
                    fScore -= 1.8f;
                if (IsEnemyVulnerable(pCand) && (fDist < 4.5f))
                    fScore -= 1.2f;
                if (pCand == m_pTarget)
                    fScore -= 1.0f; // hysteresis avoids target flipping
                if (IsTargetClaimedByOtherAI(nSelfPlr, pCand))
                    fScore += 2.6f; // spread out across enemies when multiple AIs are active

                if (fScore < fBestScore)
                {
                    fBestScore = fScore;
                    pBest = pCand;
                };
            };

            if (!bCurrentAlive)
                m_pTarget = nullptr;

            // Keep target locked for m_fTargetLockTimer unless dead or an immediate threat enters close range
            if (!m_pTarget || (m_fTargetLockTimer <= 0.0f) || (rpThreatOut && (rfThreatDistOut < 2.8f)))
            {
                if (pBest != m_pTarget)
                {
                    m_pTarget = pBest;
                    m_fTargetLockTimer = 0.70f;
                };
            };
        };

        int32 ChooseEnergyAbilityLevel(CPlayerCharacter& rChr,
                                       float fDist,
                                       int32 nNearbyCount,
                                       bool bTargetVuln,
                                       bool bThreatImminent,
                                       const AI_PERSONALITY& rPers,
                                       float fSkillScale)
        {
            if (bThreatImminent)
                return 0; // Never greedily charge while getting hit

            const int32 nPlr      = rChr.GetPlayerNo();
            const int32 nMaxLv    = ExpansionCombat::GetUnlockedMaxEnergyLevel(nPlr);
            const float fEnergy   = ExpansionCombat::GetEnergy(nPlr);
            const PLAYERID::VALUE id = rChr.GetID();

            if (Rand01() > (rPers.fSpecialProb * fSkillScale))
                return 0;

            // Level 3 (100 energy): high-impact situations only (crowd >= 2, vulnerable target, or Shredder ranged burst)
            if ((nMaxLv >= 3) && (fEnergy >= 80.0f))
            {
                const bool bGoodLv3 = (nNearbyCount >= 2)
                                   || bTargetVuln
                                   || ((id == PLAYERID::ID_HOMELANDER) && (fDist >= 4.0f) && (fDist <= 10.0f))
                                   || ((id == PLAYERID::ID_ELITE_GUARD) && (fDist >= 3.2f) && (fDist <= 7.5f));
                if (bGoodLv3 && (Rand01() < 0.60f))
                    return 3;
            };

            // Level 2 (65 energy): character-specific tactical niche
            if ((nMaxLv >= 2) && (fEnergy >= 48.0f))
            {
                bool bGoodLv2 = false;
                switch (id)
                {
                case PLAYERID::ID_HUN:
                    // Bull-Charge Smash shines as a mid-range gap closer
                    bGoodLv2 = (fDist >= 3.2f) && (fDist <= 6.8f);
                    break;
                case PLAYERID::ID_HOMELANDER:
                    // Twin Elec Orbs shine at mid-to-long range
                    bGoodLv2 = (fDist >= 4.2f) && (fDist <= 9.5f);
                    break;
                case PLAYERID::ID_USAGI:
                    // Advancing 5-hit Samurai Flurry shines in close/mid duel pressure
                    bGoodLv2 = (fDist >= 1.6f) && (fDist <= 4.2f);
                    break;
                case PLAYERID::ID_ELITE_GUARD:
                    // 2 shadow clones + advancing twin-blade lunge
                    bGoodLv2 = (fDist >= 2.8f) && (fDist <= 6.8f);
                    break;
                default:
                    bGoodLv2 = (fDist >= 2.5f) && (fDist <= 6.0f);
                    break;
                };

                if (bGoodLv2 && (Rand01() < (0.55f * rPers.fPreferCloseLv2 + 0.20f)))
                    return 2;
            };

            // Level 1 (30 energy): opening utility (Thunder, Blade Flash WindPress, 1 Shadow Clone, Seismic Slam)
            if ((nMaxLv >= 1) && (fEnergy >= 22.0f))
            {
                const bool bMidOk   = (fDist >= rPers.fMidMinDist) && (fDist <= rPers.fMidMaxDist) && (Rand01() < rPers.fPreferRangedLv1);
                const bool bCrowdOk = (nNearbyCount >= 2) && (fDist <= 3.2f);
                if (bMidOk || bCrowdOk)
                    return 1;
            };

            return 0;
        };

        bool ShouldUseRAbility(CPlayerCharacter& rChr,
                               float fDist,
                               bool bTargetVuln,
                               const AI_PERSONALITY& rPers,
                               float fSkillScale)
        {
            if (m_fRCooldown > 0.0f)
                return false;

            const int32 nPlr = rChr.GetPlayerNo();
            IGamePlayer* pGP = CGameProperty::Player(nPlr);
            if (!pGP || (pGP->GetShurikenNum() <= 0))
                return false;

            // Conserve last 1 ammo unless target is vulnerable or we are in a great mid-range punish window
            if ((pGP->GetShurikenNum() == 1) && !bTargetVuln)
                return false;

            if ((fDist < rPers.fMidMinDist) || (fDist > rPers.fMidMaxDist))
                return false;

            return (Rand01() < (0.35f * rPers.fSpecialProb * fSkillScale));
        };

        COMBO_PLAN ChooseComboPlan(CPlayerCharacter& rChr,
                                   float fDist,
                                   int32 nNearbyCount,
                                   bool bTargetVuln,
                                   const AI_PERSONALITY& rPers)
        {
            const int32 nPlr = rChr.GetPlayerNo();
            const bool bMixup    = ExpansionCombat::IsMixupComboUnlocked(nPlr);
            const bool bHeavy    = ExpansionCombat::IsHeavyChainUnlocked(nPlr);
            const bool bAdvFin   = ExpansionCombat::IsAdvancedFinisherUnlocked(nPlr);
            const bool bMaster   = ExpansionCombat::IsMasterFinisherUnlocked(nPlr);
            const bool bHasEnergy = (ExpansionCombat::GetAvailableEnergyLevel(nPlr) >= 1);

            COMBO_PLAN aPool[8];
            int32 nPool = 0;

            // Always unlocked early combos
            aPool[nPool++] = PLAN_FFF;
            aPool[nPool++] = PLAN_FFD;

            if (bMixup)
            {
                aPool[nPool++] = PLAN_FDF;
                aPool[nPool++] = PLAN_DFF;
            };
            if (bHeavy)
            {
                aPool[nPool++] = PLAN_FFFD;
                aPool[nPool++] = PLAN_FFDD;
            };
            if (bMaster && (bHasEnergy || bTargetVuln || (nNearbyCount >= 2)))
            {
                aPool[nPool++] = PLAN_MASTER;
            };
            if ((fDist > rPers.fIdealDist) && (nPool < 8))
            {
                aPool[nPool++] = PLAN_RUN_F;
            };

            // Controlled variation: avoid repeating the exact same combo back-to-back
            COMBO_PLAN chosen = aPool[Math::RandRange(0, nPool)];
            if ((nPool > 1) && (chosen == m_lastComboPlan))
                chosen = aPool[(Math::RandRange(1, nPool)) % nPool];

            // Character personality bias for signature finishing routes
            if (bAdvFin && bHasEnergy && (nNearbyCount >= 2) && (Rand01() < 0.50f))
                chosen = PLAN_FFFD;
            else if ((rChr.GetID() == PLAYERID::ID_HUN) && bMixup && (Rand01() < 0.35f))
                chosen = bHeavy ? PLAN_FFDD : PLAN_DFF;
            else if ((rChr.GetID() == PLAYERID::ID_USAGI) && bMixup && (Rand01() < 0.35f))
                chosen = PLAN_FDF;

            return chosen;
        };

        void DriveActiveCombo(CPlayerCharacter& rChr,
                              PLAYERTYPES::STATUS st,
                              float fDist,
                              int32 nNearbyCount,
                              const AI_PERSONALITY& rPers,
                              AI_ACTION& rOut)
        {
            // Abort extending combo if opponent already moved far out of reach (never whiff combos at empty air)
            if (fDist > (rPers.fEngageDist + 1.15f))
            {
                m_comboPlan = PLAN_NONE;
                return;
            };

            // Only emit one follow-up input per status step once inside the natural connect window
            const float fEnd = rChr.GetMotionEndTime();
            const float fNow = rChr.GetMotionTime();
            const bool  bInWindow = (fEnd > 0.05f) ? (fNow >= (fEnd * 0.38f)) : (rChr.GetStatusDuration() >= 0.26f);

            if (!bInWindow || (st == m_statusLastAttack))
                return;

            const int32 nPlr = rChr.GetPlayerNo();
            ATTACK_CMD eNext = ATK_NONE;

            switch (st)
            {
            case PLAYERTYPES::STATUS_ATTACK_B:
                // D(tap) -> F -> F chain
                if ((m_comboPlan == PLAN_DFF) && ExpansionCombat::IsMixupComboUnlocked(nPlr))
                    eNext = ATK_A;
                break;

            case PLAYERTYPES::STATUS_ATTACK_RUN:
                // Walk+F -> F -> ...
                if (m_comboPlan == PLAN_RUN_F)
                    eNext = ATK_A;
                break;

            case PLAYERTYPES::STATUS_ATTACK_A:
                if ((m_comboPlan == PLAN_FDF) && ExpansionCombat::IsMixupComboUnlocked(nPlr))
                    eNext = ATK_B; // F -> D
                else
                    eNext = ATK_A; // F -> F
                break;

            case PLAYERTYPES::STATUS_ATTACK_AA:
                if ((m_comboPlan == PLAN_FFD) || (m_comboPlan == PLAN_FFDD))
                    eNext = ATK_B; // F -> F -> D
                else
                    eNext = ATK_A; // F -> F -> F
                break;

            case PLAYERTYPES::STATUS_ATTACK_AAC:
                if ((m_comboPlan == PLAN_FDF) && ExpansionCombat::IsMixupComboUnlocked(nPlr))
                    eNext = ATK_A; // F -> D -> F
                else if ((m_comboPlan == PLAN_FFDD) && ExpansionCombat::IsHeavyChainUnlocked(nPlr))
                    eNext = ATK_B; // F -> F -> D -> D
                break;

            case PLAYERTYPES::STATUS_ATTACK_AAB:
                if (((m_comboPlan == PLAN_FFFD) || (m_comboPlan == PLAN_MASTER)) &&
                    ExpansionCombat::IsHeavyChainUnlocked(nPlr))
                {
                    eNext = (m_comboPlan == PLAN_FFFD) ? ATK_B : ATK_A;
                };
                break;

            case PLAYERTYPES::STATUS_ATTACK_AABB:
                if ((m_comboPlan == PLAN_MASTER) && ExpansionCombat::IsMasterFinisherUnlocked(nPlr))
                {
                    const bool bHasEnergy = (ExpansionCombat::GetAvailableEnergyLevel(nPlr) >= 1);
                    eNext = (bHasEnergy && (nNearbyCount >= 1)) ? ATK_B : ATK_A;
                };
                break;

            default:
                break;
            };

            if (eNext != ATK_NONE)
            {
                rOut.attack        = eNext;
                m_statusLastAttack = st;
                ++m_nComboStepsSent;
            };
        };

    private:
        TACTIC_MODE         m_mode;
        COMBO_PLAN          m_comboPlan;
        COMBO_PLAN          m_lastComboPlan;
        CEnemyCharacter*    m_pTarget;
        float               m_fThinkTimer;
        float               m_fTargetLockTimer;
        float               m_fModeTimer;
        float               m_fAttackCooldown;
        float               m_fDashCooldown;
        float               m_fRCooldown;
        float               m_fCounterWindow;
        float               m_fStrafeSign;
        float               m_fSmoothedDir;
        bool                m_bDirInit;
        int32               m_nDesiredChargeLv;
        int32               m_nComboStepsSent;
        PLAYERTYPES::STATUS m_statusLastAttack;
    };
};
