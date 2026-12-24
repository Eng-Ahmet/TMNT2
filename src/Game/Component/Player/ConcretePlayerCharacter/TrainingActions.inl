// Training-only bridges to the same player-owned shots and magic used by
// the game. A technique can contain several authored motion phases.
void CTrainingEntity::BeginTechnique(const char* clip)
{
    splitting=!std::strcmp(clip,"Split");
    if (splitting && splitCooldown>0.f)
    {
        splitting=false;
        clip=rig.light;
    }
    std::snprintf(path,sizeof(path),"%s",clip);
    for (int i=0;i<Training::ClipCount(rig.attacks);++i)
    {
        char key[64];
        Training::Clip(rig.attacks,i,key);
        if (!std::strcmp(key,clip))
        {
            Training::Clip(rig.sequences,i,path);
            break;
        }
    }
    next=path;
    NextPhase();
}

void CTrainingEntity::NextPhase()
{
    char* clip=next;
    next=std::strchr(clip,'+');
    if (next) *next++=0;
    shot=false;
    ClearCharacterFlag(CHARACTERTYPES::FLAG_OCCURED_TIMING);
    Pose(clip,attackKey==1?PLAYERTYPES::STATUS_ATTACK_A:PLAYERTYPES::STATUS_ATTACK_B,true);
    recovery=Max(.14f,GetMotionEndTime());
    comboWait=recovery+.62f;
}

