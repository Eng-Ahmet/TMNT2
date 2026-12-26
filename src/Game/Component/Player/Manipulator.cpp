#include "Game/Component/GameMain/Training.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#ifdef TARGET_PC
#include "System/PC/PCPhysicalController.hpp"
#include "System/PC/PCPhysicalControllerKey.hpp"
#include "Game/System/Map/WorldMap.hpp"
#endif
#include "Manipulator.hpp"
#include "ConcretePlayerCharacter/TrainingEntity.hpp"
#include "CarryConfig.hpp"
#include "Game/System/GameObject/GameObjectManager.hpp"
#include "PlayerCharacter.hpp"

#include "ConcreteManipulator/ManipulatorLeonardo.hpp"
#include "ConcreteManipulator/ManipulatorRaphael.hpp"
#include "ConcreteManipulator/ManipulatorMichelangero.hpp"
#include "ConcreteManipulator/ManipulatorDonatello.hpp"
#include "ConcreteManipulator/ManipulatorSlashuur.hpp"
#include "ConcreteManipulator/ManipulatorCasey.hpp"
#include "ConcreteManipulator/ManipulatorKarai.hpp"
#include "ConcreteManipulator/ManipulatorSplinter.hpp"
#include "ConcreteManipulator/ManipulatorHomelander.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/System/Misc/Gamepad.hpp"


/*static*/ CManipulator* CManipulator::New(CPlayerCharacter* pPlayerChr, int32 nControllerNo)
{
    if (Training::Current().EntitySlot(int(pPlayerChr->GetID()))>=0)
        return CTrainingEntity::Controller(pPlayerChr,nControllerNo);
    switch (pPlayerChr->GetID())
    {
    case PLAYERID::ID_LEO:
        return new CLeonardoManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_RAP:
        return new CRaphaelManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_MIC:
        return new CMichelangeroManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_DON:
        return new CDonatelloManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_SLA:
        return new CSlashuurManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_CAS:
        return new CCaseyManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_KAR:
        return new CKaraiManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_SPL:
        return new CSplinterManipulator(pPlayerChr, nControllerNo);

    case PLAYERID::ID_HOMELANDER:
    case PLAYERID::ID_USAGI:
    case PLAYERID::ID_ELITE_GUARD:
    case PLAYERID::ID_HUN:
        return new CHomelanderManipulator(pPlayerChr, nControllerNo);

    default:
        ASSERT(false);
        return nullptr;
    };
};


/*static*/ void CManipulator::Delete(CManipulator* pManip)
{
    ASSERT(pManip);    
    delete pManip;
};


CManipulator::CManipulator(const char* pszName, CPlayerCharacter* pPlayerChr, int32 nControllerNo)
: CGameObject(pszName, GAMEOBJECTTYPE::MANIPULATOR)
, m_pPlayerChr(pPlayerChr)
, m_input()
, m_nControllerNo(nControllerNo)
{
	ClearInput();

    if (CPadStreamSwitch::m_mode)
    {
        STAGEID::VALUE stageId = CGameData::PlayParam().GetStage();

        bool bResult = m_padstream.Open(CPadStreamSwitch::m_mode, stageId, m_nControllerNo);
        ASSERT(bResult);
    };
};


CManipulator::~CManipulator(void)
{
    m_padstream.Close();
};


void CManipulator::Run(void)
{
    AnalyzeInputDevice();
    SetConfusionInput();
    SetSpecificAbilityFlag();
    BranchForStatus(m_pPlayerChr->GetStatus());
};


