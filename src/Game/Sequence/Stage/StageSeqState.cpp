#include "System/PC/PCLan.hpp"
#include "System/PC/PCOnline.hpp"
#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/ConcretePlayerCharacter/TrainingEntity.hpp"
#include "Game/System/MotionParameter/MotionParameterController.hpp"
#include "Game/Component/GameMain/Training.hpp"
#include "System/Common/TrainingQA.hpp"
#include "Game/Component/Player/ConcretePlayerCharacter/ExpansionCombatSystem.hpp"
#ifdef TARGET_PC
#include "System/PC/PCPhysicalController.hpp"
#include "System/PC/PCPhysicalControllerKey.hpp"
#endif
#include "StageSeqState.hpp"
#include "StageBaseSequence.hpp"

#include "Game/Component/Gauge/GaugeInformation.hpp"
#include "Game/Component/Gauge/GaugeResult.hpp"
#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#include "Game/Component/GameMain/StageInfo.hpp"
#include "Game/Component/GameMain/GameLoader.hpp"
#include "Game/Component/Gimmick/GimmickManager.hpp"
#include "Game/System/DataLoader/DataLoader.hpp"
#include "Game/System/Sound/GameSound.hpp"
#include "Game/System/Map/MapCamera.hpp"
#include "Game/System/Map/WorldMap.hpp"
#include "Game/System/Misc/ScreenFade.hpp"
#include "System/Common/Controller.hpp"


/*static*/ CDummyStageState* CDummyStageState::Instance(void)
{
    static CDummyStageState s_DummyStageStateInstance;
    return &s_DummyStageStateInstance;
};


//
// *********************************************************************************
//


CLoadStageSeqState::CLoadStageSeqState(STAGEID::VALUE idStage)
: m_idStage(idStage)
, m_step(STEP_LOAD_SOUND)
{
    ;
};


void CLoadStageSeqState::OnAttach(CStageBaseSequence* pSeq, const void* pParam)
{
    CGameSound::StageBefore(m_idStage);
    m_step = STEP_LOAD_SOUND;
};


void CLoadStageSeqState::OnDetach(CStageBaseSequence* pSeq)
{
    pSeq->Stage().Start();
};


bool CLoadStageSeqState::OnMove(CStageBaseSequence* pSeq)
{
    switch (m_step)
    {
    case STEP_LOAD_SOUND:
        {
            if (!CGameSound::IsLoadEnd())
                break;

            LoadData();
            m_step = STEP_LOAD_DATA;
        }
        break;
        
    case STEP_LOAD_DATA:
        {
            CDataLoader::Period();
            if (CDataLoader::IsLoadEnd())
                m_step = STEP_END;
        }
        break;

    default:
        break;
    };
    
    return (m_step >= STEP_END);
};


void CLoadStageSeqState::LoadPlayers(void)
{
    int32 nPlayerInfoNum = CGameData::PlayParam().GetCharaInfoNum();
    for (int32 i = 0; i < nPlayerInfoNum; ++i)
    {
        const CGamePlayParam::CHARAINFO& CharaInfo = CGameData::PlayParam().CharaInfo(i);
        CGameLoader::LoadPlayer(CharaInfo.m_CharacterID, CharaInfo.m_Costume);
    };
};


void CLoadStageSeqState::LoadData(void)
{
    LoadStageCommon();

#ifdef TMNT2_BUILD_EU
    CDataLoader::Regist(FPATH_LANG("Language/English/Gauge_EU/Gauge_EU.lpac"));

    switch (CStageInfo::GetMode(m_idStage))
    {
    case GAMETYPES::STAGEMODE_HOME:
        CDataLoader::Regist(FPATH_LANG("Language/English/Home_EU/Home_EU.lpac"));
        break;

    case GAMETYPES::STAGEMODE_RIDE:
        CDataLoader::Regist(FPATH_LANG("Language/English/Ride_EU/Ride_EU.lpac"));
        break;

    default:
        break;
    };
#endif /* TMNT2_BUILD_EU */

    LoadPlayers();
    LoadStage();
};