void CTrainingEntity::Launch()
{
    const int id=rig.enemy;
    const auto is=[this](const char* s){return !std::strcmp(GetMotionName(),s);};
    RwV3d feet,forward,other;
    GetPosition(&feet);
    RotateVectorByDirection(&forward,&Math::VECTOR3_AXIS_Z);
    CGameProperty::Player(1-GetPlayerNo())->GetPosition(&other);
    RwV3d origin={feet.x+forward.x*.42f,feet.y+(rig.flying?.1f:.94f),feet.z+forward.z*.42f};
    const auto effect=[&](EFFECTID::VALUE type,const RwV3d& p) {
        if (!CEffectManager::GetEffectFromPool(EFFECTID::GetNameFromID(type))) return;
        auto h=CEffectManager::Play(type,&p,GetDirection());
        if (h && TrainingQA::Sample().active) ++TrainingQA::Sample().effects;
    };
    const auto magic=[&](MAGICID::VALUE type,const RwV3d& p) {
        return CMagicManager::Play(MAGICID::GetNameFromID(type),&p,&forward,this);
    };
    const auto missile=[&](SHOTID::VALUE type,const RwV3d& p,float offset) {
        CShotManager::Shot(type,&p,GetDirection()+offset,this,0.f);
    };
    const auto volley=[&](SHOTID::VALUE type,int radius) {
        for (int i=-radius;i<=radius;++i) missile(type,origin,.16f*i);
    };
    if (splitting)
    {
        EliteGuard::SummonShadowClones(this,2,feet,8.f,id-76);
        splitCooldown=10.f;
        return;
    }
    if (rig.ranged && (is("A2") || is("ADown2") || is("AUp2") || is("A") || is("B")))
    {
        if (id==11 || id==12)
            missile(attackKey==2 || is("ADown2")?SHOTID::ID_ARROW_FIRE:
                attackKey==3 || is("AUp2")?SHOTID::ID_ARROW_SLEEP:SHOTID::ID_ARROW,origin,0.f);
        else if (id==55) missile(SHOTID::ID_BOMB,origin,0.f);
        else magic(id==32?MAGICID::ID_GUNBALL:id==36 || id==37?MAGICID::ID_LASER_BEAM_TRI:
            id==10 || id==56?MAGICID::ID_LASER_BEAM_ALL:MAGICID::ID_LASER_BEAM_FED,origin);
        return;
    }
    switch (id)
    {
    case 1:
        if (is("C")) missile(SHOTID::ID_GRENADE,origin,0.f);
        break;
    case 30: case 33:
        if (is("JAttack")) effect(EFFECTID::ID_WINDWARP_START,feet);
        break;
    case 31:
        if (is("C")) effect(EFFECTID::ID_ALL_DASH2,feet);
        break;
    case 42: case 43:
        if (is("A")) { effect(EFFECTID::ID_SPIDERSMOKE,origin); magic(MAGICID::ID_SPIDERNET,origin); }
        break;
    case 44: case 45: case 46: case 47:
        if (is(id<46?"A":"D")) magic(MAGICID::ID_TBSHOT,origin);
        break;
    case 52:
        if (is("A")) magic(MAGICID::ID_SLEEPGAS_1,origin);
        break;
    case 53:
        if (is("B1")) effect(EFFECTID::ID_ALL_TAME2,origin);
        if (is("B2")) effect(EFFECTID::ID_ALL_DASH2,feet);
        break;
    case 60: case 61: case 62:
        if (is("C1")) effect(EFFECTID::ID_SHRD_ELEC,origin);
        if (is("C2")) magic(MAGICID::ID_EXPL_B1_PLAYER,origin);
        break;
    case 65: case 66:
        if (is("B")) magic(MAGICID::ID_SPSM_TBSHOT,origin);
        break;
    case 70: case 71: case 72: case 73:
        if (is("JSyuriken")) missile(SHOTID::ID_KNIFE_ENEMY,origin,0.f);
        break;
    case 74: case 82: case 83: case 84:
        if (is("JAttack2")) magic(MAGICID::ID_WINDPRESS,feet);
        if (id==84)
        {
            if (is("C1")) effect(EFFECTID::ID_ALL_TAME2,origin);
            if (is("C2")) effect(EFFECTID::ID_SHRD_ELEC,origin);
            if (is("JKunai")) volley(SHOTID::ID_KUNAI_ENEMY,2);
            if (is("Dash1") || is("Dash2")) effect(EFFECTID::ID_ALL_DASH2,feet);
        }
        else if (id!=74 && is("C")) effect(EFFECTID::ID_WHITESMOKE,feet);
        break;
    case 75:
        if (is("AAA") || is("E2") || is("Swim4")) magic(MAGICID::ID_WINDPRESS,feet);
        if (is("Swim1") || is("Swim3")) effect(EFFECTID::ID_ALL_W_SPLASH,feet);
        break;
    case 76: case 77: case 78: case 79: case 92: case 93: case 94: case 95:
        if (is("AAA") || is("B2")) effect(EFFECTID::ID_ALL_DASH2,feet);
        if ((id==78 || id==94) && is("C"))
        {
            for (int i=-1;i<=1;++i)
            {
                RwV3d point={other.x+i*forward.z,other.y,other.z-i*forward.x};
                missile(SHOTID::ID_SPEAR,point,0.f);
            }
        }
        break;
    case 80:
        if (is("Enmaku")) magic(MAGICID::ID_ULNIN_ENMAKU,feet);
        if (is("JShuriken")) volley(SHOTID::ID_SCATTER_KNIFE,3);
        if (is("Fundou")) missile(SHOTID::ID_SPINNING_WEIGHT,origin,0.f);
        if (is("Ryu1")) effect(EFFECTID::ID_DRAGONSMOKE,origin);
        if (is("Ryu2") || is("Ryu3"))
        {
            auto h=magic(MAGICID::ID_ULNIN_ENMAKU,origin);
            if (h) CMagicManager::SetDamage(h,20);
        }
        if (is("Warp1")) effect(EFFECTID::ID_WINDWARP_START,feet);
        if (is("Warp2"))
        {
            RwV3d dest={other.x+forward.x*1.6f,other.y,other.z+forward.z*1.6f};
            float ground=CWorldMap::GetMapHeight(&dest);
            if (ground!=CWorldMap::INVALID_MAP_HEIGHT && std::fabs(ground-feet.y)<1.5f)
            {
                dest.y=ground;
                SetPosition(&dest);
                SetDirection(Math::ATan2(-forward.x,-forward.z));
                effect(EFFECTID::ID_WINDWARP_OUT,dest);
            }
        }
        break;
    case 81:
        if (is("E1")) magic(MAGICID::ID_SPSM_TBSHOT,origin);
        if (is("E2"))
        {
            auto h=magic(MAGICID::ID_SLEEPGAS_1,origin);
            if (h)
            {
                RwV3d speed={forward.x*3.5f,0.f,forward.z*3.5f};
                CMagicManager::SetScale(h,3.f);
                CMagicManager::SetSpeed(h,&speed);
            }
        }
        if (is("D")) effect(EFFECTID::ID_SPSM_KABECRASH,origin);
        break;
    case 85:
        if (is("BB") || is("AAAAA")) effect(EFFECTID::ID_BLADE_FLASh,origin);
        if (is("BB")) magic(MAGICID::ID_WINDPRESS,feet);
        break;
    case 86: case 96:
        if (is("JShuriken") || is("Shuriken"))
        {
            if (id==86 && is("Shuriken")) magic(MAGICID::ID_LASER_BEAM_ALL,origin);
            else missile(SHOTID::ID_KNIFE_ENEMY,origin,0.f);
        }
        if (is("AAB")) magic(MAGICID::ID_LEO_SP,origin);
        if (is("AAC")) magic(MAGICID::ID_MIC_SP,origin);
        if (is("B")) magic(MAGICID::ID_RAP_SP,origin);
        break;
    case 87:
        if (is("Shuriken") || is("JShuriken")) magic(MAGICID::ID_SLABALL,origin);
        if (is("C1")) effect(EFFECTID::ID_SLA_BARRIER,origin);
        if (is("C3") || is("Nage1"))
        {
            // The original boss resolves drain within five units. Let the
            // receiver decide immunity and guard before returning any health.
            const bool drain=is("C3");
            RwSphere zone={};
            zone.center=origin;
            zone.radius=drain?5.f:1.1f;
            if (!drain) {zone.center.x+=forward.x*.55f; zone.center.z+=forward.z*.55f;}
            CHitAttackData strike;
            strike.SetObject(GetHandle());
            strike.SetTarget(CHitAttackData::TARGET_PLAYER);
            strike.SetAntiguard(CHitAttackData::ANTIGUARD_INVALID);
            strike.SetStatus(drain?CHitAttackData::STATUS_SLEEP:CHitAttackData::STATUS_FLYAWAY);
            if (drain) strike.SetTroubleParameter(2.f);
            else strike.SetFlyawayParameter(6.f,6.f);
            strike.SetPower(drain?30:10);
            strike.SetShape(CHitAttackData::SHAPE_SPHERE);
            strike.SetSphere(&zone);
            CHitAttackManager::RegistAttack(&strike);
        }
        if (is("DAttack")) volley(SHOTID::ID_SCYTHE,1);
        if (is("E2")) magic(MAGICID::ID_SLABALL,origin);
        if (is("D2") || is("E1")) effect(EFFECTID::ID_WARP_START,feet);
        if (is("D3") || is("E3")) effect(EFFECTID::ID_WARP_OUT,feet);
        break;
    case 88: case 89: case 90:
        if (is(id==88?"A":"C"))
        {
            effect(EFFECTID::ID_SHRD_ELEC,origin);
            for (float side:{-.28f,.28f})
            {
                RwV3d point={origin.x+forward.z*side,origin.y,origin.z-forward.x*side};
                auto h=magic(MAGICID::ID_SHRD_ELBALL,point);
                if (h)
                {
                    CMagicManager::SetScale(h,4.f);
                    CMagicManager::SetSpeed(h,23.f);
                    CMagicManager::SetDamage(h,12);
                }
            }
        }
        if (is("B3")) magic(MAGICID::ID_TENGSWORD,origin);
        if (is("E")) { effect(EFFECTID::ID_SHRD_ELEC,origin); magic(MAGICID::ID_THUNDER,other); }
        if (is("F3")) magic(MAGICID::ID_WINDPRESS,feet);
        break;
    case 91:
        if (is("AA")) { effect(EFFECTID::ID_DRKBALL_START,origin); magic(MAGICID::ID_DRKBALL,origin); }
        if (is("JAttack3")) magic(MAGICID::ID_DRK_PILLAR,feet);
        if (is("F1")) effect(EFFECTID::ID_ROD_FLASH,origin);
        if (is("F2")) magic(MAGICID::ID_ROD_BEAM,origin);
        break;
    }
}
