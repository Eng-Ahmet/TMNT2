#include "AreaPlaySequence.hpp"
#include "Game/Component/GameMain/TrainingProgress.hpp"
#include "Game/Component/GameMain/TrainingArtwork.hpp"
#include "Game/System/2d/GameFont.hpp"
#include "System/Common/Sprite.hpp"
#include "System/Common/System2D.hpp"

static unsigned EarnedForms()
{
    unsigned mask=0;
    static_assert(96-70<32,"Increase the boss mask");
    for (int id=70;id<=96;++id)
        if (Training::Earned(Training::FindEnemy(id))) mask|=1u<<(id-70);
    return mask;
}
#include "System/PC/PCLan.hpp"
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
#include "System/Common/EnemyQA.hpp"
#endif

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/StageInfo.hpp"
#include "Game/Component/GameMain/AreaInfo.hpp"
#include "Game/System/Misc/ScreenFade.hpp"
#include "Game/System/Misc/Timeout.hpp"
#include "Game/ProcessList.hpp"


/*static*/ CProcess* CAreaPlaySequence::Instance(void)
{
    return new CAreaPlaySequence;
};


CAreaPlaySequence::CAreaPlaySequence(void)
: m_idLastStage(STAGEID::ID_NONE)
, m_step(STEP_NONE)
, m_substep(0)
#ifdef _DEBUG
, m_bSkipAllMovies(false)
#endif /* _DEBUG */
{
    ;
};


CAreaPlaySequence::~CAreaPlaySequence(void)
{
    ;
};


bool CAreaPlaySequence::OnAttach(const void* pParam)
{
    m_idLastStage = STAGEID::ID_NONE;
    changeStep(STEP_STAGESTART);
    
#ifdef TMNT2_TRIAL
    CTimeoutProcess::Enable(this, true);
    CTimeoutProcess::Start(this);
#endif /* TMNT2_TRIAL */
    
    m_priorForms=EarnedForms();
    m_awardCount=0;
    CGameData::OnBeginArea();

#ifdef _DEBUG
	m_bSkipAllMovies = (pParam != nullptr);
#endif /* _DEBUG */

    return true;
};


void CAreaPlaySequence::OnDetach(void)
{
    if (m_portraits) RwTextureDestroy(m_portraits);
    m_portraits=nullptr;
};