void CLoadStageSeqState::LoadStageCommon(void)
{
    CGameLoader::LoadStageCommonData(CStageInfo::GetMode(m_idStage));
};


void CLoadStageSeqState::LoadStage(void)
{
    CGameLoader::LoadStage(m_idStage);
};


//
// *********************************************************************************
//


/*static*/ const float CIntroStageSeqState::DISPINFO_SEC = 30.0f;


void CIntroStageSeqState::OnAttach(CStageBaseSequence* pSeq, const void* pParam)
{
    pSeq->Stage().GetMapCamera()->SetCameraMode(CMapCamera::MODE_INTRODUCTION);

    CScreenFade::BlackIn();

    m_step = STEP_INTRO;
    m_fTime = 0.0f;
};


void CIntroStageSeqState::OnDetach(CStageBaseSequence* pSeq)
{
    pSeq->Stage().GetMapCamera()->SetCameraMode(CMapCamera::MODE_AUTOCHANGE);
};


bool CIntroStageSeqState::OnMove(CStageBaseSequence* pSeq)
{
    CMapCamera* pMapCamera = pSeq->Stage().GetMapCamera();
    ASSERT(pMapCamera);
    
    switch (m_step)
    {
    case STEP_INTRO:
        {
            int32 iController = CGameData::Attribute().GetVirtualPad();
            if (CController::GetDigitalTrigger(iController, CController::DIGITAL_OK))
                pMapCamera->Skip();

            if (pMapCamera->IsIntroductionEnd())
            {
                CGaugeInformation::MissionInfoSet(CGameData::PlayParam().GetStage());
                m_step = STEP_DISPINFO;
            };
        }
        break;
        
    case STEP_DISPINFO:
        {
            m_fTime += CGameProperty::GetElapsedTime();

            int32 iController = CGameData::Attribute().GetVirtualPad();
            if (CController::GetDigitalTrigger(iController, CController::DIGITAL_OK))
                m_fTime += DISPINFO_SEC;

            if (m_fTime >= DISPINFO_SEC)
            {
                CScreenFade::BlackOut();
                m_step = STEP_FADEOUT;
            };
        }
        break;
        
    case STEP_FADEOUT:
        {
            if (!CScreenFade::IsFading())
            {
                CGaugeInformation::MissionInfoClr();
                m_step = STEP_END;
            };
        }
        break;

    default:
        break;
    };
    
    return (m_step >= STEP_END);
};


//
// *********************************************************************************
//


static void RefillTrainingFighter(int i)
{
    ExpansionCombat::State(i) = {100.f, 3};
    auto* player = CGameProperty::Player(i);
    if (CStageInfo::IsRideStage(CGameData::PlayParam().GetStage()))
    {
        RwV3d start = { i ? 1.5f : -1.5f, 0.f, 0.f };
        const float floor = CWorldMap::GetMapHeight(&start);
        if (floor != CWorldMap::INVALID_MAP_HEIGHT)
        {
            start.y = floor + 0.02f;
            player->Relocation(&start, i ? -1.57f : 1.57f, false);
        }
    }
    player->AddShurikenNum(player->GetShurikenMax());
}

#ifdef TARGET_PC
#include "TrainingStrikeQA.inl"
#endif

void CPlayStageSeqState::OnAttach(CStageBaseSequence* pSeq, const void* pParam)
{
    pSeq->Stage().AddGauge();
    pSeq->Stage().AddPlayers();
    if (TrainingQA::Coop()) OUTPUT("[OnlineQA] story ready players=%d\n", CGameProperty::GetPlayerNum());
    if (Training::Active())
    {
        for (int i = 0; i < 2; ++i) RefillTrainingFighter(i);
        if (TrainingQA::Entities()) TrainingQA::Replay()=0;
        if (TrainingQA::MapSweep())
        {
            TrainingQA::State().frames = 0;
            TrainingQA::State().captured = false;
        }
        OUTPUT("[Training] ready players=%d\n", CGameProperty::GetPlayerNum());
    }

    CMapCamera* pMapCamera = pSeq->Stage().GetMapCamera();
    ASSERT(pMapCamera);
    
    pMapCamera->SetCameraMode(CMapCamera::MODE_AUTOCHANGE);
    if (CGameProperty::GetPlayerNum() > 1)
        pMapCamera->SetPathMode(CMapCamera::PATHMODE_MULTIPLAYER);
    else
        pMapCamera->SetPathMode(CMapCamera::PATHMODE_SINGLEPLAYER);

    CScreenFade::BlackIn();
    m_fTime = 0.0f;
    m_step = STEP_PLAYING;
};


