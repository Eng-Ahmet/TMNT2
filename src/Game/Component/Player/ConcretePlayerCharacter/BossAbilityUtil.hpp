#pragma once

#include "Game/Component/Enemy/Enemy.hpp"
#include "Game/Component/Enemy/EnemyCharacter.hpp"
#include "Game/Component/Enemy/CharacterCompositor.hpp"
#include "Game/Component/Effect/MagicManager.hpp"
#include "Game/Component/Effect/MagicID.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"
#include "Game/Component/Module/AccumulateModule.hpp"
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
};

namespace BossAbilityUtil
{
    // Distinct living, non-ally enemies sorted by distance on the XZ plane (nearest first).
    inline int32 FindNearestEnemies(const RwV3d* pvFrom, RwV3d* pvOut, int32 nMaxOut, float fMaxDist)
    {
        float afDistSq[8];
        RwV3d avPos[8];
        int32 nFound = 0;

        if (nMaxOut > 8)
            nMaxOut = 8;

        const float fMaxSq = fMaxDist * fMaxDist;

        const int32 nEnemyMax = CGameProperty::GetEnemyMax();
        for (int32 i = 0; i < nEnemyMax; ++i)
        {
            CEnemy* pEnemy = CGameProperty::GetEnemy(i);
            if (!pEnemy)
                continue;

            CEnemyCharacter* pChr = &pEnemy->Character();
            if (pChr->IsFriendlyAlly() || pChr->TestFlag(ENEMYTYPES::FLAG_DEATH_STATUS))
                continue;

            RwV3d vPos = Math::VECTOR3_ZERO;
            pChr->Compositor().GetPosition(&vPos);

            const float dx = vPos.x - pvFrom->x;
            const float dz = vPos.z - pvFrom->z;
            const float d2 = (dx * dx) + (dz * dz);
            if (d2 > fMaxSq)
                continue;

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


    inline bool FindNearestEnemy(const RwV3d* pvFrom, RwV3d* pvOut, float fMaxDist)
    {
        return (FindNearestEnemies(pvFrom, pvOut, 1, fMaxDist) == 1);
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
        {
            ;
        };

        virtual void OnAttach(void) override
        {
            m_step = -1;
            Character().ResetAcceleration();
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(m_fMotionSpeed);
            CGameSound::PlayAttackSE(m_pPlayerChr);
            Advance();
        };

        virtual void OnDetach(void) override
        {
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().ResetVelocity();
            PlayerStatus::CAttackKnife::OnDetach();
        };

        virtual void OnRun(void) override
        {
            m_fTimer += CGameProperty::GetElapsedTime();

            const BOSSCHAINSTEP& rStep = m_pSteps[m_step];

            if (rStep.m_fSpeed > 0.0f)
            {
                const bool bMoving = (m_fTimer >= rStep.m_fMoveDelay) &&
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

            const bool bEnd = ((m_fTimer > 0.03f) && Character().IsMotionEnd()) || (m_fTimer > 3.0f);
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
                if (FindNearestEnemy(&vMe, &vEnemy, 12.0f))
                {
                    const float dx = vEnemy.x - vMe.x;
                    const float dz = vEnemy.z - vMe.z;
                    Character().SetDirection(Math::ATan2(dx, dz));

                    float fTime = std::sqrt((dx * dx) + (dz * dz)) / rStep.m_fSpeed;
                    m_fMoveLimit = Clamp(fTime, 0.12f, 0.70f);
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
    };
};
