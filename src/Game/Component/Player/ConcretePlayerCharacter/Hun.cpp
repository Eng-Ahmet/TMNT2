#include "Hun.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Gimmick/GimmickManager.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Hit/BodyHitData.hpp"
#include "Game/System/Hit/HitAttackData.hpp"
#include "Game/System/Sound/GameSound.hpp"

using namespace BossAbilityUtil;


namespace Hun
{
    DEFINE_ENABLED_STATUS_FOR(CAttackJump, { PLAYERTYPES::STATUS_JUMP,
                                             PLAYERTYPES::STATUS_JUMP_2ND,
                                             PLAYERTYPES::STATUS_JUMP_WALL,
                                             PLAYERTYPES::STATUS_AERIAL,
                                             PLAYERTYPES::STATUS_AERIAL_MOVE });


    void CAttackJump::OnAttach(void)
    {
        Character().ChangeMotion("JAttack2");

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVelocity, &Hun::JUMPATTACK_VELOCITY);
        Character().SetVelocity(&vVelocity);

        CHARACTERTYPES::FLAG cflag = CHARACTERTYPES::FLAG_FIXED_MODEL_ROTATION
                                   | CHARACTERTYPES::FLAG_CLAMP_VELOCITY_XZ;
        Character().ClearCharacterFlag(cflag);