void CPlayStageSeqState::OnDetach(CStageBaseSequence* pSeq)
{
    ;
};


bool CPlayStageSeqState::OnMove(CStageBaseSequence* pSeq)
{
    switch (m_step)
    {
    case STEP_PLAYING:
        {
            CGameStage& stage = pSeq->Stage();
            if (Lan::Active())
            {
                // Check both simulations regularly. Exclude render and audio state.
                unsigned check = unsigned(CGameProperty::GetPlayerNum());
                auto mix = [&](int v) { check = (check ^ unsigned(v)) * 16777619u; };
                for (int p = 0; p < CGameProperty::GetPlayerNum(); ++p)
                {
                    auto* player = CGameProperty::Player(p);
                    if (!player) continue;
                    RwV3d pos;
                    player->GetPosition(&pos);
                    mix(int(pos.x*100)); mix(int(pos.y*100)); mix(int(pos.z*100));
                    mix(player->GetStatus()); mix(player->GetHP());
                }
                mix(Training::Current().hp[0]); mix(Training::Current().hp[1]);
                Lan::State(check);
                if (TrainingQA::Coop() && (Lan::Frame()==600 || Lan::Frame()==705))
                {
                    // In the isolated QA save, simulate the first area reward.
                    auto& area=CGameData::Record().Area();
                    area.SetAreaCleared(AREAID::ID_AREA01,CAreaRecord::CLEAR_ROOT_A);
                    area.RegistNewArea();
                    Lan::SaveStory();
                }
            }
#ifdef TARGET_PC
            if (Training::Active())
            {
                auto& t = Training::Current();
                const float dt=CGameProperty::GetElapsedTime();
                t.elapsed+=dt;
                if (TrainingQA::Jump() && CGameProperty::GetPlayerNum()==2 && SceneQA::Frame()%4==0)
                {
                    auto* cpu=CGameProperty::Player(1)->GetCurrentCharacter();
                    auto* human=CGameProperty::Player(0)->GetCurrentCharacter();
                    if (human && cpu)
                    {
                        RwV3d player,other;
                        if (SceneQA::Frame()==300 && CConfigure::CheckArg("crateqa") && !t.arena)
                        {
                            // Start the player on the Warehouse crate. Leave the entire
                            // approach and ascent to the ordinary CPU and level collision.
                            auto place=[](CPlayerCharacter* c,float z) {
                                RwV3d p={3.5f,2.f,z};
                                const float floor=CWorldMap::GetMapHeight(&p);
                                if (floor==CWorldMap::INVALID_MAP_HEIGHT) return;
                                p.y=floor+.01f;
                                c->ResetVelocity();
                                c->ResetAcceleration();
                                c->ChangeStatus(PLAYERTYPES::STATUS_IDLE);
                                c->SetPosition(&p);
                            };
                            place(human,-1.85f);
                            place(cpu,2.25f);
                        }
                        human->GetPosition(&player);
                        cpu->GetPosition(&other);
                        OUTPUT("[JumpQA] frame=%d mode=%d p1=%.2f,%.2f,%.2f cpu=%.2f,%.2f,%.2f vy=%.2f motion=%s\n",
                            SceneQA::Frame(),t.behavior,player.x,player.y,player.z,other.x,other.y,other.z,
                            cpu->GetVelocity().y,cpu->GetMotionName());
                    }
                }
                if (TrainingQA::Strikes()) { ExerciseTechniques();break; }
                auto tap=CPCPhysicalController::MenuTrigger;
                if (t.preview)
                {
                    auto* actor=CGameProperty::Player(t.view)->GetCurrentCharacter();
                    auto* clips=actor?actor->GetMotionParameterController():nullptr;
                    const int count=clips?clips->GetMotionNum():0;
                    if (count>0)
                    {
                        t.motionCount=count;
                        if (tap(DIK_F)) t.zoom=Max(.5f,t.zoom-.15f);
                        if (tap(DIK_D)) t.zoom=Min(2.f,t.zoom+.15f);
                        const int delta=tap(DIK_RIGHT)?1:tap(DIK_LEFT)?-1:tap(DIK_DOWN)?5:tap(DIK_UP)?-5:0;
                        if (t.motion<0 || delta)
                        {
                            t.motion=t.motion<0?0:(t.motion+count*5+delta)%count;
                            std::snprintf(t.playingClip,sizeof(t.playingClip),"%s",clips->GetMotionName(t.motion));
                            OUTPUT("[Roster] preview %s %s\n",actor->GetName(),t.playingClip);
                        }
                    }
                }
                else if (!t.gauntlet && !t.Finished())
                {
                    if (t.cpu && tap(DIK_F1)) {t.behavior=(t.behavior+1)%7;t.attackDelay=0;}
                    if (tap(DIK_F2)) t.unlimitedHP=!t.unlimitedHP;
                    if (tap(DIK_NUMPAD8)) t.unlimitedEnergy=!t.unlimitedEnergy;
                    if (tap(DIK_NUMPAD2)) t.showTiming=!t.showTiming;
                    if (tap(DIK_NUMPAD4)) t.showBounds=!t.showBounds;
                    if (tap(DIK_NUMPAD6)) t.tools=!t.tools;
                    for (int i=0;i<2;++i)
                    {
                        t.sinceHit[i]+=dt;
                        if (t.unlimitedEnergy) RefillTrainingFighter(i);
                        if (tap(i?DIK_F4:DIK_F3) && !Lan::Active() && !RemotePlay::Hosting())
                        {
                            CGimmickManager::SetPlayerStartPosition(i,false);
                            t.hp[i]=Training::MaxHP;
                            t.combo[1-i]=t.hits[1-i]=t.lastDamage[1-i]=0;
                            RefillTrainingFighter(i);
                        }
                    }
                }
                if (TrainingQA::Gauntlet() && t.gauntlet && !t.Finished() && t.elapsed>1.1f)
                {
                    OUTPUT("[Roster] challenge wave %d opponent %s\n",t.wave,Training::Name(t.rival));
                    t.ApplyDamage(1,Training::MaxHP);
                }
                if (TrainingQA::Catalog() && !TrainingQA::Gauntlet() && !t.preview && SceneQA::Frame()==263)
                    t.ApplyDamage(1,Training::MaxHP);
                if (t.Finished())
                {
                    if (t.finishTime==0)
                    {
                        for (int i=0;i<2;++i)
                        {
                            auto* c=CGameProperty::Player(i)->GetCurrentCharacter();
                            if (!c) continue;
                            c->ResetVelocity();
                            if (!Training::Entry(t.Pick(i))) c->ChangeStatus(t.hp[i]?PLAYERTYPES::STATUS_IDLE:PLAYERTYPES::STATUS_DOWN_FRONT);
                        }
                        OUTPUT("[Training] victory P%d\n",t.hp[0]?1:2);
                    }
                    t.finishTime+=dt;
                    if (t.gauntlet && t.hp[0] && t.finishTime>=2.8f)
                    {
                        t.advance=true;
                        m_step=STEP_FADEOUT;
                        stage.BeginDemo();
                        break;
                    }
                }
                if (TrainingQA::MapSweep() && TrainingQA::State().frames == 99)
                {
                    for (int p = 0; p < 2; ++p)
                    {
                        RwV3d pos;
                        CGameProperty::Player(p)->GetPosition(&pos);
                        OUTPUT("[Arena] %d P%d pos %.2f %.2f %.2f floor %.2f death %.2f status %d\n",
                               t.arena,p,pos.x,pos.y,pos.z,CWorldMap::GetMapHeight(&pos),
                               CWorldMap::GetCharacterDeathHeight(),CGameProperty::Player(p)->GetStatus());
                    }
                }
                if (stage.CheckPauseMenu() || stage.GetResult() ||
                    (TrainingQA::MapSweep() && TrainingQA::State().captured))
                {
                    m_step = TrainingQA::MapSweep() ? STEP_END : STEP_FADEOUT;
                    stage.BeginDemo();
                }
                else if (!t.preview && (!t.gauntlet || !t.hp[0]) && (tap(DIK_F5) || (t.Finished() && tap(DIK_RETURN))))
                {
                    t.ResetRound();
                    for (int i=0; i<2; ++i)
                    {
                        CGimmickManager::SetPlayerStartPosition(i,false);
                        RefillTrainingFighter(i);
                        auto* c=CGameProperty::Player(i)->GetCurrentCharacter();
                        if (c)
                        {
                            c->ResetVelocity();
                            c->ChangeStatus(PLAYERTYPES::STATUS_IDLE);
                            if (!Training::Entry(t.Pick(i))) c->ChangeMotion("Idle",true);
                        }
                    }
                    OUTPUT("[Training] reset\n");
                }
                break;
            }
#endif

			if (!stage.IsPaused())
			{
				if (stage.CheckPauseMenu())
					stage.StartPause(CGameStage::PAUSETYPE_MENU, nullptr);
			};

            if (stage.GetResult())
            {
                m_fTime = 5.0f;
                m_step = STEP_RESULT;
                stage.BeginDemo();

                switch (stage.GetResult())
                {
                case CGameStage::RESULT_GAMECLEAR:
                    {
                        if (!CGameData::PlayParam().IsLastStage())
                            m_step = STEP_FADEOUT;
                        else
                            CGaugeResult::SetMissionResult(CGaugeResult::RESULTREQ_SUCCESS);
                    }
                    break;
                    
                case CGameStage::RESULT_GAMEOVER:
                    {
                        CGaugeResult::SetMissionResult(CGaugeResult::RESULTREQ_FAIL);
                    }
                    break;
                    
                case CGameStage::RESULT_PLAYERDED:
                    {
                        CGaugeResult::SetMissionResult(CGaugeResult::RESULTREQ_FAIL, stage.GetDeadPlayer());
                    }
                    break;
                    
                case CGameStage::RESULT_RET_TITLE:
                    {
                        m_step = STEP_FADEOUT;
                    }
                    break;
                    
                case CGameStage::RESULT_RET_STAGESEL:
                    {
                        m_step = STEP_FADEOUT;
                    }
                    break;

                default:
                    ASSERT(false);
                    break;
                };
            };
        }
        break;

    case STEP_RESULT:
        {
            if (CGaugeResult::IsMissionResultEnd())
                m_step = STEP_PLAYEND;
        }
        break;
        
    case STEP_PLAYEND:
        {
            m_fTime -= CGameProperty::GetElapsedTime();
            if (!CGameSound::IsVoicePlaying() || m_fTime <= 0.0f)
                m_step = STEP_FADEOUT;
        }
        break;
        
    case STEP_FADEOUT:
        {
            CGameSound::FadeOut(CGameSound::FADESPEED_SLOW);
            CScreenFade::BlackOut(0.5f);
            m_step = STEP_FADEOUT_WAIT;
        }
        break;

    case STEP_FADEOUT_WAIT:
        {
            if (!CScreenFade::IsFading())
                m_step = STEP_END;
        }
        break;

    default:
        break;
    };

    return (m_step >= STEP_END);
};


