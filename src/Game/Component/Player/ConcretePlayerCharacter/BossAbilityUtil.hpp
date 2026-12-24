#pragma once

#include "ExpansionCombatSystem.hpp"
#include "CombatTiming.hpp"
#include "Game/System/Map/WorldMap.hpp"
#include "Game/Component/Enemy/Enemy.hpp"
#include "Game/Component/Enemy/EnemyCharacter.hpp"
#include "Game/Component/Enemy/CharacterCompositor.hpp"
#include "Game/Component/Effect/MagicManager.hpp"
#include "Game/Component/Effect/MagicID.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"
#include "Game/Component/Module/AccumulateModule.hpp"
#include "Game/System/Hit/HitAttackData.hpp"
#include "Game/System/Hit/HitAttackManager.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/System/Sound/GameSound.hpp"


//
//  Debug telemetry: every damage-capable event spawned by the expansion characters is logged
//  ([DBG][Boss] ...) so hit counts can be audited from tmnt2_debug.log (run with -dbg).
//
#define BOSSLOG(format, ...) OUTPUT("[DBG][Boss] " format "\n", ##__VA_ARGS__)


namespace BossAbilityUtil
{
    // The charge aura (blue column + ring) belongs to the CHARGING phase only. The original boss
    // moves have no such aura while the attack motion plays, so it is switched off for the whole
    // execution of D (called on attach AND every frame, because the base status turns it on).
    inline void HideChargeAura(CPlayerCharacter& rChr)
    {
        CAccumulateModule* pModule = static_cast<CAccumulateModule*>(rChr.GetModule(MODULETYPE::ACCUMULATE));
        if (pModule)
        {
            pModule->SetEffectOff();
            pModule->SetDrawOff();
        };
    };

    // Motion telemetry: which motion is really playing, its length and the player status.
    inline void LogMotion(const char* pszTag, CPlayerCharacter& rChr)
    {
        BOSSLOG("%s: status=%d motion=%s t=%.2f/%.2f", pszTag, static_cast<int>(rChr.GetStatus()),
                rChr.GetMotionName(), rChr.GetMotionTime(), rChr.GetMotionEndTime());
    };

    // Definitive ELITE_GUARD movement standard shared by all expansion characters:
    // fast, smooth, fluid running, turning, dodging, and aerial responsiveness.
    inline void ApplyEliteGuardMovementStandard(PLAYERTYPES::FEATURE& rFeature)
    {
        rFeature.m_fWalkMoveSpeed       = 2.8f;
        rFeature.m_fLiftWalkMoveSpeed   = 4.2f;
        rFeature.m_fRunMoveSpeed        = 7.0f;
        rFeature.m_fDashMoveSpeed       = 17.5f;
        rFeature.m_fDashTime            = 0.20f;
        rFeature.m_fJumpInitializeSpeed = 7.6f;
        rFeature.m_fAerialMoveSpeed     = 5.8f;
        rFeature.m_fAerialAcceleration  = 12.5f;
    };

    // Allows quick-tap D (energy level 0) to chain directly into F -> F (D -> F -> F mixup)
    // once mixup combos are unlocked and the attack's follow-up window opens.
    inline bool TryChainTapDToAttackA(CPlayerCharacter& rChr,
                                      CPlayerStateMachine& rSM,
                                      bool bWindowOpen)
    {
        if (!bWindowOpen)
            return false;

        if (!ExpansionCombat::IsMixupComboUnlocked(rChr.GetPlayerNo()))
            return false;

        if (!rChr.TestPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A))
            return false;

        rChr.ClearPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A);
        rSM.ChangeStatus(PLAYERTYPES::STATUS_ATTACK_A);
        return true;
    };
};