void CManipulator::BranchForStatus(PLAYERTYPES::STATUS status)
{
    switch (status)
    {
    case PLAYERTYPES::STATUS_IDLE:
        RunIdle();
        break;

    case PLAYERTYPES::STATUS_WALK:
        RunWalk();
        break;

    case PLAYERTYPES::STATUS_RUN:
        RunRun();
        break;

    case PLAYERTYPES::STATUS_JUMP_READY:
        if (m_pPlayerChr->GetID() >= PLAYERID::ID_HOMELANDER)
        {
            if (m_input.m_attack != ATTACK_OFF)
                m_pPlayerChr->SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A);
            if (m_input.m_move)
                m_pPlayerChr->SetDirection(m_input.m_fDirection);
        };
        break;

    case PLAYERTYPES::STATUS_JUMP:
        RunJump();
        break;

    case PLAYERTYPES::STATUS_JUMP_2ND:
        RunJump2nd();
        break;

    case PLAYERTYPES::STATUS_JUMP_WALL:
        RunJumpWall();
        break;

    case PLAYERTYPES::STATUS_AERIAL:
        RunAerial();
        break;

    case PLAYERTYPES::STATUS_AERIAL_MOVE:
        RunAerialMove();
        break;

    case PLAYERTYPES::STATUS_ATTACK_JUMP:
        if (m_pPlayerChr->GetID() >= PLAYERID::ID_HOMELANDER)
        {
            if (m_input.m_move)
                m_pPlayerChr->RotateDirection(m_input.m_fDirection);
        };
        break;

    case PLAYERTYPES::STATUS_GUARD_READY:
        RunGuardReady();
        break;

    case PLAYERTYPES::STATUS_GUARD:
        RunGuard();
        break;

    case PLAYERTYPES::STATUS_ATTACK_A:
        RunAttackA();
        break;

    case PLAYERTYPES::STATUS_ATTACK_AA:
        RunAttackAA();
        break;

    case PLAYERTYPES::STATUS_ATTACK_AAB:
        RunAttackAAB();
        break;

    case PLAYERTYPES::STATUS_ATTACK_AAC:
        RunAttackAAC();
        break;

    case PLAYERTYPES::STATUS_ATTACK_AABB:
        RunAttackAABB();
        break;
        
    case PLAYERTYPES::STATUS_ATTACK_AABC:
        RunAttackAABC();
        break;

    case PLAYERTYPES::STATUS_ATTACK_AABBB:
        RunAttackAABBB();
        break;

    case PLAYERTYPES::STATUS_ATTACK_AABBC:
        RunAttackAABBC();        
        break;

    case PLAYERTYPES::STATUS_ATTACK_RUN:
        if (m_pPlayerChr->GetID() >= PLAYERID::ID_HOMELANDER)
            RunAttackCommon();
        break;

    case PLAYERTYPES::STATUS_ATTACK_B:
        if (m_pPlayerChr->GetID() >= PLAYERID::ID_HOMELANDER)
        {
            if (m_input.m_attack == ATTACK_A)
                m_pPlayerChr->RequestAttackA();
            if (m_input.m_move)
                m_pPlayerChr->RotateDirection(m_input.m_fDirection);
        };
        break;

    case PLAYERTYPES::STATUS_ATTACK_B_CHARGE:
        RunAttackBCharge();
        break;

    case PLAYERTYPES::STATUS_ATTACK_KNIFE:
        RunAttackKnife();
        break;

    case PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP:
        RunAttackKnifeJump();
        break;

    case PLAYERTYPES::STATUS_LIFT:
        RunLift();
        break;

    case PLAYERTYPES::STATUS_LIFT_WALK:
        RunLiftWalk();
        break;

    case PLAYERTYPES::STATUS_THROWN_COMBINATION:
        RunThrownCombination();
        break;

    case PLAYERTYPES::STATUS_FLYAWAY_BOUND_FRONT:
    case PLAYERTYPES::STATUS_FLYAWAY_BOUND_BACK:
        RunFlyawayBound();
        break;
            
    case PLAYERTYPES::STATUS_DINDLE:
    case PLAYERTYPES::STATUS_STUN:
    case PLAYERTYPES::STATUS_BIND:
        RunStatusDamage();
        break;

    case PLAYERTYPES::STATUS_PUSH:
        RunPush();
        break;

    default:
        break;
    };
};


void CManipulator::RunIdle(void)
{
    RunGrounding();
};


