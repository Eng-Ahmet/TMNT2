#include "Shredder.hpp"
#include "BossAbilityUtil.hpp"

#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Gimmick/GimmickManager.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/System/Sound/GameSound.hpp"

using namespace BossAbilityUtil;


namespace Shredder
{
    DEFINE_ENABLED_STATUS_FOR(CAttackJump, { PLAYERTYPES::STATUS_JUMP,
                                             PLAYERTYPES::STATUS_JUMP_2ND,
                                             PLAYERTYPES::STATUS_JUMP_WALL,
                                             PLAYERTYPES::STATUS_AERIAL,
                                             PLAYERTYPES::STATUS_AERIAL_MOVE });


    void CAttackJump::OnAttach(void)
    {
        Character().ChangeMotion("F2");

        RwV3d vVelocity = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vVelocity, &Shredder::JUMPATTACK_VELOCITY);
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


    void CTouchdown::OnAttach(void)
    {
        PlayerStatus::CTouchdown::OnAttach();

        if (Character().GetStatusPrev() == PLAYERTYPES::STATUS_ATTACK_JUMP)
        {
            // original C090UltimateShredder::CAttackJumpTouchdownObserver -> "F3" slam + ONE Wind Press
            Character().ChangeMotion("F3", true);

            RwV3d vPos = Math::VECTOR3_ZERO;
            Character().GetFootPosition(&vPos);
            FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, 2.0f, 0);
            BOSSLOG("Shredder JumpAttack touchdown F3 WindPress");
        };
    };


    //
    // *********************************************************************************
    //


    void CAttackAABBC::OnAttach(void)
    {
        PlayerStatus::CAttackAABBC::OnAttach();

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);

        // original CAttackJumpTouchdownObserver::OnStart -> exactly ONE Wind Press (scale 3.0) at ground level
        OnDischargeWave();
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
        RwV3d vPos = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vPos);

        FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, 3.0f, 0);
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        m_nTimingCount = 0;
        m_bFired = false;

        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  m_level = 1; break; // Thunder ("E")
        case PLAYERTYPES::CHARGEPHASE_2ND:  m_level = 2; break; // Elec Balls ("C")
        case PLAYERTYPES::CHARGEPHASE_3RD:  m_level = 3; break; // Tengu Sword Barrage ("AA")
        default:                            m_level = 0; break; // Quick-tap melee ("AA", no magic)
        };

        static const char* s_apszMotion[4] = { "AA", "E", "C", "AA" };
        Character().ChangeMotion(s_apszMotion[m_level], true);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        BOSSLOG("Shredder D level=%d motion=%s len=%.2f chargePhase=%d",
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
        const bool bTiming = Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        switch (m_level)
        {
        case 0:
            // Quick-tap D: heavy Tengu Sword melee cleave only (no charged magic)
            break;

        case 2:
            if (bTiming)
            {
                ++m_nTimingCount;
                BOSSLOG("Shredder D2 elec timing #%d at t=%.2f/%.2f",
                        m_nTimingCount, Character().GetMotionTime(), Character().GetMotionEndTime());

                // original CElecAttackObserver: timings 0 and 1 charge, timing 2 shoots the balls
                if ((m_nTimingCount == 3) && !m_bFired)
                {
                    m_bFired = true;
                    ShotElball();
                };
            };
            break;

        case 3:
            if (bTiming && !m_bFired)
            {
                m_bFired = true;
                BOSSLOG("Shredder D3 ShotTenguSword at t=%.2f/%.2f",
                        Character().GetMotionTime(), Character().GetMotionEndTime());
                ShotTenguSword();
            };
            break;

        default:
            break;
        };

        if (Character().IsMotionEnd())
        {
            if ((m_level == 1) && !m_bFired)
            {
                m_bFired = true;
                BOSSLOG("Shredder D1 ShotThunder at motion end t=%.2f/%.2f",
                        Character().GetMotionTime(), Character().GetMotionEndTime());
                ShotThunder();      // original: thunder strikes when the E motion ends
            };

            if ((m_level >= 2) && !m_bFired)
                BOSSLOG("Shredder D level=%d finished without reaching its timing marker (timings seen: %d)",
                        m_level, m_nTimingCount);

            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
        };
    };


    void CAttackB::OnDischargeWave(MAGIC_GENERIC::STEP step)
    {
        // Intentionally empty: effects are spawned from OnRun() at the ORIGINAL motion timing markers.
    };


    void CAttackB::ShotTenguSword(void)
    {
        RwV3d vSword = Math::VECTOR3_ZERO;
        GetBoneWorldPos(Character(), 7, &vSword);

        RwV3d vFront = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vFront, &Math::VECTOR3_AXIS_Z);
        vFront.y = 0.0f;
        Math::Vec3_Normalize(&vFront, &vFront);

        RwV3d vLeft = Math::VECTOR3_ZERO;
        Math::Vec3_Cross(&vLeft, &Math::VECTOR3_AXIS_Y, &vFront);

        RwV3d vOffset = Math::VECTOR3_ZERO;
        Math::Vec3_Scale(&vOffset, &vLeft, 0.25f);

        // vertical component aims at the nearest enemy (same as the original aiming at the player)
        RwV3d vDir = Math::VECTOR3_ZERO;
        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        RwV3d vEnemy = Math::VECTOR3_ZERO;
        if (FindNearestEnemy(&vFoot, &vEnemy, 12.0f))
        {
            vEnemy.y += 0.3f;
            Math::Vec3_Sub(&vDir, &vEnemy, &vSword);
            Math::Vec3_Normalize(&vDir, &vDir);
        };
        vDir.x = vFront.x;
        vDir.z = vFront.z;

        RwV3d vDirLeft = Math::VECTOR3_ZERO;
        Math::Vec3_Add(&vDirLeft, &vDir, &vOffset);

        RwV3d vDirRight = Math::VECTOR3_ZERO;
        Math::Vec3_Sub(&vDirRight, &vDir, &vOffset);

        // 1 timing event -> 3 independent swords (centre / left / right), each can hit a target ONCE
        FireMagic(MAGICID::ID_TENGSWORD, &vSword, &vDir,      m_pPlayerChr, 25.0f, 0.0f, 0);
        FireMagic(MAGICID::ID_TENGSWORD, &vSword, &vDirLeft,  m_pPlayerChr, 25.0f, 0.0f, 0);
        FireMagic(MAGICID::ID_TENGSWORD, &vSword, &vDirRight, m_pPlayerChr, 25.0f, 0.0f, 0);
    };


    void CAttackB::ShotElball(void)
    {
        RwV3d vDir = Math::VECTOR3_ZERO;
        Character().RotateVectorByDirection(&vDir, &Math::VECTOR3_AXIS_Z);
        vDir.y = 0.0f;

        RwV3d vHandL = Math::VECTOR3_ZERO;
        GetBoneWorldPos(Character(), 4, &vHandL);

        RwV3d vHandR = Math::VECTOR3_ZERO;
        GetBoneWorldPos(Character(), 3, &vHandR);

        // original ShotElballMagic: scale 4.0, speed 23.0, damage 12 -- one ball per hand (2 events)
        FireMagic(MAGICID::ID_SHRD_ELBALL, &vHandL, &vDir, m_pPlayerChr, 23.0f, 4.0f, 12);
        FireMagic(MAGICID::ID_SHRD_ELBALL, &vHandR, &vDir, m_pPlayerChr, 23.0f, 4.0f, 12);
    };


    void CAttackB::ShotThunder(void)
    {
        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        RwV3d avTarget[3];
        int32 nTarget = FindNearestEnemies(&vFoot, avTarget, 3, 14.0f);

        if (nTarget == 0)
        {
            RwV3d vAhead = { 0.0f, 0.0f, 3.5f };
            RwV3d vPos = Math::VECTOR3_ZERO;
            Character().RotateVectorByDirection(&vPos, &vAhead);
            Math::Vec3_Add(&avTarget[0], &vPos, &vFoot);
            nTarget = 1;
        };

        // original: ONE thunder per target foot position (never more than one strike per target)
        for (int32 i = 0; i < nTarget; ++i)
            FireMagic(MAGICID::ID_THUNDER, &avTarget[i], nullptr, m_pPlayerChr, 0.0f, 0.0f, 0);
    };


    //
    // *********************************************************************************
    //


    DEFINE_ENABLED_STATUS_FOR(CConsole, { PLAYERTYPES::STATUS_IDLE,
                                          PLAYERTYPES::STATUS_WALK,
                                          PLAYERTYPES::STATUS_RUN,
                                          PLAYERTYPES::STATUS_ATTACK_A,
                                          PLAYERTYPES::STATUS_ATTACK_B });


    void CConsole::OnAttach(void)
    {
        Character().ChangeMotion("C", true);
        Character().ResetVelocity();
        Character().ResetAcceleration();
        Character().SetEnableBodyHitSelfToOther(false);

        const CPlayerCharacter::COLLISIONWALLINFO* pWallInfo = Character().GetCollisionWall();
        if (pWallInfo && (pWallInfo->m_gimmickinfo.m_szGimmickObjName[0] != '\0'))
        {
            CGimmickManager::PostEvent(pWallInfo->m_gimmickinfo.m_szGimmickObjName,
                                       Character().GetName(),
                                       GIMMICKTYPES::EVENTTYPE_ACTIVATE);
        };

        m_fStartTimer = CGameProperty::GetTotalElapsedTime();
        BOSSLOG("Shredder CConsole activated");
    };


    void CConsole::OnDetach(void)
    {
        Character().SetEnableBodyHitSelfToOther(true);

        const CPlayerCharacter::COLLISIONWALLINFO* pWallInfo = Character().GetCollisionWall();
        if (pWallInfo && (pWallInfo->m_gimmickinfo.m_szGimmickObjName[0] != '\0'))
        {
            CGimmickManager::PostEvent(pWallInfo->m_gimmickinfo.m_szGimmickObjName,
                                       Character().GetName(),
                                       GIMMICKTYPES::EVENTTYPE_ACTIVATE);
        };
    };


    void CConsole::OnRun(void)
    {
        if ((CGameProperty::GetTotalElapsedTime() - m_fStartTimer) >= 1.2f)
            StateMachine().ChangeStatus(PLAYERTYPES::STATUS_IDLE);
    };
}; /* namespace Shredder */