namespace BossAbilityUtil
{
    // Distinct living, non-ally enemies sorted by distance on the XZ plane (nearest first).
    inline int32 FindNearestEnemies(const RwV3d* pvFrom, RwV3d* pvOut, int32 nMaxOut, float fMaxDist, int32 owner, const RwV3d* facing = nullptr)
    {
        float afDistSq[8];
        RwV3d avPos[8];
        int32 nFound = 0;

        if (nMaxOut > 8)
            nMaxOut = 8;

        const float fMaxSq = fMaxDist * fMaxDist;

        if (Training::Active() && owner>=0 && owner<2 && nMaxOut>0 && CGameProperty::GetPlayerNum()==2)
        {
            RwV3d target;
            CGameProperty::Player(1-owner)->GetPosition(&target);
            const float dx=target.x-pvFrom->x, dz=target.z-pvFrom->z;
            const float d2=dx*dx+dz*dz;
            if (d2>fMaxSq || (facing && !CombatTiming::RushTarget(d2,dx*facing->x+dz*facing->z,target.y-pvFrom->y)))
                return 0;
            RwV3d from=*pvFrom,to=target;
            from.y+=.8f;
            to.y+=.8f;
            if (CWorldMap::CheckCollisionLine(&from,&to)) return 0;
            pvOut[0]=target;
            return 1;
        }

        const int32 nEnemyMax = CGameProperty::GetEnemyMax();
        for (int32 i = 0; i < nEnemyMax; ++i)
        {
            CEnemy* pEnemy = CGameProperty::GetEnemy(i);
            if (!pEnemy)
                continue;

            CEnemyCharacter* pChr = &pEnemy->Character();
            if (!pChr->IsHostileEnemy())
                continue;

            RwV3d vPos = Math::VECTOR3_ZERO;
            pChr->Compositor().GetPosition(&vPos);

            const float dx = vPos.x - pvFrom->x;
            const float dz = vPos.z - pvFrom->z;
            const float d2 = (dx * dx) + (dz * dz);
            if (d2 > fMaxSq)
                continue;

            if (facing)
            {
                if (!CombatTiming::RushTarget(d2, dx * facing->x + dz * facing->z, vPos.y - pvFrom->y))
                    continue;
                RwV3d from = *pvFrom, to = vPos;
                from.y += 0.8f;
                to.y += 0.8f;
                if (CWorldMap::CheckCollisionLine(&from, &to))
                    continue;
            }

            // insertion into the sorted list
            int32 at = nFound;
            while ((at > 0) && (afDistSq[at - 1] > d2))
                --at;

            if (at >= nMaxOut)
                continue;

            const int32 last = (nFound < nMaxOut) ? nFound : (nMaxOut - 1);
            for (int32 k = last; k > at; --k)
            {
                afDistSq[k] = afDistSq[k - 1];
                avPos[k]    = avPos[k - 1];
            };

            afDistSq[at] = d2;
            avPos[at]    = vPos;

            if (nFound < nMaxOut)
                ++nFound;
        };

        for (int32 i = 0; i < nFound; ++i)
            pvOut[i] = avPos[i];

        return nFound;
    };


    inline bool FindNearestEnemy(const RwV3d* pvFrom, RwV3d* pvOut, float fMaxDist, int32 owner)
    {
        return (FindNearestEnemies(pvFrom, pvOut, 1, fMaxDist, owner) == 1);
    };


    // World position of a skeleton bone (HAnim matrices are stored in world space).
    inline void GetBoneWorldPos(CCharacter& rChr, int32 idBone, RwV3d* pvOut)
    {
        *pvOut = *rChr.GetModel()->GetBonePositionFromID(idBone);
    };


    // One call = one magic = (at most) one damage event per target (the hit manager records hits per
    // attack object, so a single magic can not damage the same target twice).
    inline uint32 FireMagic(MAGICID::VALUE idMagic,
                            const RwV3d* pvPos,
                            const RwV3d* pvDir,
                            CPlayerCharacter* pOwner,
                            float fSpeed,
                            float fScale,
                            int32 nDamage)
    {
        uint32 hMagic = CMagicManager::Play(MAGICID::GetNameFromID(idMagic), pvPos, pvDir, pOwner, true);
        if (hMagic)
        {
            if (fScale  > 0.0f) CMagicManager::SetScale(hMagic, fScale);
            if (fSpeed  > 0.0f) CMagicManager::SetSpeed(hMagic, fSpeed);
            if (nDamage > 0)    CMagicManager::SetDamage(hMagic, nDamage);
        };

        BOSSLOG("magic=%s handle=%u speed=%.1f scale=%.1f damage=%d",
                MAGICID::GetNameFromID(idMagic), hMagic, fSpeed, fScale, nDamage);

        return hMagic;
    };