void CManipulator::RunWalk(void)
{
    RunGrounding();
};


void CManipulator::RunRun(void)
{
    RunGrounding();
};


void CManipulator::RunGrounding(void)
{
    PLAYERTYPES::STATUS status = PLAYERTYPES::STATUS_IDLE;
	bool bChangeStatus = true;

    const bool bExpansion = (m_pPlayerChr->GetID() >= PLAYERID::ID_HOMELANDER);
    if (bExpansion && (m_input.m_jump == JUMP_ON) && (m_input.m_attack != ATTACK_OFF))
    {
        // Simultaneous Jump + Attack: launch the jump AND queue the aerial attack without blocking either
        status = PLAYERTYPES::STATUS_JUMP;
        m_pPlayerChr->SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_ATTACK_A);
    }
    else if (m_input.m_attack == ATTACK_A)
    {
        status = PLAYERTYPES::STATUS_ATTACK_A;
    }
    else if (m_input.m_attack == ATTACK_B)
    {
        status = PLAYERTYPES::STATUS_ATTACK_B;
    }
    else if ((m_input.m_knife == KNIFE_ON) &&
              m_pPlayerChr->IsEnableAttackKnife())
    {
        status = PLAYERTYPES::STATUS_ATTACK_KNIFE;
    }
    else if (m_input.m_guard == GUARD_ON)
    {
        status = PLAYERTYPES::STATUS_GUARD_READY;
    }
    else if (m_input.m_dash == DASH_ON)
    {
        status = PLAYERTYPES::STATUS_DASH;
    }
    else if (m_input.m_jump == JUMP_ON)
    {
        status = PLAYERTYPES::STATUS_JUMP;
    }
    else if (m_input.m_move == MOVE_WALK)
    {
		if (m_pPlayerChr->GetStatus() == PLAYERTYPES::STATUS_WALK)
			bChangeStatus = false;

		status = PLAYERTYPES::STATUS_WALK;
    }
    else if (m_input.m_move == MOVE_RUN)
    {
		if (m_pPlayerChr->GetStatus() == PLAYERTYPES::STATUS_RUN)
			bChangeStatus = false;

        status = PLAYERTYPES::STATUS_RUN;
    }
	else
	{
        if (m_pPlayerChr->GetStatus() == PLAYERTYPES::STATUS_IDLE)
            bChangeStatus = false;

        status = PLAYERTYPES::STATUS_IDLE;
    };

    // For expansion characters, apply directional input BEFORE changing status so attacks,
    // dashes, jumps, and R abilities always execute in the exact intended facing direction.
    if (bExpansion && m_input.m_move)
        m_pPlayerChr->SetDirection(m_input.m_fDirection);

    if (bChangeStatus)
		m_pPlayerChr->ChangeStatus(status);

    if (!bExpansion && m_input.m_move)
        m_pPlayerChr->SetDirection(m_input.m_fDirection);
};


void CManipulator::RunJump(void)
{
    if (!RunAerialCommon() && m_input.m_move)
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_AERIAL_MOVE);
};


void CManipulator::RunJump2nd(void)
{
    if (!RunAerialCommon() && m_input.m_move)
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_AERIAL_MOVE);
};


void CManipulator::RunJumpWall(void)
{
    RunAerialCommon();
};


void CManipulator::RunAerial(void)
{
    if (!RunAerialCommon() && m_input.m_move)
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_AERIAL_MOVE);
};


void CManipulator::RunAerialMove(void)
{
    if (!RunAerialCommon())
    {
        if (m_input.m_move)
            m_pPlayerChr->SetDirection(m_input.m_fDirection);
        else
            m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_AERIAL);
    };
};


