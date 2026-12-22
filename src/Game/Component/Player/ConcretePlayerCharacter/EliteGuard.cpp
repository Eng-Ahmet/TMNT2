#include "EliteGuard.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/Component/Enemy/Enemy.hpp"
#include "Game/Component/Enemy/EnemyCharacter.hpp"
#include "Game/Component/Enemy/CharacterCompositor.hpp"
#include "Game/Component/Enemy/EnemyUtils.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/System/Sound/GameSound.hpp"


namespace EliteGuard
{
    DEFINE_ENABLED_STATUS_FOR(CAttackJump, { PLAYERTYPES::STATUS_JUMP,
                                             PLAYERTYPES::STATUS_JUMP_2ND,
                                             PLAYERTYPES::STATUS_JUMP_WALL,
                                             PLAYERTYPES::STATUS_AERIAL,
                                             PLAYERTYPES::STATUS_AERIAL_MOVE });


    void CAttackJump::OnAttach(void)
    {
        Character().ChangeMotion("B");

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVelocity, &EliteGuard::JUMPATTACK_VELOCITY);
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
        Character().SetMotionSpeed(1.15f);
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
                (fEnd > 0.0f && fTime >= (fEnd * 0.30f)))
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
        // Authentic Foot Elite A spin/dash burst (from BaseEliteFootChr.cpp)
        RwV3d vBody = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vBody);
        CEffectManager::Play(EFFECTID::ID_ALL_DASH2, &vBody, Character().GetDirection());

        RwV3d vLocal = { 0.0f, 0.0f, 11.0f };
        RwV3d vVel = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVel, &vLocal);
        Character().SetVelocity(&vVel);
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        m_bDischarged = false;
        PlayerStatus::CAttackB::OnAttach();

        // Authentic Elite Foot motions per charge level
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_2ND: Character().ChangeMotion("AAB", true); break;
        case PLAYERTYPES::CHARGEPHASE_3RD: Character().ChangeMotion("AAC", true); break;
        default:                           Character().ChangeMotion("B", true);   break;
        };

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.15f);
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
                (fEnd > 0.0f && fTime >= (fEnd * 0.30f)))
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


    static void SummonShadowClones(CPlayerCharacter* pOwner, int32 nCount)
    {
        RwV3d vBasePos = Math::VECTOR3_ZERO;
        pOwner->GetFootPosition(&vBasePos);
        float fDir = pOwner->GetDirection();

        CEffectManager::Play(EFFECTID::ID_WARP_START, &vBasePos);

        for (int32 i = 0; i < nCount; ++i)
        {
            float fAngleOffset = (nCount == 1) ? 0.0f : ((i - (nCount - 1) * 0.5f) * 0.9f);
            RwV3d vLocal = { Math::Sin(fAngleOffset) * 1.4f, 0.0f, 1.2f + Math::Cos(fAngleOffset) * 0.4f };
            RwV3d vWorld = Math::VECTOR3_ZERO;
            pOwner->RotateVectorByDirection(&vWorld, &vLocal);
            Math::Vec3_Add(&vWorld, &vWorld, &vBasePos);

            ENEMYTYPES::CREATEINFO createInfo;
            std::memset(&createInfo, 0, sizeof(createInfo));
            createInfo.m_idEnemy    = ENEMYID::ID_ELITE_FOOT_DUMMY_A;
            createInfo.m_vPosition  = vWorld;
            createInfo.m_fDirection = fDir;
            createInfo.m_status     = ENEMYTYPES::STATUS_IDLE;
            createInfo.m_iPattern   = 0;
            createInfo.m_fRadius    = 100.0f;

            CEnemy* pEnemy = CEnemy::New(&createInfo);
            if (!pEnemy)
                continue;

            pEnemy->Start();

            CEnemyCharacter& dummyChr = pEnemy->Character();
            if (dummyChr.Compositor().GetModel())
            {
                RwRGBA col = dummyChr.Compositor().GetModel()->GetColor();
                col.red   = static_cast<RwUInt8>(static_cast<float>(col.red)   * 0.35f);
                col.green = static_cast<RwUInt8>(static_cast<float>(col.green) * 0.35f);
                col.blue  = static_cast<RwUInt8>(static_cast<float>(col.blue)  * 0.35f);
                dummyChr.Compositor().GetModel()->SetColor(col);
            };

            CEnemyUtils::SetAmbientLightEnable(&dummyChr.Compositor(), false);
            dummyChr.Compositor().SetDirection(fDir);
            dummyChr.Compositor().SetPosition(&vWorld);
            dummyChr.Compositor().ChangeMotion("Idle", true);
            dummyChr.SetFriendlyAlly(12.0f);

            CEffectManager::Play(EFFECTID::ID_WARP_START, &vWorld);
        };
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Authentic Foot Elite A Bunshin (Shadow Clone) ability:
        // Level 1 = 1 clone, Level 2 = 2 clones, Level 3 = 3 clones (all friendly to players!)
        int32 nClones = (step == MAGIC_GENERIC::STEP_THREE) ? 3 : ((step == MAGIC_GENERIC::STEP_TWO) ? 2 : 1);
        SummonShadowClones(m_pPlayerChr, nClones);
    };


    void CAttackDashWarp::OnAttach(void)
    {
        Character().ChangeMotion("AAB");
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.35f);

        RwV3d vBody = Math::VECTOR3_ZERO;
        Character().GetBodyPosition(&vBody);
        CEffectManager::Play(EFFECTID::ID_WARP_START, &vBody);
        CEffectManager::Play(EFFECTID::ID_ALL_DASH2, &vBody, Character().GetDirection());

        // R = shadow teleport: warp right behind the nearest enemy, then strike
        RwV3d vMe = Math::VECTOR3_ZERO;
        Character().GetPosition(&vMe);
        RwV3d vEnemy = Math::VECTOR3_ZERO;
        if (BossAbilityUtil::FindNearestEnemy(&vMe, &vEnemy, 12.0f))
        {
            float dx = vEnemy.x - vMe.x;
            float dz = vEnemy.z - vMe.z;
            float fDir = Math::ATan2(dx, dz);
            RwV3d vBehind = vEnemy;
            vBehind.x += Math::Sin(fDir) * 1.5f;
            vBehind.z += Math::Cos(fDir) * 1.5f;
            vBehind.y = vMe.y;
            Character().SetPosition(&vBehind);
            Character().SetDirection(fDir + MATH_PI);
            CEffectManager::Play(EFFECTID::ID_WARP_START, &vBehind);
        }
        else
        {
            RwV3d vLocal = { 0.0f, 0.0f, 15.0f };
            RwV3d vVel = Math::VECTOR3_ZERO;
            Character().RotateVectorByDirection(&vVel, &vLocal);
            Character().SetVelocity(&vVel);
        };

        CGameSound::PlayAttackSE(m_pPlayerChr);
    };


    void CAttackDashWarp::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
    };


    void CAttackDashWarp::OnRun(void)
    {
        if (Character().IsMotionEnd() || StateMachine().GetStatusDuration() >= 0.45f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };
}; /* namespace EliteGuard */