    //
    //  A chain of original motions played one after another (each step ends with the motion), with an
    //  optional forward movement window per step. Used for the movement/"R" abilities whose original
    //  enemy implementation is a motion chain (Shredder B1-B4, Usagi DAttack1-3, ...).
    //  Damage comes ONLY from the hit spheres stored in the original motion data.
    //
    struct BOSSCHAINSTEP
    {
        const char* m_pszMotion;
        float       m_fSpeed;         // forward speed while moving (0 = stand still)
        float       m_fMoveDelay;     // seconds after the step starts before moving
        float       m_fMoveTime;      // seconds of movement (<0 : until the motion ends, 0 : aim at nearest enemy)
    };


    class CBossChainAttack : public PlayerStatus::CAttackKnife
    {
    public:
        CBossChainAttack(const BOSSCHAINSTEP* pSteps, int32 nSteps, const char* pszTag, float fMotionSpeed)
        : m_pSteps(pSteps)
        , m_nSteps(nSteps)
        , m_pszTag(pszTag)
        , m_fMotionSpeed(fMotionSpeed)
        , m_step(0)
        , m_fTimer(0.0f)
        , m_fMoveLimit(-1.0f)
        , m_bActivated(false)
        {
            ;
        };

        virtual void OnAttach(void) override
        {
            // Enforce real limited R-key ammunition synchronized with the player's HUD counter.
            IGamePlayer* pGamePlr = CGameProperty::Player(Character().GetPlayerNo());
            if (!pGamePlr || (pGamePlr->GetShurikenNum() <= 0))
            {
                m_bActivated = false;
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
                return;
            };

            m_bActivated = true;
            pGamePlr->AddShurikenNum(-1);
            Character().SetPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);

            m_step = -1;
            Character().ResetAcceleration();
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(m_fMotionSpeed);
            CGameSound::PlayAttackSE(m_pPlayerChr);
            Advance();
        };

        virtual void OnDetach(void) override
        {
            Character().ClearPlayerFlag(PLAYERTYPES::FLAG_DISABLE_THROW_KNIFE);
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().ResetVelocity();
            PlayerStatus::CAttackKnife::OnDetach();
        };

        virtual void OnRun(void) override
        {
            if (!m_bActivated || (m_step < 0) || (m_step >= m_nSteps))
            {
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
                return;
            };

            m_fTimer += CGameProperty::GetElapsedTime();

            const BOSSCHAINSTEP& rStep = m_pSteps[m_step];

            const bool wall = Character().GetCollisionWall()->m_bHit;
            if (rStep.m_fSpeed > 0.0f)
            {
                const bool bMoving = !wall && (m_fTimer >= rStep.m_fMoveDelay) &&
                                     ((m_fMoveLimit < 0.0f) || (m_fTimer <= (rStep.m_fMoveDelay + m_fMoveLimit)));
                if (bMoving)
                {
                    RwV3d vVel = { 0.0f, 0.0f, rStep.m_fSpeed };
                    Character().RotateVectorByDirection(&vVel, &vVel);
                    Character().SetVelocity(&vVel);
                }
                else
                {
                    Character().ResetVelocity();
                };
            };

            const bool bDashDone = (rStep.m_fMoveTime == 0.0f) &&
                                   ((m_step + 1) < m_nSteps) &&
                                   (wall || m_fTimer >= (rStep.m_fMoveDelay + m_fMoveLimit));
            // Elite Guard's Run loop ends by distance. IsMotionEnd expects a one-shot.
            const bool loop = Character().GetID() == PLAYERID::ID_ELITE_GUARD &&
                              std::strcmp(rStep.m_pszMotion, "Run") == 0;
            const bool bEnd = bDashDone || (!loop && m_fTimer > 0.03f && Character().IsMotionEnd())
                              || (m_fTimer > 3.0f);
            if (bEnd)
            {
                if ((m_step + 1) < m_nSteps)
                    Advance();
                else
                    StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            };
        };