bool CManipulator::RunAerialCommon(void)
{
    bool bResult = true;

    if (m_input.m_attack &&
        m_pPlayerChr->IsEnableAttackJump())
    {
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_ATTACK_JUMP);
    }
    else if ((m_input.m_knife == KNIFE_ON) &&
              m_pPlayerChr->IsEnableAttackKnifeJump())
    {
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP);
    }
    else if ((m_input.m_jump == JUMP_ON) &&
              m_pPlayerChr->IsEnableJumpWall())
    {
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_JUMP_WALL);
    }
    else if ((m_input.m_jump == JUMP_ON) &&
              m_pPlayerChr->IsEnableJump2nd())
    {
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_JUMP_2ND);
    }
    else
    {
        bResult = false;
    };
    
    return bResult;
};


void CManipulator::RunGuardReady(void)
{
    RunGuardCommon();
};


void CManipulator::RunGuard(void)
{
    if (m_input.m_guard)
        RunGuardCommon();
    else
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_IDLE);
};


void CManipulator::RunGuardCommon(void)
{
    if (m_input.m_lift == LIFT_ON)
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_LIFT);
};


void CManipulator::RunAttackA(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAA(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAAB(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAAC(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAABB(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAABC(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAABBB(void)
{
    RunAttackCommon();
};


void CManipulator::RunAttackAABBC(void)
{
    ;
};


void CManipulator::RunAttackCommon(void)
{
    if (m_input.m_dash == DASH_ON)
    {
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_DASH_CANCEL);        
    }
    else
    {
        switch (m_input.m_attack)
        {
        case ATTACK_A:
            m_pPlayerChr->RequestAttackA();
            break;

        case ATTACK_B:
            m_pPlayerChr->RequestAttackB();
            break;

        case ATTACK_C:
            m_pPlayerChr->RequestAttackC();
            break;

        default:
            break;
        };

        if (m_input.m_move)
            m_pPlayerChr->RotateDirection(m_input.m_fDirection);
    };
};


void CManipulator::RunAttackBCharge(void)
{
    if (m_input.m_attackCharge == ATTACK_CHARGE_OFF)
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_ATTACK_B);
};


void CManipulator::RunAttackKnife(void)
{
    if ((m_input.m_knife == KNIFE_ON) && m_pPlayerChr->IsEnableAttackKnife())
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE);
};


void CManipulator::RunAttackKnifeJump(void)
{
    if ((m_input.m_knife == KNIFE_ON) && m_pPlayerChr->IsEnableAttackKnifeJump())
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_ATTACK_KNIFE_JUMP);
    else
        m_pPlayerChr->SetDirection(m_input.m_fDirection);
};


void CManipulator::RunLift(void)
{
    RunLiftCommon();
};


void CManipulator::RunLiftWalk(void)
{
    RunLiftCommon();
};


void CManipulator::RunLiftCommon(void)
{
    m_pPlayerChr->LiftInfo().m_bMissThrow = true;
    
    if (m_input.m_attack == ATTACK_A && CarryConfig::Find(m_pPlayerChr->GetID()))
    {
        CGameObject* held = CGameObjectManager::GetObject(m_pPlayerChr->LiftInfo().m_szLiftObjectName);
        if (held && held->GetType() == GAMEOBJECTTYPE::CHARACTER &&
            static_cast<CCharacter*>(held)->GetCharacterType() == CCharacter::TYPE_ENEMY)
        {
            m_pPlayerChr->LiftInfo().m_bMissThrow = false;
            m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_THROW_BACK);
            return;
        }
    }

    if (m_input.m_attack == ATTACK_B)
    {
        m_pPlayerChr->LiftInfo().m_bMissThrow = false;
        m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_THROW);
    }
    else
    {
		if (m_input.m_move)
		{
            if (((m_input.m_move > MOVE_IDLE) && (m_input.m_move <= MOVE_RUN)) &&
                (m_pPlayerChr->GetStatus() != PLAYERTYPES::STATUS_LIFT_WALK))
            {
                m_pPlayerChr->LiftInfo().m_bMissThrow = false;
                m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_LIFT_WALK);
            };
		}
        else if (m_pPlayerChr->GetStatus() != PLAYERTYPES::STATUS_LIFT)
        {
            m_pPlayerChr->LiftInfo().m_bMissThrow = false;
            m_pPlayerChr->ChangeStatus(PLAYERTYPES::STATUS_LIFT);
        };
    };

    if (m_input.m_move)
        m_pPlayerChr->SetDirection(m_input.m_fDirection);
};