CEliteGuard::CEliteGuard(GAMETYPES::COSTUME costume)
: CPlayerCharacter("eliteguard", PLAYERID::ID_ELITE_GUARD, costume)
{
    // Original Foot Elite A ("enemy076") from Common/Stage/ST52FB.lpac
    // Original boss speeds: walk=2.16, run=5.7, dash=10.4 -> moderate +15% improvement
    CPlayerCharacter::PARAMETER parameter = {};
    parameter.m_chrparameter.m_bToon            = true;
    parameter.m_chrparameter.m_pszModelName     = "enemy076";
    parameter.m_chrparameter.m_pszMotionSetName = "enemy076";
    parameter.m_feature.m_fWalkMoveSpeed        = 2.6f;
    parameter.m_feature.m_fLiftWalkMoveSpeed    = 4.0f;
    parameter.m_feature.m_fRunMoveSpeed         = 6.6f;
    parameter.m_feature.m_fDashMoveSpeed        = 16.5f;
    parameter.m_feature.m_fDashTime             = 0.22f;
    parameter.m_feature.m_fJumpInitializeSpeed  = 7.5f;
    parameter.m_feature.m_fAerialMoveSpeed      = 5.6f;
    parameter.m_feature.m_fAerialAcceleration   = 12.0f;
    parameter.m_feature.m_nKnifeAttachBoneID    = 3;

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new EliteGuard::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new EliteGuard::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new EliteGuard::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE, new EliteGuard::CAttackDashWarp);

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 2.0f, 2.0f, false));
};


CEliteGuard::~CEliteGuard(void)
{
    ;
};