    private:
        void Advance(void)
        {
            ++m_step;
            m_fTimer = 0.0f;
            m_fMoveLimit = -1.0f;

            const BOSSCHAINSTEP& rStep = m_pSteps[m_step];

            Character().ResetVelocity();
            Character().ChangeMotion(rStep.m_pszMotion, true);

            if (rStep.m_fMoveTime == 0.0f)
            {
                // dash exactly as far as the nearest enemy (original Usagi: moveTime = distance / moveSpeed)
                RwV3d vMe = Math::VECTOR3_ZERO;
                Character().GetPosition(&vMe);

                RwV3d vEnemy = Math::VECTOR3_ZERO;
                RwV3d facing = Math::VECTOR3_ZERO;
                Character().RotateVectorByDirection(&facing, &Math::VECTOR3_AXIS_Z);
                if (FindNearestEnemies(&vMe, &vEnemy, 1, 12.0f, Character().GetPlayerNo(), &facing))
                {
                    const float dx = vEnemy.x - vMe.x;
                    const float dz = vEnemy.z - vMe.z;
                    float fDist = std::sqrt((dx * dx) + (dz * dz));

                    // Only assist aim toward targets in front of the character (never flip 180 deg backward!).
                    RwV3d vFront = Math::VECTOR3_ZERO;
                    Character().RotateVectorByDirection(&vFront, &Math::VECTOR3_AXIS_Z);
                    const float fDot = (fDist > 0.01f) ? (((dx * vFront.x) + (dz * vFront.z)) / fDist) : 1.0f;

                    if (fDot >= 0.35f)
                    {
                        Character().SetDirection(Math::ATan2(dx, dz));
                        float fStopDist = ((m_step + 1) < m_nSteps) ? 1.1f : 0.0f;
                        m_fMoveLimit = CombatTiming::RushTime(fDist, fStopDist, rStep.m_fSpeed);
                    }
                    else
                    {
                        m_fMoveLimit = 0.25f;
                    };
                }
                else
                {
                    m_fMoveLimit = 0.30f;
                };
            }
            else
            {
                m_fMoveLimit = rStep.m_fMoveTime;
            };

            BOSSLOG("%s chain step %d/%d motion=%s speed=%.1f moveLimit=%.2f",
                    m_pszTag, m_step + 1, m_nSteps, rStep.m_pszMotion, rStep.m_fSpeed, m_fMoveLimit);
        };

