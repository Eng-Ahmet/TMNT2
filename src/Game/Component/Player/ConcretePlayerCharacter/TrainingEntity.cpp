#include "TrainingEntity.hpp"
#include "System/Common/TrainingQA.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/Component/GameMain/TrainingMaps.hpp"
#include "BossAbilityUtil.hpp"
#include "EliteGuard.hpp"
#include "Game/Component/Player/PlayerTracer.hpp"
#include "Game/System/Hit/HitAttackManager.hpp"
#include "Game/System/Hit/HitCatchData.hpp"
#include "Game/Component/Effect/MagicManager.hpp"
#include "Game/Component/Effect/EffectManager.hpp"
#include "Game/Component/Player/Manipulator.hpp"
#include "Game/Component/Player/PlayerStateMachine.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/Module/ModuleManager.hpp"
#include "Game/Component/Module/CircleShadowModule.hpp"
#include "Game/Component/Shot/ShotManager.hpp"
#include "Game/System/Hit/HitAttackData.hpp"
#include "Game/System/Map/WorldMap.hpp"
#include "Game/Component/Gimmick/GimmickManager.hpp"
#include <cmath>

namespace
{
    // Enemy clips do not have the same transitions as the player combo tree.
    // The adapter drives them directly while the engine still sees player states.
    struct NativePose final : CStatus
    {
        bool IsEnableChangeStatus(PLAYERTYPES::STATUS) override { return true; }
        void OnAttach() override {}
        void OnRun() override {}
        void OnDetach() override {}
    };
    class NativeControl final : public CManipulator
    {
    public:
        NativeControl(CPlayerCharacter* c,int pad):CManipulator(c->GetName(),c,pad){}
        void Run() override
        {
            auto* actor=static_cast<CTrainingEntity*>(m_pPlayerChr);
            AnalyzeInputDevice(actor);
            actor->Control(int(m_input.m_move),m_input.m_fDirection,
                m_input.m_knife==KNIFE_ON ? 3 : int(m_input.m_attack),m_input.m_guard==GUARD_ON,
                m_input.m_jump==JUMP_ON,m_input.m_dash==DASH_ON);
        }
    };
}

CManipulator* CTrainingEntity::Controller(CPlayerCharacter* c,int port)
{
    return new NativeControl(c,port);
}

CTrainingEntity::CTrainingEntity(PLAYERID::VALUE slot,const Training::Entity& e)
:CPlayerCharacter(e.rig,slot,GAMETYPES::COSTUME_NONE),rig(e)
{
    CPlayerCharacter::PARAMETER p={};
    p.m_chrparameter.m_bToon=true;
    p.m_chrparameter.m_pszModelName=e.rig;
    p.m_chrparameter.m_pszMotionSetName=e.rig;
    BossAbilityUtil::ApplyEliteGuardMovementStandard(p.m_feature);
    p.m_feature.m_nKnifeAttachBoneID=0;
    p.m_pStateMachine=new CPlayerStateMachine(this,PLAYERTYPES::NORMALMAX);
    for(int i=PLAYERTYPES::NORMALSTART;i<PLAYERTYPES::NORMALMAX;++i)
        p.m_pStateMachine->RegistStatus(PLAYERTYPES::STATUS(i),new NativePose);
    Initialize(&p);
    if (e.enemy>=92 && e.enemy<=95)
    {
        // BaseEliteFootChr applies this tint when it spawns a shadow copy.
        RwRGBA color=GetModel()->GetColor();
        color.red=RwUInt8(color.red*.3f);color.green=RwUInt8(color.green*.3f);color.blue=RwUInt8(color.blue*.3f);
        GetModel()->SetColor(color);
        SetAmbientLightEnable(false);
    }
    ChangeMotion(rig.idle,true);
    SetEnableBodyHit(true);
    m_pModuleMan->Include(CCircleShadowModule::New(this,1.3f,1.3f,false));
    initialized=true;
    OUTPUT("[Roster] ready rig=%s idle=%s duration=%.2f\n",rig.rig,GetMotionName(),GetMotionEndTime());
}

PLAYERTYPES::STATUS CTrainingEntity::RequestStatusMorphing(PLAYERTYPES::STATUS s)
{
    return s>=0 && s<PLAYERTYPES::NORMALMAX?s:PLAYERTYPES::STATUS_IDLE;
}
void CTrainingEntity::Pose(const char* clip,PLAYERTYPES::STATUS state,bool restart)
{
    if (!clip || !*clip) clip=rig.idle;
    if (GetStatus()!=state) ChangeStatus(state);
    if (restart || std::strcmp(GetMotionName(),clip) || IsMotionEnd())
    {
        ChangeMotion(clip,true);
        SetMotionSpeed(1.f);
        PlayMotion();
    }
}

