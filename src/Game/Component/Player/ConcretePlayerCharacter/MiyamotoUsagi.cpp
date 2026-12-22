#include "MiyamotoUsagi.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/MagicManager.hpp"
#include "Game/Component/Effect/MagicID.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Sound/GameSound.hpp"


namespace MiyamotoUsagi
{
    DEFINE_ENABLED_STATUS_FOR(CAttackJump, { PLAYERTYPES::STATUS_JUMP,
                                             PLAYERTYPES::STATUS_JUMP_2ND,
                                             PLAYERTYPES::STATUS_JUMP_WALL,
                                             PLAYERTYPES::STATUS_AERIAL,
                                             PLAYERTYPES::STATUS_AERIAL_MOVE });


    void CAttackJump::OnAttach(void)
    {
        Character().ChangeMotion("JAttack");

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVelocity, &MiyamotoUsagi::JUMPATTACK_VELOCITY);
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
        Character().SetMotionSpeed(1.18f);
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
        // Authentic Miyamoto Usagi iaido katana flash + wind burst (from 085MiyamotoUsagi.cpp)
        RwV3d vBody = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vBody);
        CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);

        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        CMagicManager::CParameter param;
        param.SetPositon(&vFoot);
        param.SetDirection(Character().GetDirection());
        param.SetObject(m_pPlayerChr);

        uint32 hMagic = CMagicManager::Play(MAGICID::ID_WINDPRESS, &param);
        if (hMagic)
            CMagicManager::SetDamage(hMagic, 24);
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        m_bDischarged = false;
        PlayerStatus::CAttackB::OnAttach();

        // Authentic Usagi attack motions per charge level
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_2ND: Character().ChangeMotion("DAttack1", true); break;
        case PLAYERTYPES::CHARGEPHASE_3RD: Character().ChangeMotion("DAttack3", true); break;
        default:                           Character().ChangeMotion("BB", true);        break;
        };

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.18f);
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
        // Authentic Miyamoto Usagi samurai blade flash + forward dash/wind burst
        RwV3d vBody = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vBody);
        CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);

        RwV3d vDashLocal = { 0.0f, 0.0f, (step == MAGIC_GENERIC::STEP_THREE) ? 14.0f : 10.0f };
        RwV3d vDashVel = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vDashVel, &vDashLocal);
        Character().SetVelocity(&vDashVel);

        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        CMagicManager::CParameter param;
        param.SetPositon(&vFoot);
        param.SetDirection(Character().GetDirection());
        param.SetObject(m_pPlayerChr);

        int32 nDmg = (step == MAGIC_GENERIC::STEP_THREE) ? 28 : ((step == MAGIC_GENERIC::STEP_TWO) ? 22 : 16);
        uint32 hMagic = CMagicManager::Play(MAGICID::ID_WINDPRESS, &param);
        if (hMagic)
            CMagicManager::SetDamage(hMagic, nDmg);
    };


    void CAttackSpeedDash::OnAttach(void)
    {
        // R = Usagi's authentic Kick + crescent wind blade
        Character().ChangeMotion("Kick", true);
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.35f);

        RwV3d vBody = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vBody);
        CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);

        RwV3d vLocal = { 0.0f, 0.0f, 7.0f };
        RwV3d vVel = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVel, &vLocal);
        Character().SetVelocity(&vVel);

        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);
        CMagicManager::CParameter param;
        param.SetPositon(&vFoot);
        param.SetDirection(Character().GetDirection());
        param.SetObject(m_pPlayerChr);
        uint32 hMagic = CMagicManager::Play(MAGICID::ID_WINDPRESS, &param);
        if (hMagic)
            CMagicManager::SetDamage(hMagic, 20);

        CGameSound::PlayAttackSE(m_pPlayerChr);
    };


    void CAttackSpeedDash::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
    };


    void CAttackSpeedDash::OnRun(void)
    {
        if (Character().IsMotionEnd() || StateMachine().GetStatusDuration() >= 0.45f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };
}; /* namespace MiyamotoUsagi */


CMiyamotoUsagi::CMiyamotoUsagi(GAMETYPES::COSTUME costume)
: CPlayerCharacter("usagi", PLAYERID::ID_USAGI, costume)
{
    // Original Miyamoto Usagi ("enemy085") from Common/Stage/ST60X_D09.lpac
    CPlayerCharacter::PARAMETER parameter = {};
    parameter.m_chrparameter.m_bToon            = true;
    parameter.m_chrparameter.m_pszModelName     = "enemy085";
    parameter.m_chrparameter.m_pszMotionSetName = "enemy085";
    parameter.m_feature.m_fWalkMoveSpeed        = 3.0f;
    parameter.m_feature.m_fLiftWalkMoveSpeed    = 4.4f;
    parameter.m_feature.m_fRunMoveSpeed         = 7.6f;
    parameter.m_feature.m_fDashMoveSpeed        = 21.0f;
    parameter.m_feature.m_fDashTime             = 0.22f;
    parameter.m_feature.m_fJumpInitializeSpeed  = 7.7f;
    parameter.m_feature.m_fAerialMoveSpeed      = 6.0f;
    parameter.m_feature.m_fAerialAcceleration   = 12.5f;
    parameter.m_feature.m_nKnifeAttachBoneID    = 3;

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new MiyamotoUsagi::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new MiyamotoUsagi::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new MiyamotoUsagi::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE, new MiyamotoUsagi::CAttackSpeedDash);

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 1.6f, 1.6f, false));
};


CMiyamotoUsagi::~CMiyamotoUsagi(void)
{
    ;
};