void CAreaPlaySequence::OnMove(bool bRet, const void* pReturnValue)
{
    switch (m_step)
    {
    case STEP_STAGESTART:
        {
            if (!m_substep)
            {
                STAGEID::VALUE idStage = CGameData::PlayParam().GetStage();

                if (CStageInfo::IsPlayMovieOfStageIn(idStage))
                    callMovieSequence(CStageInfo::GetStageInMovieID(idStage));

                ++m_substep;
            }
            else
            {
                changeStep(STEP_STAGERUN);
                CScreenFade::BlackOut(0.0f);
            };
        }
        break;

    case STEP_STAGERUN:
        {
            if (!m_substep)
            {
                m_idLastStage = CGameData::PlayParam().GetStage();
                callStageSequence(m_idLastStage);
                ++m_substep;
            }
            else
            {
                if (CGameData::PlayParam().GetAreaPlaymode() == CGamePlayParam::AREAPLAYMODE_ONE_STAGE)
                {
                    changeStep(STEP_STAGEEND);
                }
                else
                {
                    CGamePlayResult::AREARESULT result = CGameData::PlayResult().GetAreaResult();
					if (result == CGamePlayResult::AREARESULT_EXIT)
					{
						changeStep(STEP_EOL);
					}
					else if (result != CGamePlayResult::AREARESULT_GAMEOVER)
					{
						changeStep(STEP_STAGEEND);
					}
					else if (CStageInfo::GetMode(m_idLastStage) == GAMETYPES::STAGEMODE_NEXUS)
					{
						changeStep(STEP_RESULT);
					}
					else
					{
						changeStep(STEP_EOL);
					};
                };
            };
        }
        break;

    case STEP_STAGEEND:
        {
            if (m_substep)
            {
                CScreenFade::BlackOut(0.0f);

                CGamePlayParam::AREAPLAYMODE playmode = CGameData::PlayParam().GetAreaPlaymode();
                if (playmode == CGamePlayParam::AREAPLAYMODE_ONE_STAGE)
                {
                    CGameData::PlayResult().SetAreaResult(CGamePlayResult::AREARESULT_GAMECLEAR);
                    changeStep(STEP_EOL);
                }
                else
                {
                    if (CGameData::PlayParam().NextStage())
                    {
                        changeStep(STEP_STAGESTART);
                    }
                    else
                    {
                        CGameData::PlayResult().SetAreaResult(CGamePlayResult::AREARESULT_GAMECLEAR);
#ifdef TMNT2_TRIAL
                        changeStep(STEP_EOL);
#else /* TMNT2_TRIAL */
                        changeStep(STEP_RESULT);
#endif /* TMNT2_TRIAL */
                    };
                };
            }
            else
            {
                STAGEID::VALUE idStage = CGameData::PlayParam().GetStage();

                if (CStageInfo::IsPlayMovieOfStageOut(idStage))
                    callMovieSequence(CStageInfo::GetStageOutMovieID(idStage));

                ++m_substep;
            };
        }
        break;

    case STEP_RESULT:
        {
            if (m_substep)
            {
                CGameData::OnPostResult();
                const unsigned awards=EarnedForms() & ~m_priorForms;
                for (int id=70;id<=96 && m_awardCount<4;++id)
                    if (awards & (1u<<(id-70))) m_awards[m_awardCount++]=Training::FindEnemy(id);
                if (m_awardCount)
                {
                    m_portraits=Training::Portraits();
                    OUTPUT("[Roster] awarded %d campaign forms, first %s\n",m_awardCount,Training::Name(m_awards[0]));
                    CScreenFade::BlackIn(0.f);
                    changeStep(STEP_CHAMPION);
                }
                else changeStep(STEP_ENBU);
            }
            else
            {
                initResultType();
                CGameData::OnPreResult();
                callResultSequence();
                ++m_substep;
            };
        }
        break;

    case STEP_CHAMPION:
        if (++m_substep>=150)
        {
            if (m_portraits) RwTextureDestroy(m_portraits);
            m_portraits=nullptr;
            m_awardCount=0;
            CScreenFade::BlackOut(0.f);
            changeStep(STEP_ENBU);
        }
        break;

    case STEP_ENBU:
        {
            if (m_substep)
            {
                changeStep(STEP_UNLOCK);
            }
            else
            {
                callEnbuSequence();
                ++m_substep;
            };
        }
        break;

    case STEP_UNLOCK:
        {
            if (m_substep)
            {
                changeStep(STEP_AREAMOVIEOUT);
            }
            else
            {
                if (!CGameData::PlayResult().IsScenarioEnding())
                    callUnlockSequence();

                ++m_substep;
            };
        }
        break;

    case STEP_AREAMOVIEOUT:
        {
            if (m_substep)
            {
                CScreenFade::BlackOut(0.0f);
                changeStep(STEP_AUTOSAVE);
            }
            else
            {
                AREAID::VALUE idArea = CGameData::PlayParam().GetArea();

                if (CAreaInfo::IsPlayMovieOfAreaOut(idArea))
                    callMovieSequence(CAreaInfo::GetAreaOutMovieID(idArea));

                ++m_substep;
            };
        }
        break;

    case STEP_AUTOSAVE:
        {
            if (m_substep)
            {
                changeStep(STEP_EOL);
            }
            else
            {
                if (Lan::Active())
                {
                    if (CGameData::PlayResult().GetAreaResult()==CGamePlayResult::AREARESULT_GAMECLEAR)
                        Lan::SaveStory();
                }
                else if (!CGameData::PlayResult().IsEnding())
                {
                    if (CGameData::Option().Play().IsAutosaveEnabled())
                        Call(PROCLABEL_SEQ_SAVELOADAUTO);
                };

                ++m_substep;
            };
        }
        break;

    case STEP_EOL:
        Ret();
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CAreaPlaySequence::OnDraw(void) const
{
    if (m_step!=STEP_CHAMPION || !m_awardCount || !CGameFont::IsOpen() || !CSystem2D::BeginScene()) return;
    CSprite::PushRenderStates();
    const float old=CGameFont::GetHeight();
    auto label=[](const char* line,float x,float y,float h,float maxWidth)
    {
        float w=CGameFont::GetStringWidth(line,h);
        if (w>maxWidth) { h*=maxWidth/w;w=maxWidth; }
        CGameFont::SetHeight(h);
        CGameFont::Show(line,x-w*.5f,y);
    };
    CGameFont::SetRGBA(255,215,56,255);
    label(m_awardCount>1?"CHAMPIONS UNLOCKED":"CHAMPION UNLOCKED",0,-142,27,520);
    CGameFont::SetRGBA(255,255,255,255);
    const float spacing=Min(207.f,574.f/m_awardCount);
    for (int i=0;i<m_awardCount;++i)
    {
        const float x=(i-(m_awardCount-1)*.5f)*spacing;
        if (m_portraits)
        {
            const int tile=m_awards[i]-Training::FighterCount;
            const float u=float((tile%10)*384),v=float((tile/10)*448);
            CSprite card;
            card.SetOffset(.5f,.5f);
            card.SetTexture(m_portraits);
            card.SetUV((u+1)/3840,(v+1)/3584,(u+383)/3840,(v+447)/3584);
            card.SetRGBA(255,255,255,255);
            const float width=Min(182.f,spacing-6)*Min(1.f,.7f+.015f*m_substep);
            card.Move(x,-15);
            card.Resize(width,width*448/384);
            card.Draw();
        }
        label(Training::Name(m_awards[i]),x,117,18,spacing-10);
    }
    label("TRAINING    /    S    CHAMPIONS",0,160,14,442);
    CGameFont::SetHeight(old);
    CSprite::PopRenderStates();
    CSystem2D::EndScene();
};


void CAreaPlaySequence::changeStep(STEP step)
{
    m_step = step;
    m_substep = 0;
};


void CAreaPlaySequence::initResultType(void)
{
    switch (CStageInfo::GetMode(m_idLastStage))
    {
    case GAMETYPES::STAGEMODE_NORMAL:
        CGameData::PlayResult().SetResultType(GAMETYPES::RESULTTYPE_NORMAL);
        break;

    case GAMETYPES::STAGEMODE_NEXUS:
        CGameData::PlayResult().SetResultType(GAMETYPES::RESULTTYPE_NEXUS);
        break;

    case GAMETYPES::STAGEMODE_RIDE:
        CGameData::PlayResult().SetResultType(GAMETYPES::RESULTTYPE_RIDE);
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CAreaPlaySequence::callStageSequence(STAGEID::VALUE idStage)
{
    switch (CStageInfo::GetMode(m_idLastStage))
    {
    case GAMETYPES::STAGEMODE_NORMAL:
        Call(PROCLABEL_SEQ_NORMALSTAGE);
        break;

    case GAMETYPES::STAGEMODE_RIDE:
        Call(PROCLABEL_SEQ_RIDESTAGE);
        break;

    case GAMETYPES::STAGEMODE_NEXUS:
        Call(PROCLABEL_SEQ_NEXUSSTAGE);
        break;

    case GAMETYPES::STAGEMODE_PLAYDEMO:
        Call(PROCLABEL_SEQ_PLAYDEMO);
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CAreaPlaySequence::callResultSequence(void)
{
    switch (CStageInfo::GetMode(m_idLastStage))
    {
    case GAMETYPES::STAGEMODE_NORMAL:
    case GAMETYPES::STAGEMODE_NEXUS:
    case GAMETYPES::STAGEMODE_RIDE:
        Call(PROCLABEL_SEQ_RESULT);
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CAreaPlaySequence::callEnbuSequence(void)
{
    switch (CStageInfo::GetMode(m_idLastStage))
    {
    case GAMETYPES::STAGEMODE_NORMAL:
	case GAMETYPES::STAGEMODE_RIDE:
        Call(PROCLABEL_SEQ_ENBU);
        break;

    default:
        break;
    };
};


void CAreaPlaySequence::callUnlockSequence(void)
{
    Call(PROCLABEL_SEQ_UNLOCK);
};


void CAreaPlaySequence::callMovieSequence(MVNAME mvname)
{
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
    if (EnemyQA::Selected())
        return;
#endif
#ifdef _DEBUG
    if (m_bSkipAllMovies)
        return;
#endif /* _DEBUG */
    
#if defined(TMNT2_FEATURE_MOVIE)
    CScreenFade::BlackIn(0.0f);
    Call(PROCLABEL_SEQ_MOVIE, reinterpret_cast<const void*>(mvname));
#endif /* defined(TMNT2_FEATURE_MOVIE) */
};

