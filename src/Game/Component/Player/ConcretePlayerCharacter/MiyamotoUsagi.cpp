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
        m_bEmpowered = (ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), 1) >= 1);
        m_bWaveFired = false;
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
        if (m_bEmpowered && !m_bWaveFired && (Character().GetMotionTime() >= 0.20f))
        {
            m_bWaveFired = true;

            RwV3d vBody = Math::VECTOR3_ZERO;
            Character().GetBodyPosition(&vBody);
            CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);

            RwV3d vOffset = { 0.0f, 0.0f, 1.5f };
            Character().RotateVectorByDirection(&vOffset, &vOffset);
            RwV3d vFoot = Math::VECTOR3_ZERO;
            Character().GetFootPosition(&vFoot);
            Math::Vec3_Add(&vFoot, &vFoot, &vOffset);

            FireMagic(MAGICID::ID_WINDPRESS, &vFoot, nullptr, m_pPlayerChr, 0.0f, 1.4f, 0);
            BOSSLOG("Usagi AABBC empowered Iaijutsu wave (scale=1.4)");
        };

        if (Character().IsMotionEnd())
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };


    void CAttackAABBC::OnDischargeWave(void)
    {
        // Empowered wave is triggered in OnRun() when energy was consumed.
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

        int32 nRequestedLevel = 0;
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  nRequestedLevel = 1; break; // Lv1: Blade Flash + Wind Press ("BB")
        case PLAYERTYPES::CHARGEPHASE_2ND:  nRequestedLevel = 2; break; // Lv2: Advancing 5-hit flurry ("AAAAA")
        case PLAYERTYPES::CHARGEPHASE_3RD:  nRequestedLevel = 3; break; // Lv3: Grand Advancing Iaijutsu Gale ("DAttack3")
        default:                            nRequestedLevel = 0; break; // Quick-tap fast slash ("Counter", no magic)
        };

        m_level = ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), nRequestedLevel);

        static const char* s_apszMotion[4] = { "Counter", "BB", "AAAAA", "DAttack3" };
        Character().ChangeMotion(s_apszMotion[m_level], true);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.15f);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        BOSSLOG("Usagi D req=%d level=%d motion=%s len=%.2f energyRem=%.0f",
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
        const float fMotionNowT = Character().GetMotionTime();
        const float fMotionEndT = Character().GetMotionEndTime();

        if (m_level == 0)
        {
            // Quick-tap D: fast samurai slash; supports D -> F -> F mixup
            if (TryChainTapDToAttackA(Character(), StateMachine(),
                                      fMotionNowT >= (fMotionEndT * 0.45f)))
                return;
        }
        else if (m_level == 1)
        {
            // Level 1 (30 energy): original C085MiyamotoUsagi::CAttackBStatusObserver ("BB")
            if (!m_bFlash && (fMotionNowT >= 0.6f))
            {
                m_bFlash = true;

                RwV3d vOffset = { 0.0f, 0.7f, 0.0f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vBody = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vBody);
                Math::Vec3_Add(&vBody, &vBody, &vOffset);

                CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);
                BOSSLOG("Usagi D1 blade flash t=%.2f/%.2f", fMotionNowT, fMotionEndT);
            };

            if (!m_bWindPress && (fMotionNowT >= 1.0f))
            {
                m_bWindPress = true;

                RwV3d vOffset = { 0.0f, 0.0f, 1.5f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vFoot = Math::VECTOR3_ZERO;
                Character().GetFootPosition(&vFoot);
                Math::Vec3_Add(&vFoot, &vFoot, &vOffset);

                BOSSLOG("Usagi D1 WindPress (scale=1.0) at t=%.2f/%.2f", fMotionNowT, fMotionEndT);
                FireMagic(MAGICID::ID_WINDPRESS, &vFoot, nullptr, m_pPlayerChr, 0.0f, 1.0f, 0);
            };
        }
        else if (m_level == 2)
        {
            // Level 2 (65 energy): Advancing 5-hit Samurai Flurry ("AAAAA") with forward pressure
            const CCharacter::COLLISIONWALLINFO* pWall = Character().GetCollisionWall();
            if ((fMotionNowT < (fMotionEndT * 0.80f)) && !(pWall && pWall->m_bHit))
            {
                RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 0.65f };
                Character().RotateVectorByDirection(&vVel, &vVel);
                Character().SetVelocity(&vVel);
            }
            else
            {
                Character().ResetVelocity();
            };
        }
        else if (m_level == 3)
        {
            // Level 3 (100 energy): Grand Advancing Iaijutsu Gale ("DAttack3")
            const CCharacter::COLLISIONWALLINFO* pWall = Character().GetCollisionWall();
            if ((fMotionNowT < 0.28f) && !(pWall && pWall->m_bHit))
            {
                RwV3d vVel = { 0.0f, 0.0f, Character().Feature().m_fRunMoveSpeed * 1.15f };
                Character().RotateVectorByDirection(&vVel, &vVel);
                Character().SetVelocity(&vVel);
            }
            else
            {
                Character().ResetVelocity();
            };

            if (!m_bFlash && (fMotionNowT >= 0.15f))
            {
                m_bFlash = true;
                RwV3d vBody = Math::VECTOR3_ZERO;
                Character().GetBodyPosition(&vBody);
                CEffectManager::Play(EFFECTID::ID_BLADE_FLASh, &vBody);
            };

            if (!m_bWindPress && (fMotionNowT >= 0.25f))
            {
                m_bWindPress = true;

                RwV3d vOffset = { 0.0f, 0.0f, 1.6f };
                Character().RotateVectorByDirection(&vOffset, &vOffset);

                RwV3d vFoot = Math::VECTOR3_ZERO;
                Character().GetFootPosition(&vFoot);
                Math::Vec3_Add(&vFoot, &vFoot, &vOffset);

                BOSSLOG("Usagi D3 Grand Iaijutsu Gale (scale=1.7) at t=%.2f/%.2f", fMotionNowT, fMotionEndT);
                uint32 hMagic = FireMagic(MAGICID::ID_WINDPRESS, &vFoot, nullptr, m_pPlayerChr, 0.0f, 1.7f, 0);
                if (hMagic)
                    CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);
                CGameProperty::SetCameraVibration(0.55f, 0.8f, 6);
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
    ApplyEliteGuardMovementStandard(parameter.m_feature);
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

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,
                                            new CExpansionAttackJump("JAttack", 9.0f, 1.8f, 18, 1.15f));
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