void CTrainingEntity::Control(int move,float dir,int attack,bool guard,bool jump,bool dash)
{
    auto& t=Training::Current();
    if (!initialized || !t.Active() || t.preview || t.Finished() || GetPlayerNo()<0) return;
    if (lastRound!=t.round)
    {
        lastRound=t.round;
        splitCooldown=stagger=recovery=air=comboWait=hover=0;
        airborne=shot=false;
        chain=attackKey=technique=0;
        ResetVelocity();
        Pose(rig.idle,PLAYERTYPES::STATUS_IDLE,true);
    }
    const float dt=CGameProperty::GetElapsedTime();
    comboWait-=dt;
    splitCooldown-=dt;
    if (stagger>0 || recovery>0) return;
    if (pending>=0)
    {
        technique=pending;
        pending=-1;
        guard=true;
        attack=1;
    }
    RwV3d v=GetVelocity();
    v.x=v.z=0;
    if (move) SetDirection(dir);
    if (guard && !attack && *rig.guard)
    {
        Pose(rig.guard,PLAYERTYPES::STATUS_GUARD);
        SetVelocity(&v);
        return;
    }
    if (jump && !airborne && !rig.rooted && (*rig.jump || rig.flying))
    {
        airborne=true;
        air=rig.flying?.5f:.85f;
        v.y=rig.flying?3.5f:7.6f;
    }
    RwV3d forward=Math::VECTOR3_ZERO;
    RotateVectorByDirection(&forward,&Math::VECTOR3_AXIS_Z);
    if (attack && *rig.light)
    {
        if (!move && CGameProperty::GetPlayerNum()==2)
        {
            RwV3d me,other;
            GetPosition(&me);
            CGameProperty::Player(1-GetPlayerNo())->GetPosition(&other);
            SetDirection(Math::ATan2(other.x-me.x,other.z-me.z));
            RotateVectorByDirection(&forward,&Math::VECTOR3_AXIS_Z);
        }
        const char* clip=attack==1?rig.light:attack==2?rig.heavy:rig.special;
        if (airborne && Training::Has(rig.motions,"JAttack")) clip="JAttack";
        else if (attack==1 && comboWait>0 && chain<2)
        {
            const char* follow=chain==0?"AA":"AAA";
            if (Training::Has(rig.motions,follow)) {clip=follow;++chain;}
            else chain=0;
        }
        else chain=0;
        if (airborne && attack==3)
            for (auto* missile:{"JKunai","JSyuriken","JShuriken"})
                if (Training::Has(rig.motions,missile)) clip=missile;
        if (move && attack==1 && Training::Has(rig.motions,"RunAttack")) clip="RunAttack";
        if (guard && *rig.attacks)
        {
            // Cycle the authored moves, excluding the submerged phase on dry maps.
            const int count=Training::ClipCount(rig.attacks);
            for (int i=0;i<count;++i)
            {
                Training::Clip(rig.attacks,technique,extra);
                technique=(technique+1)%count;
                if (std::strncmp(extra,"Swim",4) || Training::Map(t.arena).stage==STAGEID::ID_ST42NB)
                {
                    clip=extra;
                    if (rig.enemy==75 && Training::Map(t.arena).stage!=STAGEID::ID_ST42NB)
                    {
                        char candidate[64];
                        Training::Clip(rig.attacks,technique,candidate);
                        if (!std::strncmp(candidate,"Swim",4)) technique=(technique+1)%count;
                    }
                    t.technique[GetPlayerNo()]=technique;
                    break;
                }
            }
        }
        attackKey=attack;
        BeginTechnique(clip);
        comboWait=recovery+.62f;
        if (!rig.rooted && !rig.ranged)
        {
            const float burst=rig.flying?3.8f:rig.enemy==62?2.8f:move?1.8f:.65f;
            v.x=forward.x*burst;v.z=forward.z*burst;
            if ((rig.enemy==30 || rig.enemy==33) && !std::strcmp(clip,"JAttack"))
            {
                v.x=forward.x*4.f;v.z=forward.z*4.f;v.y=7.6f;
                airborne=true;air=.75f;
            }
            if ((rig.enemy==76 || rig.enemy==92) && !std::strcmp(clip,"B"))
            {
                v.x=forward.x*10.f;v.z=forward.z*10.f;v.y=-5.f;
            }
        }
        OUTPUT("[Roster] %s attack=%s length=%.2f\n",rig.rig,clip,recovery);
    }
    else if (move && !rig.rooted)
    {
        const float speed=(rig.flying?4.7f:rig.enemy==81?2.8f:rig.enemy==62?4.9f:move==2?5.7f:2.7f)*(dash?1.15f:1.f);
        v.x=forward.x*speed;v.z=forward.z*speed;
        Pose(airborne && *rig.jump?rig.jump:rig.move,PLAYERTYPES::STATUS_RUN);
    }
    else Pose(airborne && *rig.jump?rig.jump:rig.idle,PLAYERTYPES::STATUS_IDLE);
    SetVelocity(&v);
}

#include "TrainingActions.inl"