void CManipulator::RunThrownCombination(void)
{
    if (m_input.m_move)
        m_pPlayerChr->SetDirection(m_input.m_fDirection);
};


void CManipulator::RunFlyawayBound(void)
{
    if (m_input.m_passive == PASSIVE_ON)
        m_pPlayerChr->SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_PASSIVE);
};


void CManipulator::RunStatusDamage(void)
{
    if (m_input.m_recover == RECOVER_ON)
        m_pPlayerChr->SetPlayerFlag(PLAYERTYPES::FLAG_REQUEST_RECOVER);
};


void CManipulator::RunPush(void)
{
    if (m_input.m_move)
        m_pPlayerChr->SetDirection(m_input.m_fDirection);
};


#ifdef TARGET_PC
// Look far enough ahead to jump a crate before the collision sphere stops
// the run. A high wall blocks both rays. Do not repeatedly jump against it.
static bool LowBarrier(const RwV3d& me,float dx,float dz,float distance2)
{
    if (distance2<.25f) return false;
    const float fraction=Min(1.f,1.65f/Math::Sqrt(distance2));
    RwV3d start={me.x,me.y+.42f,me.z};
    RwV3d end={me.x+dx*fraction,start.y,me.z+dz*fraction};
    if (!CWorldMap::CheckCollisionLine(&start,&end)) return false;
    start.y=end.y=me.y+2.2f;
    return !CWorldMap::CheckCollisionLine(&start,&end);
}
#endif

