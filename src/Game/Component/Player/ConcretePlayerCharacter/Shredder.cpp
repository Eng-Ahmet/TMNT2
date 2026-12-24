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
    void CElectricHands::Begin(CPlayerCharacter& player)
    {
        End();
        m_markers=0;
        m_refresh=.39f;
        m_lastMarker=-1.f;
        player.ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);
    }

    void CElectricHands::End()
    {
        for (auto& h:m_glow)
        {
            if (h) CEffectManager::End(h);
            h=0;
        }
    }

    void CElectricHands::Step(CPlayerCharacter& player,bool charged)
    {
        if (m_markers>=3 || std::strcmp(player.GetMotionName(),"C")!=0) return;
        const float t=player.GetMotionTime();
        const bool marker=player.TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) &&
                          t>m_lastMarker;
        if (marker)
        {
            ++m_markers;
            m_lastMarker=t;
        }
        if (t<.39f && !marker) return;
        // Use the enemy090 hand bones and release timing. Position is always
        // sampled in world space, even with no target or when facing away.
        RwV3d hand[2]={};
        GetBoneWorldPos(player,4,&hand[0]);
        GetBoneWorldPos(player,3,&hand[1]);
        if (m_markers==3)
        {
            End();
            RwV3d forward=Math::VECTOR3_ZERO;
            player.RotateVectorByDirection(&forward,&Math::VECTOR3_AXIS_Z);
            forward.y=0.f;
            Math::Vec3_Normalize(&forward,&forward);
            for (int i=0;i<2;++i)
            {
                // Preserve the stronger level-two charged shot and its energy
                // cost. The uncharged chain only applies light knockback.
                const uint32 h=FireMagic(MAGICID::ID_SHRD_ELBALL,&hand[i],&forward,&player,
                                          23.f,charged ? 4.f : 3.f,charged ? 12 : 6);
                if (h && !charged) CMagicManager::SetChangeStatus(h,CHitAttackData::STATUS_KNOCK);
                BOSSLOG("Shredder C release hand=%d t=%.3f charged=%d magic=%u pos=%.2f,%.2f,%.2f dir=%.2f,%.2f",
                        4-i,t,int(charged),h,hand[i].x,hand[i].y,hand[i].z,forward.x,forward.z);
            }
            return;
        }
        // The native sparks expire quickly. Re-seed them in motion time
        // and move both emitters every tick, including between markers.
        const bool refresh=t>=m_refresh || marker;
        if (refresh) { End(); m_refresh=t+.10f; }
        for (int i=0;i<2;++i)
        {
            if (refresh)
            {
                m_glow[i]=CEffectManager::Play(EFFECTID::ID_SHRD_ELEND,&hand[i],false);
                if (m_glow[i]) CEffectManager::SetScale(m_glow[i],t<.8f ? .8f : 1.2f+.25f*m_markers);
            }
            if (m_glow[i]) CEffectManager::SetPosition(m_glow[i],&hand[i]);
        }
        if (marker) BOSSLOG("Shredder C charge marker=%d t=%.3f left=%u right=%u",m_markers,t,m_glow[0],m_glow[1]);
    }

    template<class Base> class CElectricCombo final : public Base
    {
        CElectricHands hands;
    public:
        void OnAttach() override
        {
            Base::OnAttach();
            hands.Begin(this->Character());
        }
        void OnRun() override
        {
            hands.Step(this->Character(),false);
            Base::OnRun();
        }
        void OnDetach() override
        {
            hands.End();
            Base::OnDetach();
        }
    };

    // The enemy Tengu observer fires from bone 7 on the AA marker.
    // The playable light chain uses only the centre sword. The fan stays on charged D.
    class CTenguFollowUp final : public PlayerStatus::CAttackAA
    {
        bool fired=false;
    public:
        void OnAttach() override
        {
            PlayerStatus::CAttackAA::OnAttach();
            fired=false;
            Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);
        }
        void OnRun() override
        {
            if (!fired && Character().TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING))
            {
                fired=true;
                RwV3d sword=Math::VECTOR3_ZERO,front=Math::VECTOR3_ZERO;
                GetBoneWorldPos(Character(),7,&sword);
                Character().RotateVectorByDirection(&front,&Math::VECTOR3_AXIS_Z);
                const uint32 handle=FireMagic(MAGICID::ID_TENGSWORD,&sword,&front,m_pPlayerChr,25.f,0.f,6);
                if (handle) CMagicManager::SetChangeStatus(handle,CHitAttackData::STATUS_KNOCK);
            }
            PlayerStatus::CAttackAA::OnRun();
        }
    };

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

        m_bEmpowered = (ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), 1) >= 1);

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);

        // original CAttackJumpTouchdownObserver::OnStart -> Wind Press (empowered scale 3.0 if energy consumed, else 1.6)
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

        const float fScale = m_bEmpowered ? 3.0f : 1.6f;
        uint32 hMagic = FireMagic(MAGICID::ID_WINDPRESS, &vPos, nullptr, m_pPlayerChr, 0.0f, fScale, 0);
        if (m_bEmpowered)
        {
            if (hMagic)
                CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);
            CGameProperty::SetCameraVibration(0.6f, 0.8f, 6);
        };
    };


    //
    // *********************************************************************************
    //


    void CAttackB::OnAttach(void)
    {
        PlayerStatus::CAttackB::OnAttach();
        HideChargeAura(Character());

        m_bFired = false;

        int32 nRequestedLevel = 0;
        switch (Character().GetChargePhase())
        {
        case PLAYERTYPES::CHARGEPHASE_1ST:  nRequestedLevel = 1; break; // Thunder ("E")
        case PLAYERTYPES::CHARGEPHASE_2ND:  nRequestedLevel = 2; break; // Elec Balls ("C")
        case PLAYERTYPES::CHARGEPHASE_3RD:  nRequestedLevel = 3; break; // Tengu Sword Barrage ("AA")
        default:                            nRequestedLevel = 0; break; // Quick-tap melee ("AA", no magic)
        };

        m_level = ExpansionCombat::ConsumeEnergyForLevel(Character().GetPlayerNo(), nRequestedLevel);

        static const char* s_apszMotion[4] = { "AA", "E", "C", "AA" };
        Character().ChangeMotion(s_apszMotion[m_level], true);
        if (m_level==2) m_hands.Begin(Character());

        Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL);
        Character().SetMotionSpeed(1.10f);
        Character().ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);

        BOSSLOG("Shredder D req=%d level=%d motion=%s len=%.2f energyRem=%.0f",
                nRequestedLevel, m_level, s_apszMotion[m_level], Character().GetMotionEndTime(),
                ExpansionCombat::GetEnergy(Character().GetPlayerNo()));
    };


    void CAttackB::OnDetach(void)
    {
        m_hands.End();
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
            // Quick-tap D: heavy Tengu Sword melee cleave; supports D -> F -> F mixup
            if (TryChainTapDToAttackA(Character(), StateMachine(),
                                      Character().GetMotionTime() >= (Character().GetMotionEndTime() * 0.45f)))
                return;
            break;

        case 2:
            m_hands.Step(Character(),true);
            m_bFired=m_hands.Markers()==3;
            break;

        case 3:
            if (bTiming && !m_bFired)
            {
                m_bFired = true;
                BOSSLOG("Shredder D3 ShotTenguSword at t=%.2f/%.2f",
                        Character().GetMotionTime(), Character().GetMotionEndTime());
                ShotTenguSword();
                CGameProperty::SetCameraVibration(0.45f, 0.7f, 5);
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
                        m_level, m_level==2 ? m_hands.Markers() : 0);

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
        if (FindNearestEnemy(&vFoot, &vEnemy, 12.0f, Character().GetPlayerNo()))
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


    void CAttackB::ShotThunder(void)
    {
        RwV3d vFoot = Math::VECTOR3_ZERO;
        Character().GetFootPosition(&vFoot);

        RwV3d avTarget[3];
        int32 nTarget = FindNearestEnemies(&vFoot, avTarget, 3, 14.0f, Character().GetPlayerNo());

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
    ApplyEliteGuardMovementStandard(parameter.m_feature);
    parameter.m_feature.m_nKnifeAttachBoneID    = 3;

    parameter.m_pStateMachine = new CPlayerStateMachine(this, PLAYERTYPES::STATUS::NORMALMAX);

    CStatus::RegistDefaultForStateMachine(*parameter.m_pStateMachine);

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AA, new Shredder::CTenguFollowUp);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AAB,
                                           new Shredder::CElectricCombo<PlayerStatus::CAttackAAB>);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_AABB,
                                           new Shredder::CElectricCombo<PlayerStatus::CAttackAABB>);

    // R: original CChargeAttackObserver chain (B1 wind-up, B2 dash 15 after 0.08s, B3 dash 20, B4 finish)
    static const BOSSCHAINSTEP s_aChargeChain[] =
    {
        { "B1",  0.0f, 0.00f, -1.0f },
        { "B2", 15.0f, 0.08f, -1.0f },
        { "B3", 20.0f, 0.00f, -1.0f },
        { "B4",  0.0f, 0.00f, -1.0f },
    };

    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_TOUCHDOWN,    new Shredder::CTouchdown);
    parameter.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS_ATTACK_JUMP,
                                            new CExpansionAttackJump("F2", 7.0f, 2.5f, 20, 1.15f));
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