        CGameSound::PlayAttackSE(m_pPlayerChr);
    };


    void CAttackJump::OnDetach(void)
    {
        ;
    };


    void CAttackJump::OnRun(void)
    {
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
    };


    //
    // *********************************************************************************
    //


    void CAttackAABBC::OnAttach(void)
    {
        PlayerStatus::CAttackAABBC::OnAttach();
        m_bEmpowered = (ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), 1) >= 1);
        m_bWaveFired = false;
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.08f);
    };


    void CAttackAABBC::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        PlayerStatus::CAttackAABBC::OnDetach();
    };


    void CAttackAABBC::OnRun(void)
    {
        if (m_bEmpowered && !m_bWaveFired && (Character().GetMotionTime() >= 0.32f))
        {
            m_bWaveFired = true;

            RwV3d vFoot = Math::VECTOR3_ZERO;
            Character().GetFootPosition(&vFoot);

            RwV3d vOffset = { 0.0f, 0.0f, 0.9f };
            Character().RotateVectorByDirection(&vOffset, &vOffset);

            RwV3d vPos = Math::VECTOR3_ZERO;
            Math::Vec3_Add(&vPos, &vFoot, &vOffset);

            uint32 hMagic = FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, 1.3f, 0);
            if (hMagic)
                CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);

            CGameProperty::SetCameraVibration(0.5f, 0.7f, 5);
            BOSSLOG("Hun AABBC empowered seismic finisher (scale=1.3)");
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // Empowered seismic shockwave is triggered in OnRun() when energy was consumed.
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        m_fTimer = 0.0f;
        m_bFired = false;

        int32 nRequestedLevel = 0;
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  nRequestedLevel = 1; break; // Lv1: Seismic Shockwave Slam ("B")
        case PLAYERTYPES::CHARGEPHASE_2ND:  nRequestedLevel = 2; break; // Lv2: Armored Juggernaut Bull-Charge Smash ("C")
        case PLAYERTYPES::CHARGEPHASE_3RD:  nRequestedLevel = 3; break; // Lv3: Titan Earthquake Whirlwind ("D")
        default:                            nRequestedLevel = 0; break; // Quick-tap spinning strike ("D", no magic)
        };

        m_level = ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), nRequestedLevel);

        static const char* s_apszMotion[4] = { "D", "B", "C", "D" };
        Character().ChangeMotion(s_apszMotion[m_level], true);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.08f);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        BOSSLOG("Hun D req=%d level=%d motion=%s len=%.2f energyRem=%.0f",
                nRequestedLevel, m_level, s_apszMotion[m_level], Character().GetMotionEndTime(),
                ExpansionCombat::GetEnergy(Character().GetPlayerNo()));
    };


    void CAttackB::OnDetach(void)
    {
        LogMotion("D end", *m_pPlayerChr);
        Character().ResetVelocity();
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        PlayerStatus::CAttackB::OnDetach();
    };


    void CAttackB::OnRun(void)
    {
        HideChargeAura(Character());
        const float dt = CGameProperty::GetElapsedTime();
        m_fTimer += dt;

        const float fMotionNowT = Character().GetMotionTime();
        const float fMotionEndT = Character().GetMotionEndTime();

        if (m_level == 0)
        {
            // Quick-tap D: spinning double-arm strike; supports D -> F -> F mixup
            if (TryChainTapDToAttackA(Character(), StateMachine(),
                                      fMotionNowT >= (fMotionEndT * 0.45f)))
                return;
        }
        else if (m_level == 1)
        {
            // Level 1 (30 energy): Seismic Shockwave Slam ("B") at timing marker (or 55% fallback)
            const bool bTrigger = Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING)
                               || ((fMotionEndT > 0.0f) && (fMotionNowT >= (fMotionEndT * 0.55f)));
            if (!m_bFired && bTrigger)
            {
                m_bFired = true;

                RwV3d vFoot = Math::VECTOR3_ZERO;
                Character().GetFootPosition(&vFoot);

                RwV3d vOffset = { 0.0f, 0.0f, 0.9f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vPos = Math::VECTOR3_ZERO;
                Math::Vec3_Add(&vPos, &vFoot, &vOffset);

                BOSSLOG("Hun D1 Seismic Slam WindPress (scale=1.0) at t=%.2f/%.2f", fMotionNowT, fMotionEndT);
                uint32 hMagic = FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, 1.0f, 0);
                if (hMagic)
                    CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);

                CGameProperty::SetCameraVibration(0.65f, 0.9f, 7);
            };
        }
        else if (m_level == 2)
        {
            // Level 2 (65 energy): Armored Juggernaut Bull-Charge Smash ("C")
            // Surges forward at 11.0 m/s during wind-up into his crushing overhead impact.
            const CCharacter::COLLISIONWALLINFO* pWall = Character().GetCollisionWall();
            if ((m_fTimer >= 0.05f) && (m_fTimer <= 0.34f) && !(pWall && pWall->m_bHit))
            {
                RwV3d vVel = { 0.0f, 0.0f, 11.0f };
                Character().RotateVectorByDirection(&vVel, &vVel);
                Character().SetVelocity(&vVel);
            }
            else
            {
                Character().ResetVelocity();
            };

            if (!m_bFired && (m_fTimer >= 0.34f))
            {
                m_bFired = true;
                CGameProperty::SetCameraVibration(0.45f, 0.6f, 5);
                BOSSLOG("Hun D2 Juggernaut Bull-Charge Smash impact at t=%.2f/%.2f", fMotionNowT, fMotionEndT);
            };
        }
        else if (m_level == 3)
        {
            // Level 3 (100 energy): Titan Earthquake Whirlwind ("D")
            // Advances through enemies while spinning, unleashing a massive 1.8x quake wave.
            const CCharacter::COLLISIONWALLINFO* pWall = Character().GetCollisionWall();
            if ((fMotionNowT < (fMotionEndT * 0.85f)) && !(pWall && pWall->m_bHit))
            {
                RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 1.25f };
                Character().RotateVectorByDirection(&vVel, &vVel);
                Character().SetVelocity(&vVel);
            }
            else
            {
                Character().ResetVelocity();
            };

            if (!m_bFired && (fMotionNowT >= 0.30f))
            {
                m_bFired = true;

                RwV3d vFoot = Math::VECTOR3_ZERO;
                Character().GetFootPosition(&vFoot);

                RwV3d vOffset = { 0.0f, 0.0f, 1.0f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vPos = Math::VECTOR3_ZERO;
                Math::Vec3_Add(&vPos, &vFoot, &vOffset);

                BOSSLOG("Hun D3 Titan Earthquake Whirlwind (scale=1.8) at t=%.2f/%.2f", fMotionNowT, fMotionEndT);
                uint32 hMagic = FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, 1.8f, 0);
                if (hMagic)
                    CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);

                CGameProperty::SetCameraVibration(1.0f, 1.2f, 10);
            };
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Intentionally empty: effects are spawned from OnRun() at the ORIGINAL motion timing marker.
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CPush, { PLAYERTYPES::STATUS_IDLE,
                                       PLAYERTYPES::STATUS_WALK,
                                       PLAYERTYPES::STATUS_RUN });


    void CPush::OnAttach(void)
    {
        Character().ChangeMotion("Walk");

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().GetVelocity(&vVelocity);
        vVelocity.y = 0.0f;
        Character().SetVelocity(&vVelocity);

        BOSSLOG("Hun CPush started");
    };


    void CPush::OnDetach(void)
    {
        Character().ResetVelocity();
        BOSSLOG("Hun CPush ended");
    };


    void CPush::OnRun(void)
    {
        if (!Character().TestPlayerFlag(PLAYERTYPES::FLAG_PUSH))
        {
            Character().ResetVelocity();
            return;
        };

        const CPlayerCharacter::COLLISIONWALLINFO* pWallInfo = Character().GetCollisionWall();
        if (!pWallInfo || (pWallInfo->m_gimmickinfo.m_szGimmickObjName[0] == '\0'))
        {
            Character().ResetVelocity();
            return;
        };

        RwV3d vToGimmick = Math::VECTOR3_ZERO;
        Math::Vec3_Negate(&vToGimmick, &pWallInfo->m_vNormal);
        vToGimmick.y = 0.0f;

        if (Math::Vec3_Length(&vToGimmick) <= FLT_EPSILON)
        {
            Character().ResetVelocity();
            return;
        };

        Math::Vec3_Normalize(&vToGimmick, &vToGimmick);

        RwV3d vCharDir = { 0.0f, 0.0f, 1.0f };
        Character().RotateVectorByDirection(&vCharDir, &vCharDir);

        // Keep Hun aligned perpendicular to the push face while the player pushes within
        // the ~30 deg cone so CPushingGimmickMove's 15 deg check succeeds without sideways slip.
        // If the player steers outside the cone, leave direction untouched so ToGimmickMessageModule exits cleanly.
        if (Math::Vec3_Dot(&vCharDir, &vToGimmick) <= Math::Cos(MATH_DEG2RAD(29.880f)))
        {
            Character().ResetVelocity();
            return;
        };

        Character().SetDirectionFromVector(&vToGimmick);

        RwV3d vVelocity = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed };
        Character().RotateVectorByDirection(&vVelocity, &vVelocity);
        Character().SetVelocity(&vVelocity);

        CGimmickManager::PostEvent(pWallInfo->m_gimmickinfo.m_szGimmickObjName,
                                   Character().GetName(),
                                   GIMMICKTYPES::EVENTTYPE_ACTIVATE);
    };
}; /* namespace Hun */