void CManipulator::AnalyzeInputDevice(const CTrainingEntity* native)
{
    ClearInput();

#ifdef TARGET_PC
    auto& t = Training::Current();
    if (t.Active() && (t.preview || t.Finished())) return;
    const bool opponent = t.Active() && m_pPlayerChr->GetPlayerNo() == 1;
    if (opponent && t.cpu)
    {
        if (t.elapsed < 1.f || CGameProperty::GetPlayerNum() != 2) return;
        RwV3d me, target;
        // Compare both characters at their feet. CGamePlayer::GetPosition
        // returns a body center that varies with the rig and animation.
        auto* player=CGameProperty::Player(0)->GetCurrentCharacter();
        if (!player) return;
        m_pPlayerChr->GetPosition(&me);
        player->GetPosition(&target);
        const float dx = target.x-me.x, dz = target.z-me.z;
        const float dist2 = dx*dx + dz*dz;
        m_input.m_fDirection = Math::ATan2(dx,dz);
        t.attackDelay -= CGameProperty::GetElapsedTime();
        // The two body spheres can stop a walk at about 1.35 units.
        // Begin a real attack before collision pushes the opponent away.
        const int mode=t.gauntlet?(t.wave>5?5:0):t.behavior;
        if (mode==3)
        {
            m_pPlayerChr->SetDirection(m_input.m_fDirection);
            m_input.m_guard=GUARD_ON;
            return;
        }
        if (!Training::Pursuit::Mobile(mode)) return;
        const auto* enemy=Training::Entry(t.rival);
        const float reach=enemy && enemy->ranged?6.f:enemy && enemy->enemy==81?3.2f:1.55f;
        const auto status=m_pPlayerChr->GetStatus();
        const bool grounded=status==PLAYERTYPES::STATUS_IDLE || status==PLAYERTYPES::STATUS_WALK ||
                            status==PLAYERTYPES::STATUS_RUN;
        if (Training::Pursuit::CanJump(enemy))
        {
            const bool air=native ? native->Airborne() :
                status==PLAYERTYPES::STATUS_JUMP || status==PLAYERTYPES::STATUS_JUMP_2ND ||
                status==PLAYERTYPES::STATUS_AERIAL || status==PLAYERTYPES::STATUS_AERIAL_MOVE;
            const float rise=target.y-me.y;
            if (grounded && !air && (!native || native->ReadyForJump()))
            {
                t.pursuit.ascending=false;
                const bool obstacle=!t.gauntlet && t.elapsed>=t.pursuit.nextJump &&
                    (dist2>reach*reach || rise>=.62f) && LowBarrier(me,dx,dz,dist2);
                if (t.pursuit.TakeOff(t.elapsed,dist2,rise,obstacle))
                {
                    if (dist2>.04f) m_pPlayerChr->SetDirection(m_input.m_fDirection);
                    if (dist2>.81f) m_input.m_move=MOVE_RUN;
                    m_input.m_jump=JUMP_ON;
                    return;
                }
            }
            if (air && !native && t.pursuit.JumpAgain(rise,m_pPlayerChr->GetVelocity().y,
                                                       m_pPlayerChr->IsEnableJump2nd()))
            {
                if (dist2>.81f) m_input.m_move=MOVE_RUN;
                m_input.m_jump=JUMP_ON;
                return;
            }
            // Close on an elevated target even when already in weapon range.
            // Holding attack on takeoff can cancel the jump or halt steering.
            if (rise>=.62f || status==PLAYERTYPES::STATUS_JUMP_READY ||
                (air && dist2>1.45f*1.45f))
            {
                if (dist2>.81f) m_input.m_move=MOVE_RUN;
                return;
            }
        }
        if (dist2>reach*reach)
            m_input.m_move = dist2 > 5.f ? MOVE_RUN : MOVE_WALK;
        else
        {
            if (grounded)
                m_pPlayerChr->SetDirection(m_input.m_fDirection);
            if (mode==2) return;
            if (t.attackDelay <= 0.f)
            {
                m_input.m_attack = (int(t.elapsed*2)%5 == 0) ? ATTACK_B : ATTACK_A;
                if (mode==4 || (mode==5 && int(t.elapsed*3)%4==0))
                {
                    m_input.m_attack=ATTACK_OFF;
                    m_input.m_knife=KNIFE_ON;
                }
                else if (mode==5 && int(t.elapsed*3)%3==0)
                    m_input.m_attack=ATTACK_B;
                t.attackDelay = t.gauntlet?.58f-.03f*t.wave:.38f;
            }
            else if (int(t.elapsed) % 5 == 4)
                m_input.m_guard = GUARD_ON;
        }
        return;
    }
#endif
    // A keyboard-only session may have just one registered controller.
    const bool readPad = !Training::Active() ||
        (m_nControllerNo >= 0 && m_nControllerNo < CController::Max() &&
         CController::GetState(m_nControllerNo) == CController::STATE_CONNECT);
    if (readPad) m_padstream.GetPadData(m_nControllerNo);

    RwV3d vInputVector = Math::VECTOR3_ZERO;
    float fInputVectorLen = 0.0f;

    if (readPad) AnalyzeInputVector(vInputVector, fInputVectorLen);
#ifdef TARGET_PC
    auto down = CPCPhysicalController::IsKeyDown;
    auto tap = CPCPhysicalController::IsKeyTrigger;
    if (opponent && (down(DIK_I) || down(DIK_J) || down(DIK_K) || down(DIK_L)))
    {
        vInputVector.x = float(down(DIK_L)-down(DIK_J));
        vInputVector.z = float(down(DIK_K)-down(DIK_I));
        fInputVectorLen = Math::Vec3_Length(&vInputVector);
    }
#endif

    float fInputVecScale = 1.0f;
#ifdef TARGET_WEB
    fInputVecScale = 0.7f;
#endif /* TARGET_WEB */

    if (fInputVectorLen <= (0.4f * fInputVecScale))
    {
        m_input.m_move = MOVE_IDLE;
        m_input.m_fDirection = 0.0f;
    }
    else
    {
        m_input.m_move = (fInputVectorLen >= (0.9f * fInputVecScale) ? MOVE_RUN : MOVE_WALK);

        RwMatrix modeling;
        CGameProperty::GetCameraFrameMatrix(&modeling);

        RwV3d vecRight = Math::VECTOR3_ZERO;
        Math::Vec3_Normalize(&vecRight, &modeling.right);
        Math::Vec3_Scale(&vecRight, &vecRight, vInputVector.x);

        RwV3d vecAt = Math::VECTOR3_ZERO;
        Math::Vec3_Normalize(&vecAt, &modeling.at);
        Math::Vec3_Scale(&vecAt, &vecAt, vInputVector.z);

        RwV3d vecTarget = Math::VECTOR3_ZERO;
        Math::Vec3_Add(&vecTarget, &vecAt, &vecRight);
        vecTarget.y = 0.0f;
        
        Math::Vec3_Normalize(&vecTarget, &vecTarget);

        m_input.m_fDirection = Math::ATan2(-vecTarget.x, -vecTarget.z);
    };

    uint32 uDigital = readPad ? m_padstream.GetDigital(m_nControllerNo) : 0;
    uint32 uDigitalTrigger = readPad ? m_padstream.GetDigitalTrigger(m_nControllerNo) : 0;

    if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_DASH))
        m_input.m_dash = DASH_ON;

    if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_JUMP))
        m_input.m_jump = JUMP_ON;
    
    if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_A) &&
        IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_B))
    {
        m_input.m_attack = ATTACK_C;
    }
    else if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_B))
    {
        m_input.m_attack = ATTACK_B;
    }
    else if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_A))
    {
        m_input.m_attack = ATTACK_A;
    };

    if (IGamepad::CheckFunction(uDigital, IGamepad::FUNCTION_ATTACK_B))
        m_input.m_attackCharge = ATTACK_CHARGE_ON;
    
    if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_SHOT))
        m_input.m_knife = KNIFE_ON;

    if (IGamepad::CheckFunction(uDigital, IGamepad::FUNCTION_GUARD))
        m_input.m_guard = GUARD_ON;

    if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_B) &&
        IGamepad::CheckFunction(uDigital, IGamepad::FUNCTION_GUARD))
        m_input.m_lift = LIFT_ON;

    uint32 uRecorverMask = CController::DIGITAL_RUP
                         | CController::DIGITAL_RDOWN
                         | CController::DIGITAL_RLEFT
                         | CController::DIGITAL_RRIGHT;
    if (uDigitalTrigger & uRecorverMask)
        m_input.m_recover = RECOVER_ON;

    if (IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_A) ||
        IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_ATTACK_B) ||
        IGamepad::CheckFunction(uDigitalTrigger, IGamepad::FUNCTION_JUMP))
        m_input.m_passive = PASSIVE_ON;

