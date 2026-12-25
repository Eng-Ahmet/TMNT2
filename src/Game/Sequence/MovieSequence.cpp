#include "System/PC/PCLan.hpp"
#include "MovieSequence.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/System/Movie/MovieManager.hpp"
#include "Game/System/Movie/MovieDataManager.hpp"
#include "System/Common/Movie.hpp"
#include "System/Common/Controller.hpp"
#include "System/Common/Screen.hpp"


/*static*/ CProcess* CMovieSequence::Instance(void)
{
    return new CMovieSequence;    
};


CMovieSequence::CMovieSequence(void)
: m_pMovie(nullptr)
, m_bOwner(false)
, m_bLoadEndFlag(false)
{
    ;
};


CMovieSequence::~CMovieSequence(void)
{
    ;
};


bool CMovieSequence::OnAttach(const void* pParam)
{
    OUTPUT("%s. MovieID: %" PRImvn "\n", __FUNCTION__, mvname_cast(pParam));
    
    m_bOwner = false;
    m_bLoadEndFlag = false;
#ifdef TARGET_PC
    m_introWait = 0.f;
#endif
    if (Lan::Active()) return true;
    m_pMovie = CMovieManager::GetMovieInstance();

    if (!m_pMovie)
    {
        m_bOwner = true;

        CMovieManager::PreCreateMovieInstance(mvname_cast(pParam));        
        m_pMovie = CMovieManager::GetMovieInstance();
    };

    return true;
};


void CMovieSequence::OnDetach(void)
{
    if (m_bOwner)
    {
        CMovieManager::DeleteMovieInstance();
        m_pMovie = nullptr;        
    };
};


void CMovieSequence::OnMove(bool bRet, const void* pReturnValue)
{
    if (Lan::Active()) { Ret(); return; }
#ifdef TARGET_PC
    // Empty movie volumes in the downloadable data have no frames to decode.
    // Avoid waiting on them, including in Story. Loose files take precedence.
    if (!m_pMovie || (!m_bLoadEndFlag && CMovieDataManager::IsPlaceholder(CMovieManager::GetMovieID())))
    {
        OUTPUT("[Video] Movie unavailable or empty volume, continuing.\n");
        Ret();
        return;
    }
#endif
    if (!m_bLoadEndFlag)
    {
        if (!CMovieManager::IsCreateSuccess())
            return;
        
        CMovieManager::OnCreateSuccess();
        m_bLoadEndFlag = true;
    };

    int32 virtualPad = CGameData::Attribute().GetVirtualPad();
    if (CController::GetDigitalTrigger(virtualPad, CController::DIGITAL_OK) ||
        CController::GetDigitalTrigger(virtualPad, CController::DIGITAL_START))
        Ret();

    if (CMovieManager::IsEnded())
        Ret();

    CMovieManager::Update();
#ifdef TARGET_PC
    // GameMain preloads the opening movie. An incomplete PC archive can
    // leave the decoder waiting forever. Do not time out story cutscenes.
    if (!m_bOwner && m_pMovie)
    {
        if (m_pMovie->FrameObj().bufadr)
            m_introWait = 0.f;
        else if ((m_introWait += CScreen::TimerStride()) >= 5.f)
        {
            OUTPUT("[Video] Opening movie produced no frames for 5s, continuing to title.\n");
            Ret();
        }
    }
#endif
};


void CMovieSequence::OnDraw(void) const
{
    if (!Lan::Active()) CMovieManager::Draw();
};

