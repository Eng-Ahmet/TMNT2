#include "MiyamotoUsagi.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Sound/GameSound.hpp"

using namespace BossAbilityUtil;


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
        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // The original finishing slash (DAttack3) has no magic: damage comes from the motion hit spheres.
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        m_bFlash = false;
        m_bWindPress = false;

        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  m_level = 1; break; // Blade Flash + Wind Press ("BB")
        case PLAYERTYPES::CHARGEPHASE_2ND:  m_level = 2; break; // 5-hit flurry ("AAAAA")
        case PLAYERTYPES::CHARGEPHASE_3RD:  m_level = 3; break; // Blade Flash + Wide Wind Press ("BB")
        default:                            m_level = 0; break; // Quick-tap fast slash ("Counter", no magic)
        };

        static const char* s_apszMotion[4] = { "Counter", "BB", "AAAAA", "BB" };
        Character().ChangeMotion(s_apszMotion[m_level], true);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.15f);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        BOSSLOG("Usagi D level=%d motion=%s len=%.2f chargePhase=%d",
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
        if ((m_level == 1) || (m_level == 3))
        {
            // original C085MiyamotoUsagi::CAttackBStatusObserver::Observing()
            const float fMotionNowT = Character().GetMotionTime();

            if (!m_bFlash && (fMotionNowT >= 0.6f))
            {
                m_bFlash = true;

                RwV3d vOffset = { 0.0f, 0.7f, 0.0f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vBody = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vBody);
                Math::Vec3_Add(&vBody, &vBody, &vOffset);

                CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);
                BOSSLOG("Usagi D%d blade flash (visual only) t=%.2f/%.2f",
                        m_level, fMotionNowT, Character().GetMotionEndTime());
            };

            if (!m_bWindPress && (fMotionNowT >= 1.0f))
            {
                m_bWindPress = true;

                RwV3d vOffset = { 0.0f, 0.0f, 1.5f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vFoot = Math::VECTOR3_ZERO;
                Character().GetFootPosition(&vFoot);
                Math::Vec3_Add(&vFoot, &vFoot, &vOffset);

                const float fScale = (m_level == 3) ? 1.6f : 0.0f;
                // exactly ONE damage event
                BOSSLOG("Usagi D%d WindPress (scale=%.1f) at t=%.2f/%.2f",
                        m_level, fScale, fMotionNowT, Character().GetMotionEndTime());
                FireMagic(MAGICID::ID_WINDPRESS, &vFoot, nullptr, m_pPlayerChr, 0.0f, fScale, 0);
            };
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Intentionally empty: effects are spawned from OnRun() at the ORIGINAL motion times.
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

    // R: original CRunAttackStatusObserver: DAttack1 (ready), DAttack2 (dash = distance / speed), DAttack3 (slash)
    static const BOSSCHAINSTEP s_aRunChain[] =
    {
        { "DAttack1",  0.0f, 0.0f, -1.0f },
        { "DAttack2", 16.0f, 0.0f,  0.0f },     // m_fMoveTime == 0 : dash exactly to the nearest enemy
        { "DAttack3",  0.0f, 0.0f, -1.0f },
    };

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new MiyamotoUsagi::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new MiyamotoUsagi::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new MiyamotoUsagi::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE,
                                            new CBossChainAttack(s_aRunChain, COUNT_OF(s_aRunChain), "Usagi-R", 1.10f));

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 1.6f, 1.6f, false));
};


CMiyamotoUsagi::~CMiyamotoUsagi(void)
{
    ;
};
