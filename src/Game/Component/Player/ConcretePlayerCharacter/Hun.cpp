#include "Hun.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/MagicManager.hpp"
#include "Game/Component/Effect/MagicID.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Sound/GameSound.hpp"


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
        m_bDischarged = false;
        PlayerStatus::CAttackAABBC::OnAttach();
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);
    };


    void CAttackAABBC::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        PlayerStatus::CAttackAABBC::OnDetach();
    };


    void CAttackAABBC::OnRun(void)
    {
        if (!m_bDischarged)
        {
            float fTime = Character().GetMotionTime();
            float fEnd  = Character().GetMotionEndTime();
            if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) ||
                (fEnd > 0.0f && fTime >= (fEnd * 0.35f)))
            {
                m_bDischarged = true;
                OnDischargeWave();
            };
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // Authentic Hun ground shockwave + burst smoke (from BaseHunChr.cpp)
        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        CEffectManager::Play(EFFECTID::ID_WHITESMOKE, &vFoot);

        CMagicManager::CParameter param;
        param.SetPositon(&vFoot);
        param.SetDirection(Character().GetDirection());
        param.SetObject(m_pPlayerChr);

        uint32 hMagic = CMagicManager::Play(MAGICID::ID_WINDPRESS, &param);
        if (hMagic)
            CMagicManager::SetDamage(hMagic, 28);
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        m_bDischarged = false;
        PlayerStatus::CAttackB::OnAttach();

        // Authentic Hun attack motions per charge level
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_2ND: Character().ChangeMotion("C", true); break;
        case PLAYERTYPES::CHARGEPHASE_3RD: Character().ChangeMotion("D", true); break;
        default:                           Character().ChangeMotion("B", true); break;
        };

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);
    };


    void CAttackB::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        PlayerStatus::CAttackB::OnDetach();
    };


    void CAttackB::OnRun(void)
    {
        if (!m_bDischarged)
        {
            float fTime = Character().GetMotionTime();
            float fEnd  = Character().GetMotionEndTime();
            if (Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) ||
                (fEnd > 0.0f && fTime >= (fEnd * 0.32f)))
            {
                m_bDischarged = true;

                MAGIC_GENERIC::STEP step = MAGIC_GENERIC::STEP_ONE;
                switch (Character().GetChargePhase())
                {
                case PLAYERTYPES::CHARGEPHASE_2ND: step = MAGIC_GENERIC::STEP_TWO;   break;
                case PLAYERTYPES::CHARGEPHASE_3RD: step = MAGIC_GENERIC::STEP_THREE; break;
                default:                           step = MAGIC_GENERIC::STEP_ONE;   break;
                };

                OnDischargeWave(step);
            };
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Authentic Hun ground shockwave (from BaseHunChr.cpp)
        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        CEffectManager::Play(EFFECTID::ID_WHITESMOKE, &vFoot);

        CMagicManager::CParameter param;
        param.SetPositon(&vFoot);
        param.SetDirection(Character().GetDirection());
        param.SetObject(m_pPlayerChr);

        int32 nDmg = (step == MAGIC_GENERIC::STEP_THREE) ? 34 : ((step == MAGIC_GENERIC::STEP_TWO) ? 26 : 18);
        uint32 hMagic = CMagicManager::Play(MAGICID::ID_WINDPRESS, &param);
        if (hMagic)
            CMagicManager::SetDamage(hMagic, nDmg);
    };


    void CAttackBurstDash::OnAttach(void)
    {
        // R = Hun's heavy Jump-Attack slam (JAttack1) + ground shockwave
        Character().ChangeMotion("JAttack1", true);
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.25f);

        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);
        CEffectManager::Play(EFFECTID::ID_WHITESMOKE, &vFoot);

        RwV3d vLocal = { 0.0f, 0.0f, 14.0f };
        RwV3d vVel = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVel, &vLocal);
        Character().SetVelocity(&vVel);

        CGameSound::PlayAttackSE(m_pPlayerChr);
    };


    void CAttackBurstDash::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
    };


    void CAttackBurstDash::OnRun(void)
    {
        if (Character().IsMotionEnd() || StateMachine().GetStatusDuration() >= 0.45f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };
}; /* namespace Hun */


CHun::CHun(GAMETYPES::COSTUME costume)
: CPlayerCharacter("hun", PLAYERID::ID_HUN, costume)
{
    // Original Hun ("enemy083") from Common/Stage/ST56NB.lpac
    // Original boss speeds: walk=2.0, run=5.8, dash=10.4 -> moderate +12% improvement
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

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new Hun::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new Hun::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new Hun::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE, new Hun::CAttackBurstDash);

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 2.5f, 2.5f, false));
};


CHun::~CHun(void)
{
    ;
};
