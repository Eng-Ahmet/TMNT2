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
        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // Hun's "D" strike has no magic: damage comes from the motion hit spheres.
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        m_bFired = false;

        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  m_level = 1; break; // Ground slam + Wind Press ("B")
        case PLAYERTYPES::CHARGEPHASE_2ND:  m_level = 2; break; // Heavy smash ("C")
        case PLAYERTYPES::CHARGEPHASE_3RD:  m_level = 3; break; // Super Wind Press ("B", scale 1.6)
        default:                            m_level = 0; break; // Quick-tap spinning strike ("D", no magic)
        };

        static const char* s_apszMotion[4] = { "D", "B", "C", "B" };
        Character().ChangeMotion(s_apszMotion[m_level], true);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.08f);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        BOSSLOG("Hun D level=%d motion=%s len=%.2f chargePhase=%d",
                m_level, s_apszMotion[m_level], Character().GetMotionEndTime(),
                static_cast<int>(Character().GetChargePhase()));
    };


    void CAttackB::OnDetach(void)
    {
        LogMotion("D end", *m_pPlayerChr);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        PlayerStatus::CAttackB::OnDetach();
    };


    void CAttackB::OnRun(void)
    {
        HideChargeAura(Character());
        // original CBaseHunChr::CAttackBStatusObserver::Observing(): at FLAG_OCCURED_TIMING, ONE Wind Press
        const bool bWindPressLevel = (m_level == 1) || (m_level == 3);
        if (bWindPressLevel && !m_bFired && Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING))
        {
            m_bFired = true;

            RwV3d vFoot = Math::VECTOR3_ZERO;
            Character().GetFootPosition(&vFoot);

            RwV3d vOffset = { 0.0f, 0.0f, 0.9f };         // Hun B offset (Hun A: 0.5, scale 0.85)
            Character().RotateVectorByDirection(&vOffset, &vOffset);

            RwV3d vPos = Math::VECTOR3_ZERO;
            Math::Vec3_Add(&vPos, &vFoot, &vOffset);

            const float fScale = (m_level == 3) ? 1.6f : 1.0f;
            BOSSLOG("Hun D%d WindPress (scale=%.1f) at t=%.2f/%.2f",
                    m_level, fScale, Character().GetMotionTime(), Character().GetMotionEndTime());
            uint32 hMagic = FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, fScale, 0);
            if (hMagic)
                CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);

            CGameProperty::SetCameraVibration(0.75f, 1.0f, 8);
        };

        if (Character().IsMotionEnd())
        {
            if (bWindPressLevel && !m_bFired)
                BOSSLOG("Hun B finished without reaching its timing marker");

            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
        };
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
    parameter.m_feature.m_fWalkMoveSpeed        = 2.4f;
    parameter.m_feature.m_fLiftWalkMoveSpeed    = 3.8f;
    parameter.m_feature.m_fRunMoveSpeed         = 6.5f;
    parameter.m_feature.m_fDashMoveSpeed        = 15.5f;
    parameter.m_feature.m_fDashTime             = 0.25f;
    parameter.m_feature.m_fJumpInitializeSpeed  = 7.5f;
    parameter.m_feature.m_fAerialMoveSpeed      = 5.4f;
    parameter.m_feature.m_fAerialAcceleration   = 12.0f;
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
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new Hun::CAttackJump);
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