//
// *********************************************************************************
//


CLoadTestSeqState::CLoadTestSeqState(MAPID::VALUE idMap)
: m_idMap(idMap)
, m_step(0)
, m_idStage(STAGEID::ID_NONE)
{
    ;
};


CLoadTestSeqState::CLoadTestSeqState(STAGEID::VALUE idStage)
: m_idMap(MAPID::ID_NONE)
, m_step(0)
, m_idStage(idStage)
{
    ;
};


void CLoadTestSeqState::OnAttach(CStageBaseSequence* pSeq, const void* pParam)
{
    m_step = 0;
    loadSound();
};


void CLoadTestSeqState::OnDetach(CStageBaseSequence* pSeq)
{
    pSeq->Stage().Start();
};


bool CLoadTestSeqState::OnMove(CStageBaseSequence* pSeq)
{
    switch (m_step)
    {
    case 0:
        {
            if (!CGameSound::IsLoadEnd())
                break;

            loadData();
            ++m_step;
        }
        break;

    case 1:
        {
            CDataLoader::Period();

            if (CDataLoader::IsLoadEnd())
                ++m_step;
        }
        break;

    default:
        break;
    };

    return (m_step >= 2);
};


void CLoadTestSeqState::loadData(void)
{
    if ((m_idMap == MAPID::ID_M06R) ||
        (m_idMap == MAPID::ID_M13R) ||
        (m_idMap == MAPID::ID_M22R) ||
        (m_idMap == MAPID::ID_M32R) ||
        (m_idMap == MAPID::ID_M46R))
    {
        CGameLoader::LoadStageCommonData(GAMETYPES::STAGEMODE_RIDE);
    }
    else
    {
        CGameLoader::LoadStageCommonData(GAMETYPES::STAGEMODE_NORMAL);
    };

    int32 nPlayerInfoNum = CGameData::PlayParam().GetCharaInfoNum();
    for (int32 i = 0; i < nPlayerInfoNum; ++i)
    {
        const CGamePlayParam::CHARAINFO& chrinfo = CGameData::PlayParam().CharaInfo(i);
        CGameLoader::LoadPlayer(chrinfo.m_CharacterID, chrinfo.m_Costume);
    };

    if (m_idMap != MAPID::ID_NONE)
        CGameLoader::LoadMap(m_idMap);
    else
        CGameLoader::LoadStage(m_idStage);
};


