#include "EliteGuard.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/Component/Enemy/EnemyUtils.hpp"
#include "Game/System/Sound/GameSound.hpp"

using namespace BossAbilityUtil;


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
        PlayerStatus::CAttackAABBC::OnAttach();
        // original CSpinAttackStatusObserver uses "AAA" (6 hit spheres, REPEAT) for 1.0s
        Character().ChangeMotion("AAA", true);
        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);
        m_fSpinTimer = 0.0f;
    };


    void CAttackAABBC::OnDetach(void)
    {
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().ResetVelocity();
        PlayerStatus::CAttackAABBC::OnDetach();
    };


    void CAttackAABBC::OnRun(void)
    {
        m_fSpinTimer += CGameProperty::GetElapsedTime();

        // original spin: forward movement at run speed * 1.2 for the length of the spin
        RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 1.2f };
        Character().RotateVectorByDirection(&vVel, &vVel);
        Character().SetVelocity(&vVel);

        if (m_fSpinTimer >= 1.0f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // The spin attack has no magic: damage comes from the motion hit spheres.
    };


    //
    // *********************************************************************************
    //


    static void SummonShadowClones(CPlayerCharacter* pOwner, int32 nCount)
    {
        RwV3d vBasePos = Math::VECTOR3_ZERO;
        pOwner->GetFootPosition(&vBasePos);
        const float fDir = pOwner->GetDirection();

        for (int32 i = 0; i < nCount; ++i)
        {
            const float fAngleOffset = (nCount == 1) ? 0.0f : ((i - (nCount - 1) * 0.5f) * 0.9f);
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
            {
                BOSSLOG("EliteGuard clone #%d could not be created (enemy pool full?)", i + 1);
                continue;
            };

            pEnemy->Start();

            CEnemyCharacter& rDummy = pEnemy->Character();
            if (rDummy.Compositor().GetModel())
            {
                RwRGBA col = rDummy.Compositor().GetModel()->GetColor();
                col.red   = static_cast<RwUInt8>(static_cast<float>(col.red)   * 0.35f);
                col.green = static_cast<RwUInt8>(static_cast<float>(col.green) * 0.35f);
                col.blue  = static_cast<RwUInt8>(static_cast<float>(col.blue)  * 0.35f);
                rDummy.Compositor().GetModel()->SetColor(col);
            };

            CEnemyUtils::SetAmbientLightEnable(&rDummy.Compositor(), false);
            rDummy.Compositor().SetDirection(fDir);
            rDummy.Compositor().SetPosition(&vWorld);
            rDummy.Compositor().ChangeMotion("Idle", true);
            rDummy.SetFriendlyAlly(12.0f);

            CEffectManager::Play(EFFECTID::ID_WARP_START, &vWorld);
        };

        BOSSLOG("EliteGuard summoned %d shadow clone(s)", nCount);
    };


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  m_nClones = 1; break;
        case PLAYERTYPES::CHARGEPHASE_2ND:  m_nClones = 2; break;
        case PLAYERTYPES::CHARGEPHASE_3RD:  m_nClones = 3; break;
        default:                            m_nClones = 0; break; // Quick-tap spinning weapon strike
        };

        m_fTimer = 0.0f;
        m_bSummoned = false;

        if (m_nClones == 0)
        {
            // Quick-tap D: signature spinning weapon strike ("AAA", 6 hit spheres, REPEAT) — no clones
            Character().ChangeMotion("AAA", true);
            Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
            Character().SetMotionSpeed(1.10f);
            BOSSLOG("EliteGuard D quick-tap spin motion=AAA chargePhase=%d",
                    static_cast<int>(Character().GetChargePhase()));
        }
        else
        {
            // Charged D: original CBunshinStatusObserver — stays in Idle while clones appear
            Character().ChangeMotion("Idle", true);
            Character().ResetVelocity();
            BOSSLOG("EliteGuard D (bunshin) clones=%d chargePhase=%d",
                    m_nClones, static_cast<int>(Character().GetChargePhase()));
        };

        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);
    };


    void CAttackB::OnDetach(void)
    {
        LogMotion("D end", *m_pPlayerChr);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().ResetVelocity();
        PlayerStatus::CAttackB::OnDetach();
    };


    void CAttackB::OnRun(void)
    {
        HideChargeAura(Character());
        m_fTimer += CGameProperty::GetElapsedTime();

        if (m_nClones == 0)
        {
            RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 0.9f };
            Character().RotateVectorByDirection(&vVel, &vVel);
            Character().SetVelocity(&vVel);

            if (m_fTimer >= 0.65f)
                StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
            return;
        };

        if (!m_bSummoned && (m_fTimer >= 0.25f))
        {
            m_bSummoned = true;
            SummonShadowClones(m_pPlayerChr, m_nClones);      // ONE summon event for the whole attack
        };

        if (m_fTimer >= 0.60f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Intentionally empty: the summon is performed once from OnRun().
    };


    //
    //  R : shadow warp. Original CEliteWarpStatusObserver plays EFFECT warp_start at the start and the end
    //      of the warp. Here the warp ends right behind the nearest enemy, then the original "A" strike plays.
    //
    class CAttackWarp : public CBossChainAttack
    {
    public:
        CAttackWarp(const BOSSCHAINSTEP* pSteps, int32 nSteps)
        : CBossChainAttack(pSteps, nSteps, "EliteGuard-R", 1.10f)
        {
            ;
        };

        virtual void OnAttach(void) override
        {
            RwV3d vMe = Math::VECTOR3_ZERO;
            Character().GetPosition(&vMe);

            CEffectManager::Play(EFFECTID::ID_WARP_START, &vMe);

            RwV3d vEnemy = Math::VECTOR3_ZERO;
            if (FindNearestEnemy(&vMe, &vEnemy, 12.0f))
            {
                const float dx = vEnemy.x - vMe.x;
                const float dz = vEnemy.z - vMe.z;
                const float fDir = Math::ATan2(dx, dz);

                RwV3d vBehind = vEnemy;
                vBehind.x += Math::Sin(fDir) * 1.5f;
                vBehind.z += Math::Cos(fDir) * 1.5f;
                vBehind.y = vMe.y;

                Character().SetPosition(&vBehind);
                Character().SetDirection(fDir + MATH_PI);

                CEffectManager::Play(EFFECTID::ID_WARP_START, &vBehind);
                BOSSLOG("EliteGuard warp (%.1f,%.1f) -> (%.1f,%.1f)", vMe.x, vMe.z, vBehind.x, vBehind.z);
            }
            else
            {
                BOSSLOG("EliteGuard warp: no enemy in range, strike in place");
            };

            CBossChainAttack::OnAttach();
        };
    };
}; /* namespace EliteGuard */


CEliteGuard::CEliteGuard(GAMETYPES::COSTUME costume)
: CPlayerCharacter("eliteguard", PLAYERID::ID_ELITE_GUARD, costume)
{
    // Original Foot Elite A ("enemy076") from Common/Stage/ST52FB.lpac
    // Boss speeds: walk 2.16, run 5.7, dash 10.4 -> moderate improvement only.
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

    static const BOSSCHAINSTEP s_aWarpChain[] =
    {
        { "A", 0.0f, 0.0f, -1.0f },
    };

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new EliteGuard::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new EliteGuard::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new EliteGuard::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE,
                                            new EliteGuard::CAttackWarp(s_aWarpChain, COUNT_OF(s_aWarpChain)));

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 2.0f, 2.0f, false));
};


CEliteGuard::~CEliteGuard(void)
{
    ;
};