    private:
        const BOSSCHAINSTEP*    m_pSteps;
        int32                   m_nSteps;
        const char*             m_pszTag;
        float                   m_fMotionSpeed;
        int32                   m_step;
        float                   m_fTimer;
        float                   m_fMoveLimit;
        bool                    m_bActivated;
    };


    //
    //  Unified airborne jump-attack status for all expansion characters:
    //   - Preserves upward jump velocity when attacking while rising (never cancels the jump)
    //   - Synchronized single-hit-per-target airborne hit sphere (deduplicated via CHitAttackManager)
    //   - Smoothly returns to STATUS_AERIAL if the attack finishes while still high in the air
    //   - Ground-contact safety check prevents ever getting stuck in air
    //
    class CExpansionAttackJump : public CStatus
    {
    public:
        CExpansionAttackJump(const char* pszMotion,
                             float fForwardSpeed,
                             float fFallBoost,
                             int32 nAirDamage,
                             float fMotionSpeed = 1.15f)
        : m_pszMotion(pszMotion)
        , m_fForwardSpeed(fForwardSpeed)
        , m_fFallBoost(fFallBoost)
        , m_nAirDamage(nAirDamage)
        , m_fMotionSpeed(fMotionSpeed)
        , m_fTimer(0.0f)
        {
            ;
        };

        virtual bool IsEnableChangeStatus(PLAYERTYPES::STATUS status) override
        {
            PLAYERTYPES::STATUS aStatusArray[] =
            {
                PLAYERTYPES::STATUS_JUMP,
                PLAYERTYPES::STATUS_JUMP_2ND,
                PLAYERTYPES::STATUS_JUMP_WALL,
                PLAYERTYPES::STATUS_AERIAL,
                PLAYERTYPES::STATUS_AERIAL_MOVE,
            };
            return IsWithinStatusFromArray(status, aStatusArray, COUNT_OF(aStatusArray));
        };

        virtual void OnAttach(void) override
        {
            m_fTimer = 0.0f;

            Character().ChangeMotion(m_pszMotion, true);
            // The two plunges follow vertical velocity, including Hun's paused JAttack2.
            if (TracksDescent())
            {
                Character().StopMotion();
                Character().SetAerialMotionTime(Character().Feature().m_fJumpInitializeSpeed);
            }
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(m_fMotionSpeed);

            RwV3d vCurVel = Math::VECTOR3_ZERO;
            Character().GetVelocity(&vCurVel);

            const float fCurHoriz = std::sqrt((vCurVel.x * vCurVel.x) + (vCurVel.z * vCurVel.z));
            const float fFwd = (fCurHoriz > m_fForwardSpeed) ? fCurHoriz : m_fForwardSpeed;

            RwV3d vVelocity = { 0.0f, 0.0f, fFwd };
            Character().RotateVectorByDirection(&vVelocity, &vVelocity);

            if (vCurVel.y > 0.0f)
                vVelocity.y = vCurVel.y;
            else
                vVelocity.y = Clamp(vCurVel.y - m_fFallBoost, -7.5f, 0.0f);

            Character().SetVelocity(&vVelocity);
            Character().ResetAcceleration();

            CHARACTERTYPES::FLAG cflag = CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION
                                       | CHARACTERTYPES::FLAG_CLAMP_VELOCITY_XZ
                                       | CHARACTERTYPES::FLAG_CANCEL_GRAVITY;
            Character().ClearCharacterFlag(cflag);
            Character().SetPlayerFlag(PLAYERTYPES::FLAG_AERIAL_STATUS);

            CGameSound::PlayAttackSE(m_pPlayerChr);
        };

        bool TracksDescent()
        {
            return Character().GetID() == PLAYERID::ID_HUN ||
                   Character().GetID() == PLAYERID::ID_HOMELANDER;
        }

        virtual void OnDetach(void) override
        {
            BOSSLOG("Air end %s motion=%s t=%.3f/%.3f elapsed=%.3f", Character().GetName(),
                    Character().GetMotionName(), Character().GetMotionTime(), Character().GetMotionEndTime(), m_fTimer);
            Character().ClearMotionCtrlTime();
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
        };

        virtual void OnRun(void) override
        {
            m_fTimer += CGameProperty::GetElapsedTime();

            const CCharacter::COLLISIONWALLINFO* pWallInfo = Character().GetCollisionWall();
            ASSERT(pWallInfo);
            if (pWallInfo->m_bHit)
            {
                RwV3d vVelocity = Math::VECTOR3_ZERO;
                Character().GetVelocity(&vVelocity);
                vVelocity.x = 0.0f;
                vVelocity.z = 0.0f;
                Character().SetVelocity(&vVelocity);
            };

            const CCharacter::COLLISIONGROUNDINFO* pGroundInfo = Character().GetCollisionGround();
            RwV3d velocity = Math::VECTOR3_ZERO;
            Character().GetVelocity(&velocity);
            if (CombatTiming::Landed(pGroundInfo && pGroundInfo->m_bHit, velocity.y, m_fTimer))
            {
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_TOUCHDOWN);
                return;
            };

            if (TracksDescent())
                Character().SetAerialMotionTime(Character().Feature().m_fJumpInitializeSpeed);

            const float fMotionEnd   = Character().GetMotionEndTime();
            if (CombatTiming::AirHitActive(m_fTimer,Character().GetMotionTime(),fMotionEnd,TracksDescent()))
            {
                RwV3d vBody = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vBody);

                RwV3d vOffset = { 0.0f, -0.15f, 0.85f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwSphere sphere;
                Math::Vec3_Add(&sphere.center, &vBody, &vOffset);
                sphere.radius = 1.05f;

                CHitAttackData hitAttack;
                hitAttack.SetObject(Character().GetHandle());
                hitAttack.SetObjectPos(&vBody);
                hitAttack.SetShape(CHitAttackData::SHAPE_SPHERE);
                hitAttack.SetSphere(&sphere);
                hitAttack.SetAttackNo(0);
                hitAttack.SetMotion(Character().GetMotionName());
                hitAttack.SetPower(m_nAirDamage);
                hitAttack.SetStatus(CHitAttackData::STATUS_KNOCK);
                hitAttack.SetAntiguard(CHitAttackData::ANTIGUARD_ENABLE);
                Character().CalcAttackPower(hitAttack);
                CHitAttackManager::RegistAttack(&hitAttack);
            };

            // Do not cut long attacks at 750 ms. Landing still takes priority.
            if (CombatTiming::AirFinished(Character().IsMotionEnd(), m_fTimer, fMotionEnd, m_fMotionSpeed, TracksDescent()))
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_AERIAL);
        };

    private:
        const char* m_pszMotion;
        float       m_fForwardSpeed;
        float       m_fFallBoost;
        int32       m_nAirDamage;
        float       m_fMotionSpeed;
        float       m_fTimer;
    };
};