CShredder::CShredder(GAMETYPES::COSTUME costume)
: CPlayerCharacter("shredder", PLAYERID::ID_HOMELANDER, costume)
{
    // Original Ultimate Shredder ("enemy090") from Common/Stage/ST58OB1.lpac
    // Boss speeds: walk 2.16, run 5.7, dash 14.0 -> moderate improvement only.
    CPlayerCharacter::PARAMETER parameter = {};
    parameter.m_chrparameter.m_bToon            = true;
    parameter.m_chrparameter.m_pszModelName     = "enemy090";
    parameter.m_chrparameter.m_pszMotionSetName = "enemy090";
    parameter.m_feature.m_fWalkMoveSpeed        = 2.6f;
    parameter.m_feature.m_fLiftWalkMoveSpeed    = 4.0f;
    parameter.m_feature.m_fRunMoveSpeed         = 6.6f;
    parameter.m_feature.m_fDashMoveSpeed        = 17.5f;
    parameter.m_feature.m_fDashTime             = 0.22f;
    parameter.m_feature.m_fJumpInitializeSpeed  = 7.5f;
    parameter.m_feature.m_fAerialMoveSpeed      = 5.6f;
    parameter.m_feature.m_fAerialAcceleration   = 12.0f;
    parameter.m_feature.m_nKnifeAttachBoneID    = 3;

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    // R: original CChargeAttackObserver chain (B1 wind-up, B2 dash 15 after 0.08s, B3 dash 20, B4 finish)
    static const BOSSCHAINSTEP s_aChargeChain[] =
    {
        { "B1",  0.0f, 0.00f, -1.0f },
        { "B2", 15.0f, 0.08f, -1.0f },
        { "B3", 20.0f, 0.00f, -1.0f },
        { "B4",  0.0f, 0.00f, -1.0f },
    };

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_TOUCHDOWN,    new Shredder::CTouchdown);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,  new Shredder::CAttackJump);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABBC, new Shredder::CAttackAABBC);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_B,     new Shredder::CAttackB);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_CONSOLE,      new Shredder::CConsole);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE,
                                            new CBossChainAttack(s_aChargeChain, COUNT_OF(s_aChargeChain), "Shredder-R", 1.05f));

    Initialize(&parameter);

    m_pModuleMan->Include(CCircleShadowModule::New(this, 2.0f, 2.0f, false));
};


CShredder::~CShredder(void)
{
    ;
};