void CTrainingEntity::Run()
{
    auto& t=Training::Current();
    if (t.Active() && (t.preview || t.Finished()))
    {
        recovery=0;
        ResetVelocity();
        const int seat=GetPlayerNo();
        const char* pose=rig.idle;
        if (t.preview && seat==t.view && *t.playingClip) pose=t.playingClip;
        else if (!t.preview && seat>=0 && seat<2)
        {
            if (!t.hp[seat]) pose=rig.down;
            else if (t.finishTime<1.6f)
                pose=Training::Has(rig.motions,"Tojo")?"Tojo":Training::Has(rig.motions,"Idle2")?"Idle2":
                    *rig.guard?rig.guard:*rig.light?rig.light:rig.idle;
        }
        Pose(pose,PLAYERTYPES::STATUS_IDLE);
        CPlayerCharacter::Run();
        return;
    }
    const float dt=CGameProperty::GetElapsedTime();
    if ((air-=dt)<=0) airborne=false;
    if (stagger>0) stagger-=dt;
    if (recovery>0)
    {
        if (!shot && (TestCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING) ||
            GetMotionTime()>=.45f*GetMotionEndTime()))
        {
            shot=true;
            Launch();
        }
        recovery-=dt;
        if (recovery<=0 || IsMotionEnd())
        {
            if (!shot) Launch();
            if (next) NextPhase();
            else
            {
                recovery=0;
                Pose(rig.idle,PLAYERTYPES::STATUS_IDLE);
            }
        }
    }
    if (rig.flying)
    {
        SetCharacterFlag(CHARACTERTYPES::FLAG_CANCEL_GRAVITY);
        RwV3d pos,v=GetVelocity();
        GetPosition(&pos);
        const float floor=t.gauntlet?Training::CourtHeight:CWorldMap::GetMapHeight(&pos);
        if (floor!=CWorldMap::INVALID_MAP_HEIGHT)
        {
            hover+=dt;
            const float altitude=airborne?1.8f:recovery>0?.65f:1.1f+.12f*std::sin(hover*3.f);
            v.y=Clamp((floor+altitude-pos.y)*6.f,-4.f,4.f);
            SetVelocity(&v);
        }
    }
    CPlayerCharacter::Run();
}

void CTrainingEntity::CalcAttackPower(CHitAttackData& hit)
{
    CPlayerCharacter::CalcAttackPower(hit);
    if (recovery<=0) hit.SetTarget(CHitAttackData::TARGET_NONE);
    else if (hit.GetStatus()==CHitAttackData::STATUS_THROW)
    {
        // Enemy throws expect an AI-owned capture controller. Use the same
        // contact frame and launch the opponent through the player hit path.
        hit.SetStatus(CHitAttackData::STATUS_FLYAWAY);
        hit.SetFlyawayParameter(6.f,6.f);
    }
}
void CTrainingEntity::OnMessageAttackResult(CHitCatchData* hit)
{
    CPlayerCharacter::OnMessageAttackResult(hit);
    if (rig.enemy!=87 || hit->GetResult()!=CHitCatchData::RESULT_HIT ||
        hit->GetAttack()->GetStatus()!=CHitAttackData::STATUS_SLEEP ||
        hit->GetAttack()->GetPower()!=30 || hit->GetAttack()->GetObject()!=this) return;
    auto& t=Training::Current();
    int seat=GetPlayerNo();
    if (!t.Active() || seat<0 || seat>1 || t.Finished()) return;
    RwV3d target;
    CGameProperty::Player(1-seat)->GetCurrentCharacter()->GetBodyPosition(&target);
    CMagicManager::CParameter param;
    param.SetPositon(&target);
    param.SetObject(this);
    param.SetTarget(new CPlayerTracer(this));
    uint32 h=CMagicManager::Play(MAGICID::ID_HPSTEAL,&param);
    if (h) CMagicManager::SetLive(h,1.25f);
    t.hp[seat]=Min(Training::MaxHP,t.hp[seat]+30);
}
void CTrainingEntity::OnMessageReceivedDamage(int32 damage)
{
    if (damage<=0 || stagger>0 || Training::Current().Finished()) return;
    CPlayerCharacter::OnMessageReceivedDamage(damage);
    recovery=0;chain=0;
    stagger=damage>15?.45f:.24f;
    RwV3d v;
    RotateVectorByDirection(&v,&Math::VECTOR3_AXIS_Z);
    const float push=rig.rooted?0.f:-2.7f;
    v.x*=push;v.z*=push;v.y=damage>15&&!rig.rooted?2.f:0.f;
    SetVelocity(&v);
    Pose(damage>15?rig.down:rig.hurt,PLAYERTYPES::STATUS_KNOCK_FRONT,true);
}
void CTrainingEntity::OnSteppedDeathFloor()
{
    if(GetPlayerNo()>=0) CGimmickManager::SetPlayerStartPosition(GetPlayerNo(),false);
}