#ifdef TARGET_PC
    if (opponent)
    {
        if (tap(DIK_U) && tap(DIK_O)) m_input.m_attack = ATTACK_C;
        else if (tap(DIK_U)) m_input.m_attack = ATTACK_A;
        else if (tap(DIK_O)) m_input.m_attack = ATTACK_B;
        if (tap(DIK_O) && down(DIK_Y)) m_input.m_lift = LIFT_ON;
        if (down(DIK_O)) m_input.m_attackCharge = ATTACK_CHARGE_ON;
        if (tap(DIK_P)) m_input.m_knife = KNIFE_ON;
        if (tap(DIK_H)) m_input.m_jump = JUMP_ON;
        if (down(DIK_Y)) m_input.m_guard = GUARD_ON;
        if (tap(DIK_N)) m_input.m_dash = DASH_ON;
        if (tap(DIK_U) || tap(DIK_O) || tap(DIK_H)) { m_input.m_passive = PASSIVE_ON; m_input.m_recover = RECOVER_ON; }
    }
#endif
    if (Training::Active() && m_input.m_move == MOVE_IDLE &&
        m_pPlayerChr->GetStatus() == PLAYERTYPES::STATUS_IDLE && CGameProperty::GetPlayerNum() == 2)
    {
        RwV3d me,other;
        m_pPlayerChr->GetPosition(&me);
        CGameProperty::Player(1-m_pPlayerChr->GetPlayerNo())->GetPosition(&other);
        m_pPlayerChr->SetDirection(Math::ATan2(other.x-me.x,other.z-me.z));
    }
    if (readPad) m_padstream.GetInput(&m_input, sizeof(m_input));
};