CHun::CHun(GAMETYPES::COSTUME costume)
: CPlayerCharacter("hun", PLAYERID::ID_HUN, costume)
{
    // Original Hun B ("enemy083") from Common/Stage/ST56NB.lpac
    // Boss speeds: walk 2.0, run 5.8, dash 10.4 -> moderate improvement only.
    CPlayerCharacter::PARAMETER parameter = {};
    parameter.m_chrparameter.m_bToon            = true;
    parameter.m_chrparameter.m_pszModelName     = "enemy083";
    parameter.m_chrparameter.m_pszMotionSetName = "enemy083";
    ApplyEliteGuardMovementStandard(parameter.m_feature);
    parameter.m_feature.m_nKnifeAttachBoneID    = 3;

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    // R: Hun's original "A" punch, with a gap-closing step at the rig's run speed (engine-level movement,
    //    the original boss aims instead of stepping; documented in .agent/combat-audit.md)
    static const BOSSCHAINSTEP s_aPunchChain[] =
    {
        { "A", 6.5f, 0.10f, 0.0f },
    };

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_PUSH,         new Hun::CPush);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,
                                            new CExpansionAttackJump("JAttack2", 6.8f, 2.8f, 22, 1.15f));
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new Hun::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new Hun::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE,
                                            new CBossChainAttack(s_aPunchChain, COUNT_OF(s_aPunchChain), "Hun-R", 1.05f));

    Initialize(&parameter);

    // Boss rig "enemy083" has body-hit sphere radius 1.00m vs map collision radius 0.65m.
    // Push rocks (pushrock2x2 r=0.92, pushrock3x3 r=1.45) require bodyR <= mapR (like Raphael/Casey 0.60/0.60)
    // so wall collision contacts the push face before body-hit sphere repulsion pushes Hun sideways off the rock.
    for (int32 i = 0; i < m_nNumBodyHitData; ++i)
    {
        if (m_apBodyHitData[i] && (m_apBodyHitData[i]->GetHitRadius() > 0.60f))
            m_apBodyHitData[i]->SetHitRadius(0.60f);
    };

    m_pModuleMan->Include(CCircleShadowModule::New(this, 2.5f, 2.5f, false));
};


CHun::~CHun(void)
{
    ;
};
