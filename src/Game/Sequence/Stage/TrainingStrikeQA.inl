// Runs only from an isolated -sceneqa -trainingqa -entityqa -strikeqa copy.
// Position the two actors, then let the actual attack and receiving tests resolve.
static void ExerciseTechniques()
{
    using namespace Training;
    using namespace PLAYERTYPES;
    auto& t=Current();
    auto& sample=TrainingQA::Sample();
    if (sample.done) return;
    auto* a=CGameProperty::Player(0)->GetCurrentCharacter();
    auto* b=CGameProperty::Player(1)->GetCurrentCharacter();
    if (!a || !b) return;
    const auto* rig=Entry(t.fighter);
    static const char native[]="A|AA|AAB|AAC|AABB|AABC|AABBB|AABBC|B|RunAttack|JAttack|Shuriken|JShuriken|Charge1|Charge2|Charge3";
    const char* list=rig?rig->attacks:native;
    const int count=ClipCount(list);
    if (++sample.frame<1) return;
    if (sample.index>=count)
    {
        sample.done=true;
        OUTPUT("[Strike] complete pick=%d count=%d\n",t.fighter,count);
        return;
    }
    if (sample.frame==1)
    {
        Clip(list,sample.index,sample.clip);
        t.ResetRound();
        t.unlimitedHP=false;
        for (auto* p:{a,b})
        {
            p->ResetVelocity();
            p->ResetAcceleration();
            p->SetInvincibilityEnable(false,0.f);
            p->SetBlinkEnable(false,0.f);
            p->ChangeStatus(STATUS_IDLE);
        }
        // Face each other on a flat part of the Warehouse, away from the crates.
        float distance=sample.range==0?1.52f:sample.range==1?2.45f:sample.range==2?1.03f:sample.range==3?3.85f:1.55f;
        const bool ranged=rig && rig->ranged;
        if (sample.range==0 && ranged) distance=3.7f;
        RwV3d me={-distance*.5f,.05f,3.8f},other={distance*.5f,.05f,3.8f};
        if (t.fighter==FindEnemy(75))
        {
            CGimmickManager::SetPlayerStartPosition(0,false);
            a->GetPosition(&me);
            other=me;
            other.x+=distance;
        }
        a->SetPosition(&me);b->SetPosition(&other);
        a->SetDirection(1.57079633f);b->SetDirection(-1.57079633f);
        RefillTrainingFighter(0);
        sample.contact=sample.frames=sample.shots=sample.effects=sample.damage=0;
        sample.active=false;
        sample.sleep=sample.bind=sample.thrown=sample.phase=sample.warp=0;
    }
    if (sample.frame==36)
    {
        // The last two retries are anti-air tests. Give the opponent jump
        // velocity rather than resizing or bypassing the collision volumes.
        if (sample.range>=3)
        {
            RwV3d v={0.f,7.8f,0.f};
            b->SetVelocity(&v);
            b->ChangeStatus(STATUS_AERIAL);
        }
        sample.active=true;
        sample.window=115;
        if (rig)
            static_cast<CTrainingEntity*>(a)->SelectTechnique(sample.index);
        else
        {
            static const STATUS states[]={STATUS_ATTACK_A,STATUS_ATTACK_AA,STATUS_ATTACK_AAB,STATUS_ATTACK_AAC,
                STATUS_ATTACK_AABB,STATUS_ATTACK_AABC,STATUS_ATTACK_AABBB,STATUS_ATTACK_AABBC,STATUS_ATTACK_B,
                STATUS_ATTACK_RUN,STATUS_ATTACK_JUMP,STATUS_ATTACK_KNIFE,STATUS_ATTACK_KNIFE_JUMP};
            // Enter legal predecessor states before testing the requested stage in
            // isolation. Do not advance the simulation or score setup damage.
            const int i=sample.index;
            if (i>=1 && i<=7) a->ChangeStatus(STATUS_ATTACK_A);
            if (i>=2 && i<=7) a->ChangeStatus(STATUS_ATTACK_AA);
            if (i>=4 && i<=7) a->ChangeStatus(STATUS_ATTACK_AAB);
            if (i==6 || i==7) a->ChangeStatus(STATUS_ATTACK_AABB);
            if (i==8 || i>=13) a->ChangeStatus(STATUS_ATTACK_B_CHARGE);
            if (i>=13)
            {
                CHARGEPHASE charge=CHARGEPHASE_ZERO;
                a->CheckChargeTime((i-12)*(t.fighter>=8?.45f:1.f)+.01f,&charge);
                sample.phase=int(charge);
            }
            if (i==9) a->ChangeStatus(STATUS_RUN);
            if (sample.index==10 || sample.index==12)
            {
                RwV3d p;
                a->GetPosition(&p);
                p.y+=i==12?.45f:sample.range==2?.62f:1.35f;
                a->SetPosition(&p);
                if (i==10 && sample.range==2)
                {
                    RwV3d step={3.8f,0.f,0.f};
                    a->SetVelocity(&step);
                }
                a->ChangeStatus(STATUS_AERIAL);
            }
            a->ChangeStatus(i>=13?STATUS_ATTACK_B:states[i]);
        }
        RwV3d p,q;
        a->GetPosition(&p);b->GetPosition(&q);
        OUTPUT("[Strike] try=%s distance=%.2f start=%.2f,%.2f,%.2f\n",sample.clip,q.x-p.x,p.x,p.y,p.z);
    }
    if (sample.frame==37)
    {
        std::snprintf(sample.actual,sizeof(sample.actual),"%s",a->GetMotionName());
        const int length=int(60.f*a->GetMotionEndTime());
        sample.window=Clamp(length+104,135,440);
    }
    if (sample.active)
    {
        if (b->GetStatus()==STATUS_THROWN_COMBINATION || b->GetStatus()==STATUS_THROWN || b->GetStatus()==STATUS_THROWN_BACK)
            ++sample.thrown;
        if (rig && rig->enemy==80 && !std::strcmp(sample.clip,"Warp1"))
        {
            RwV3d p,q;
            a->GetPosition(&p); b->GetPosition(&q);
            if (p.x>q.x) ++sample.warp;
        }
        if (b->GetStatus()==STATUS_SLEEP) ++sample.sleep;
        if (b->GetStatus()==STATUS_BIND) ++sample.bind;
    }
    if (sample.active && sample.frame>=sample.window)
    {
        if (rig && static_cast<CTrainingEntity*>(a)->Busy() && sample.frame<800)
        {
            sample.window=sample.frame+70;
            return;
        }
        OUTPUT("[Strike] pick=%d index=%d request=%s played=%s range=%d active=%d shots=%d effects=%d contacts=%d hits=%d damage=%d sleep=%d bind=%d thrown=%d phase=%d warp=%d\n",
            t.fighter,sample.index,sample.clip,sample.actual,sample.range,sample.frames,sample.shots,sample.effects,
            sample.contact,t.hits[0],sample.damage,sample.sleep,sample.bind,sample.thrown,sample.phase,sample.warp);
        sample.active=false;
        if (sample.damage>0 || sample.sleep || sample.thrown || sample.warp || ++sample.range>=5)
        {
            ++sample.index;
            sample.range=0;
        }
        sample.frame=-10;
    }
}
