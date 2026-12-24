#include "RideStageSeqState.hpp"
#include "RideStageSequence.hpp"
#include "RideCamera.hpp"
#include "RideStage.hpp"
#include "RidePlayer.hpp"
#include "RideGamePlayer.hpp"
#include "CoinRace.hpp"
#include "Game/Component/GameMain/Training.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "System/PC/PCLan.hpp"
#include "System/Common/TrainingQA.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameLoader.hpp"
#include "Game/Component/GameMain/GameStage.hpp"
#include "Game/System/Sound/GameSound.hpp"
#include "Game/System/Misc/ScreenFade.hpp"


CLoadRideStageSeqState::CLoadRideStageSeqState(STAGEID::VALUE idStage)
: CLoadStageSeqState(idStage)
{
    ;
};


void CLoadRideStageSeqState::LoadPlayers(void)
{
    int32 nPlayerInfoNum = CGameData::PlayParam().GetCharaInfoNum();
    for (int32 i = 0; i < nPlayerInfoNum; ++i)
    {
        const CGamePlayParam::CHARAINFO& CharaInfo = CGameData::PlayParam().CharaInfo(i);
        CGameLoader::LoadRidePlayer(CharaInfo.m_CharacterID, CharaInfo.m_Costume);
    };
};


//
// *********************************************************************************
//


void CPlayRideStageSeqState::OnAttach(CStageBaseSequence* pSeq, const void* pParam)
{
    m_pRideCamera = new CRideCamera;

    pSeq->Stage().SetCameraUpdater(m_pRideCamera);

    pSeq->Stage().AddGauge();
    pSeq->Stage().AddStageObjects();
    pSeq->Stage().AddPlayers();

    CScreenFade::BlackIn();
    
    m_step = STEP_PLAY;

    CRideStage::OnLoaded();
    auto& race=CoinRace::Current();
    race=CoinRace::Board{};
    race.count=CGameProperty::GetPlayerNum();
    OUTPUT("[Race] started players=%d challenge=%d ship=%d\n",race.count,int(Training::Current().step==Training::Racing),int(CRideStage::m_bSpace));
};


void CPlayRideStageSeqState::OnDetach(CStageBaseSequence* pSeq)
{
    pSeq->Stage().SetCameraUpdater(nullptr);

    if (m_pRideCamera)
    {
        delete m_pRideCamera;
        m_pRideCamera = nullptr;
    };
};


bool CPlayRideStageSeqState::OnMove(CStageBaseSequence* pSeq)
{
	CGameStage& stage = pSeq->Stage();

    auto& race=CoinRace::Current();
    const bool challenge=Training::Current().step==Training::Racing;
    if (!stage.IsPaused() && !race.finish)
        CRideStage::Period();
    if (m_step==STEP_PLAY && !race.finish)
    {
        ++race.frames;
        unsigned check=unsigned(race.count);
        for (int i=0;i<race.count;++i)
        {
            auto* player=CGameProperty::Player(i);
            auto* rider=static_cast<CRidePlayer*>(player->GetPlayer());
            const int gold=rider->GetScore(RIDETYPES::SCOREKIND_GOLD);
            const int silver=rider->GetScore(RIDETYPES::SCOREKIND_SILVER);
            race.coins[i]=gold+silver;
            if (Lan::Active())
            {
                RwV3d pos={};
                player->GetPosition(&pos);
                for (int value : {gold,silver,int(pos.x*100),int(pos.y*100),int(pos.z*100)})
                    check=(check^unsigned(value))*16777619u;
            }
        }
        if (Lan::Active()) Lan::State(check);
        if (challenge && TrainingQA::Enabled() && race.frames==550 && !TrainingQA::FullRace())
            stage.NotifyGameClear(CGamePlayResult::CLEARSUB_A);
    }

    switch (m_step)
    {
    case STEP_PLAY:
        {            
            if (race.finish)
            {
                if (++race.finish>=240) m_step=STEP_PLAYEND;
                break;
            }
            if (stage.CheckPauseMenu())
            {
                if (challenge) {m_step=STEP_PLAYEND; break;}
                stage.StartPause(CGameStage::PAUSETYPE_MENU);
            }
            if (stage.GetResult())
            {
                CRideStage::UpdateResultData();
                if (challenge && stage.GetResult()==CGameStage::RESULT_GAMECLEAR)
                {
                    race.finish=1;
                    stage.BeginDemo();
                    OUTPUT("[Race] finish coins=%d,%d,%d,%d winner=%d\n",race.coins[0],race.coins[1],
                        race.coins[2],race.coins[3],race.Tie()?0:race.Best()+1);
                }
                else m_step=STEP_PLAYEND;
            }
        }
        break;

    case STEP_PLAYEND:
        {
            CGameSound::FadeOut(CGameSound::FADESPEED_SLOW);
            CScreenFade::BlackOut();
            m_step = STEP_FADEIN;
        }
        break;

    case STEP_FADEIN:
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