void CLoadTestSeqState::loadSound(void)
{
    CGameSound::StageBefore(CGameData::PlayParam().GetStage());
};


//
// *********************************************************************************
//


CPlayTestSeqState::CPlayTestSeqState(bool bEnableGauge)
: m_nPlayerNum(0)
, m_bEnableGauge(bEnableGauge)
{
    ;
};


void CPlayTestSeqState::OnAttach(CStageBaseSequence* pSeq, const void* pParam)
{
    if (m_bEnableGauge)
        pSeq->Stage().AddGauge();

    pSeq->Stage().AddStageObjects();
    pSeq->Stage().GetMapCamera()->SetCameraMode(CMapCamera::MODE_AUTOCHANGE);

    if (CGameProperty::GetPlayerNum() > 1)
        pSeq->Stage().GetMapCamera()->SetPathMode(CMapCamera::PATHMODE_MULTIPLAYER);
    else
        pSeq->Stage().GetMapCamera()->SetPathMode(CMapCamera::PATHMODE_SINGLEPLAYER);

    CScreenFade::BlackIn();
};


void CPlayTestSeqState::OnDetach(CStageBaseSequence* pSeq)
{
    ;
};


bool CPlayTestSeqState::OnMove(CStageBaseSequence* pSeq)
{
    uint32 digital = CController::DIGITAL_SELECT | CController::DIGITAL_START;

    if ((CController::GetDigital(CController::CONTROLLER_LOCKED_ON_VIRTUAL) == digital) ||
        (CController::GetDigital(CController::CONTROLLER_UNLOCKED_ON_VIRTUAL) == digital))
        return true;

    return false;
};


void CPlayTestSeqState::AddPlayer(int32 iPlayerNo)
{
    int32 nPlayerMax = CGameData::PlayParam().GetPlayerNum();
    if (m_nPlayerNum < nPlayerMax)
    {
        const CGamePlayParam::CHARAINFO& chrInfo = CGameData::PlayParam().CharaInfo(m_nPlayerNum);

        CGameProperty::AddPlayerCharacter(chrInfo.m_iPlayerNo, chrInfo.m_CharacterID, chrInfo.m_Costume);

        const CGamePlayParam::PLAYERCONTEXT& playerCtx = CGameData::PlayParam().PlayerContext(chrInfo.m_iPlayerNo);
        CGameProperty::Player(chrInfo.m_iPlayerNo)->LoadContext(playerCtx);

        CGimmickManager::SetPlayerStartPosition(chrInfo.m_iPlayerNo, true);

        ++m_nPlayerNum;
    };
};