void CManipulator::AnalyzeInputVector(RwV3d& rvInputVector, float& rfInputVectorLength)
{
    float x =  static_cast<float>(m_padstream.GetAnalogX(m_nControllerNo));
    float y = -static_cast<float>(m_padstream.GetAnalogY(m_nControllerNo));

    x = (x >= 0.0f ? (x / static_cast<float>(TYPEDEF::SINT16_MAX)) : -(x / static_cast<float>(TYPEDEF::SINT16_MIN)));
    y = (y >= 0.0f ? (y / static_cast<float>(TYPEDEF::SINT16_MAX)) : -(y / static_cast<float>(TYPEDEF::SINT16_MIN)));

    rvInputVector.x = x;
    rvInputVector.y = 0.0f;
    rvInputVector.z = y;
    
    rfInputVectorLength = Math::Vec3_Length(&rvInputVector);

#if defined(TARGET_PC) || defined(TARGET_WEB)
    uint32 digitalMovementMask = CController::DIGITAL_LUP
                               | CController::DIGITAL_LDOWN
                               | CController::DIGITAL_LLEFT
                               | CController::DIGITAL_LRIGHT;

    uint32 digital = m_padstream.GetDigital(m_nControllerNo);
    if (!(digital & digitalMovementMask))
        return;
    
    float xDigital = 0.0f;
    float yDigital = 0.0f;

    if (digital & CController::DIGITAL_LLEFT)
        xDigital = -1.0f;
    else if (digital & CController::DIGITAL_LRIGHT)
        xDigital = 1.0f;

    if (digital & CController::DIGITAL_LUP)
        yDigital = -1.0f;
    else if (digital & CController::DIGITAL_LDOWN)
        yDigital = 1.0f;
    
    rvInputVector.x = xDigital;
    rvInputVector.y = 0.0f;
    rvInputVector.z = yDigital;
    rfInputVectorLength = 1.0f;
#endif /* defined(TARGET_PC) || defined(TARGET_WEB) */
};


void CManipulator::SetSpecificAbilityFlag(void)
{
    /* push flag ctrl */
    if (m_input.m_move == MOVE_RUN)
        m_pPlayerChr->SetPlayerFlag(PLAYERTYPES::FLAG_PUSH);
    else
        m_pPlayerChr->ClearPlayerFlag(PLAYERTYPES::FLAG_PUSH);

    /* console flag ctrl */
    if (m_input.m_attack)
        m_pPlayerChr->SetPlayerFlag(PLAYERTYPES::FLAG_CONSOLE);
    else
        m_pPlayerChr->ClearPlayerFlag(PLAYERTYPES::FLAG_CONSOLE);
};


void CManipulator::SetConfusionInput(void)
{
	if (m_pPlayerChr->TestAttribute(PLAYERTYPES::ATTRIBUTE_CONFUSION))
	{
		m_input.m_fDirection += MATH_PI;
		if (m_input.m_fDirection > MATH_PI2)
			m_input.m_fDirection -= MATH_PI2;
	};
};


void CManipulator::ClearInput(void)
{
    m_input.m_move          = MOVE_IDLE;
    m_input.m_dash          = DASH_OFF;
    m_input.m_jump          = JUMP_OFF;
    m_input.m_attack        = ATTACK_OFF;
    m_input.m_attackCharge  = ATTACK_CHARGE_OFF;
    m_input.m_knife         = KNIFE_OFF;
    m_input.m_guard         = GUARD_OFF;
    m_input.m_lift          = LIFT_OFF;
    m_input.m_recover       = RECOVER_OFF;
    m_input.m_passive       = PASSIVE_OFF;
    m_input.m_fDirection    = 0.0f;
};
