#include "System/PC/PCLan.hpp"
#include "System/PC/PCOnline.hpp"
#include "Game/Component/GameMain/Training.hpp"
#include "TitleSequence.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/System/2d/GameFont.hpp"
#include "Game/System/2d/MenuSound.hpp"
#include "Game/System/2d/Animation2D.hpp"
#include "Game/System/DataLoader/DataLoader.hpp"
#include "Game/System/Misc/ControllerMisc.hpp"
#include "Game/System/Misc/ScreenFade.hpp"
#include "Game/System/Misc/Gamepad.hpp"
#include "Game/System/Misc/Timeout.hpp"
#include "Game/System/Sound/GameSound.hpp"
#include "Game/System/Text/GameText.hpp"
#include "Game/ProcessList.hpp"
#include "System/Common/Camera.hpp"
#include "System/Common/Configure.hpp"
#include "System/Common/TrainingQA.hpp"
#include "System/Common/ContinueQA.hpp"
#include "System/Common/Controller.hpp"
#include "System/Common/RenderState.hpp"
#include "System/Common/Screen.hpp"
#include "System/Common/System2D.hpp"
#include "System/Common/SystemText.hpp"

#include <cmath>
#ifdef TARGET_PC
#include "RingView.inl"
#include "EditionTitle.inl"
#endif

#ifdef TARGET_WEB
#include "System/Web/WebSpecific.hpp"
#endif /* TARGET_WEB */


/*static*/ CTitleSequence::MENUITEMINFO CTitleSequence::m_aMenuItemInfoTable[] =
{
    { MENUITEMID_GAME_NEW,		GAMETEXT_MENU_NEWGAME,	CTitleSequence::NEXT_SEQUENCE_GAME_NEW,			true,	true,	},
    { MENUITEMID_GAME_CONTINUE,	GAMETEXT_MENU_CONTINUE,	CTitleSequence::NEXT_SEQUENCE_GAME_CONTINUE,	true,	true,	},
    { MENUITEMID_RING, GAMETEXT_MENU_NEWGAME, CTitleSequence::NEXT_SEQUENCE_NONE, false, false },
    { MENUITEMID_LAN, GAMETEXT_MENU_NEWGAME, CTitleSequence::NEXT_SEQUENCE_NONE, false, false },
    { MENUITEMID_OPTIONS,		GAMETEXT_MENU_OPT,		CTitleSequence::NEXT_SEQUENCE_OPTIONS, 			true,	true,	},
    { MENUITEMID_QUIT,			GAMETEXT_MENU_QUIT,		CTitleSequence::NEXT_SEQUENCE_QUIT,				true,	true,	},
    { MENUITEMID_ARCADE,		GAMETEXT_MENU_ARCADE,	CTitleSequence::NEXT_SEQUENCE_ARCADE,			false,	false,	},
};


/*static*/ bool CTitleSequence::m_bMovie = false;


/*static*/ CProcess* CTitleSequence::Instance(void)
{
    return new CTitleSequence;
};


CTitleSequence::CTitleSequence(void)
: CAnim2DSequence("Title")
, m_nextSeq(NEXT_SEQUENCE_QUIT)
, m_phase(PHASE_NONE)
, m_iCurrentSelect(0)
, m_fTimer(0.0f)
, m_dialog(CDialog::COLOR_ERROR, CDialog::STATUS_YES, CController::CONTROLLER_UNLOCKED_ON_VIRTUAL)
{
    ;
};


CTitleSequence::~CTitleSequence(void)
{
    ;
};


bool CTitleSequence::OnAttach(const void* pParam)
{
	m_nextSeq = NEXT_SEQUENCE_QUIT;
    m_ring = Ring::Match{};
    Training::Current() = Training::Session{};
	m_phase = PHASE_NONE;
	m_iCurrentSelect = 0;
	m_fTimer = 0.0f;
	
    SetMenuItem();
    EnableLoadingDisplay(false);
		
	UnlockAllControllers();
	CGameData::Attribute().SetVirtualPad(CController::CONTROLLER_UNLOCKED_ON_VIRTUAL);

#ifdef TMNT2_TRIAL
	CTimeoutProcess::Enable(this, true);
	CTimeoutProcess::Start(this);
#endif /* TMNT2_TRIAL */

    bool bResult = CAnim2DSequence::OnAttach(FPATH("Common/Menu/Title/Title.lpac"));
    CDataLoader::Regist(FPATH("Common/Menu/Title/Title2.lpac"));
	return bResult;
};


void CTitleSequence::OnDetach(void)
{
#ifdef TARGET_PC
    if (m_editionMark) RwTextureDestroy(m_editionMark);
    m_editionMark = nullptr;
#endif
	CGameSound::FadeOut(CGameSound::FADESPEED_NORMAL);
	CAnim2DSequence::OnDetach();
};


void CTitleSequence::OnMove(bool bRet, const void* pReturnValue)
{
	switch (AnimStep())
	{
	case ANIMSTEP_FADEIN:
		{
			if (CScreenFade::IsFading())
				break;
			
			CGameSound::PlayBGM(SDCODE_BGM(0x3020));
			Animation2D().FlashUnlockKeyEnable(true);
		}
		break;

	case ANIMSTEP_DRAW:
		{
			if (bRet)
			{
				SetMenuItem();
				CScreenFade::BlackIn(0.0f);
			};

			switch (m_phase)
			{
			case PHASE_NONE:
                Animation2D().SetCenterAllStrings();
                m_phase = PHASE_START;
                break;

            case PHASE_START:
                CheckPressStart();
				UpdateTimers();
				UpdateDemo();
				break;

			case PHASE_CHOICE:
#ifdef TARGET_PC
                if (m_ring.phase!=Ring::Closed)
                {
                    Ring::Update(m_ring);
                    m_fTimer=0;
                    break;
                }
#endif
                UpdateMenu();
				UpdateTimers();
				UpdateDemo();
				break;

			case PHASE_CHOICE_WARNING:
				UpdateNewGameWarning();
				break;

			default:
				ASSERT(false);
				break;
			};
		}
		break;

	case ANIMSTEP_END:
		{
			if (bRet)
			{
				CConfigure::SetLaunchMode(TYPEDEF::CONFIG_LAUNCH_ARCADE);
                Ret(reinterpret_cast<const void*>(PROCESSTYPES::LABEL_EOL));
			}
			else
			{
				Branch();
			};
		}
        break;

    default:
        break;
    };

    CAnim2DSequence::OnMove(bRet, pReturnValue);
};


namespace
{
    // Draw the two metal stars and the cut ends of the ribbon at display
    // resolution. Keep the star blades square even on a widescreen menu.
    void DrawTitleSelection(float centreX, float centreY, float halfWidth, float unit, float timer)
    {
        RwCamera* camera = CCamera::CameraCurrent();
        if (!camera)
            return;

        const float rhw = 1.0f / RwCameraGetNearClipPlane(camera);
        const float z = RwIm2DGetNearScreenZ();
        // Two four-triangle hexagons and two ten-triangle stars, one batch.
        RwIm2DVertex vertices[(2 * 4 + 2 * 10) * 3];
        int32 count = 0;
        auto point = [&](float x, float y, const RwRGBA& color)
        {
            ASSERT(count < COUNT_OF(vertices));
            RwIm2DVertex& v = vertices[count++];
            RwIm2DVertexSetScreenX(&v, std::floor(centreX + x + 0.5f));
            RwIm2DVertexSetScreenY(&v, std::floor(centreY + y + 0.5f));
            RwIm2DVertexSetScreenZ(&v, z);
            RwIm2DVertexSetRecipCameraZ(&v, rhw);
            RwIm2DVertexSetU(&v, 0.0f, rhw);
            RwIm2DVertexSetV(&v, 0.0f, rhw);
            RwIm2DVertexSetIntRGBA(&v, color.red, color.green, color.blue, color.alpha);
        };
        auto ribbon = [&](float w, float h, const RwRGBA& top, const RwRGBA& mid, const RwRGBA& bottom)
        {
            const float edge = w - h;
            point(-edge, -h, top); point(edge, -h, top); point(-edge, h, bottom);
            point(-edge, h, bottom); point(edge, -h, top); point(edge, h, bottom);
            point(-w, 0, mid); point(-edge, -h, top); point(-edge, h, bottom);
            point(w, 0, mid); point(edge, h, bottom); point(edge, -h, top);
        };
        const RwUInt8 lime = static_cast<RwUInt8>(183.0f - 39.0f * Math::Cos(4.0f * timer));
        ribbon(halfWidth, 14 * unit, {lime, 255, 58, 255}, {96, 238, 49, 255}, {16, 158, 66, 255});
        ribbon(halfWidth - 2 * unit, 12.5f * unit, {18, 83, 49, 255}, {11, 57, 40, 255}, {4, 31, 31, 255});

        const RwRGBA steel = {108, 157, 170, 255};
        const RwRGBA glint = {239, 255, 255, 255};
        const RwRGBA ink = {7, 21, 31, 255};
        for (int side = -1; side <= 1; side += 2)
        {
            const float x = side * (halfWidth - 21 * unit);
            float dx = 9 * unit;
            float dy = -4 * unit;
            for (int blade = 0; blade < 4; ++blade)
            {
                point(x, 0, glint);
                point(x + (dx + dy) / 3, (dy - dx) / 3, glint);
                point(x + dx, dy, glint);
                point(x, 0, steel);
                point(x + dx, dy, glint);
                point(x + (dx - dy) / 3, (dy + dx) / 3, steel);
                const float next = -dy;
                dy = dx;
                dx = next;
            }
            const float r = 2.4f * unit;
            point(x - r, 0, ink); point(x, -r, ink); point(x + r, 0, ink);
            point(x - r, 0, ink); point(x + r, 0, ink); point(x, r, ink);
        }

        CSystem2D::PushRenderState();
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER, 0);
        RENDERSTATE_PUSH(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
        RwIm2DRenderPrimitive(rwPRIMTYPETRILIST, vertices, count);
        RENDERSTATE_POP(rwRENDERSTATESHADEMODE);
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        CSystem2D::PopRenderState();
    }
}


void CTitleSequence::OnDraw(void) const
{
	CAnim2DSequence::OnDraw();

    if (AnimStep() != ANIMSTEP_DRAW)
        return;

#ifdef TARGET_PC
    if (m_phase == PHASE_START && CSystem2D::BeginScene())
    {
        Edition::Draw(m_editionMark);
        CSystem2D::EndScene();
    }
#endif
    if (!((m_phase == PHASE_CHOICE) ||
          (m_phase == PHASE_CHOICE_WARNING)))
        return;

    if (CSystem2D::BeginScene())
    {
        float left = 0.0f, top = 0.0f, width = 0.0f, height = 0.0f;
        Rt2dDeviceGetMetric(&left, &top, &width, &height);
        if (width <= 0.0f || height <= 0.0f || !CScreen::Width() || !CScreen::Height())
        {
            CSystem2D::EndScene();
            return;
        }
#ifdef TARGET_PC
        if (m_ring.phase!=Ring::Closed)
        {
            Ring::Draw(m_ring,left,top,width,height);
            CSystem2D::EndScene();
            return;
        }
        Edition::Draw(m_editionMark);
#endif
        const float sx = CScreen::Width() / width;
        const float sy = CScreen::Height() / height;
        const float unit = Min(sx, sy);
        const float shadowX = Max(1.0f, std::floor(unit + 0.5f)) / sx;
        const float shadowY = Max(1.0f, std::floor(1.5f * unit + 0.5f)) / sy;
        const float oldHeight = CGameFont::GetHeight();

        // Size the bar once for the widest localized choice so navigation
        // never shifts its ends or places a star on top of a long caption.
        const wchar* labels[COUNT_OF(m_aMenuItemInfoTable)] = {};
        float widths[COUNT_OF(m_aMenuItemInfoTable)] = {};
        wchar ringLabel[40]={};
        CGameFont::ConvertToUnicode(ringLabel,Lan::Players()>2 ? "COIN RACE" : Lan::Active() ? "CHALLENGE" : "TRAINING");
        wchar lanLabel[40]={};
        CGameFont::ConvertToUnicode(lanLabel,"MULTIPLAYER");
        float widest = 0.0f;
        for (int32 i = 0; i < COUNT_OF(m_aMenuItemInfoTable); ++i)
        {
            if (!m_aMenuItemInfoTable[i].m_bVisible)
                continue;
            labels[i] = i==MENUITEMID_RING ? ringLabel : i==MENUITEMID_LAN ? lanLabel : CGameText::GetText(m_aMenuItemInfoTable[i].m_textId);
            widths[i] = CGameFont::GetStringWidth(labels[i], 22.0f);
            widest = Max(widest, widths[i]);
        }
        const float fit = widest > width * 0.7f ? width * 0.7f / widest : 1.0f;
        const float halfWidth = 0.5f * widest * fit * sx + 38.0f * unit;
        float y = m_aMenuItemInfoTable[MENUITEMID_LAN].m_bVisible ? 48.f : m_aMenuItemInfoTable[MENUITEMID_RING].m_bVisible ? 62.0f : 82.0f;

        for (int32 i = 0; i < COUNT_OF(m_aMenuItemInfoTable); ++i)
        {
            const MENUITEMINFO* pMenuItemInfo = &m_aMenuItemInfoTable[i];

            if (!pMenuItemInfo->m_bVisible)
                continue;

            const bool selected = (m_iCurrentSelect == i && m_phase == PHASE_CHOICE);
            const float x = left + std::floor((-left - 0.5f * widths[i] * fit) * sx + 0.5f) / sx;
            const float rowY = top + std::floor((y - top) * sy + 0.5f) / sy;
            if (selected)
                DrawTitleSelection(-left * sx, (rowY + 1.0f - top) * sy, halfWidth, unit, m_fTimer);

            CGameFont::SetHeight(22.0f * fit);
            CGameFont::SetRGBA(0, 0, 0, 226);
            CGameFont::Show(labels[i], x + shadowX, rowY + shadowY);
            if (!pMenuItemInfo->m_bEnabled)
                CGameFont::SetRGBA(143, 145, 128, 255);
            else if (selected)
                CGameFont::SetRGBA(249, 255, 220, 255);
            else
                CGameFont::SetRGBA(255, 228, 70, 255);
            CGameFont::Show(labels[i], x, rowY);
            y += 30.0f;
        };

        CGameFont::SetHeight(oldHeight);
        CSystem2D::EndScene();
    };
};


void CTitleSequence::BeginFadeIn(void)
{
    CAnim2DSequence::BeginFadeIn();
#ifdef TARGET_PC
    if (!m_editionMark) m_editionMark = Edition::LoadMark();
#endif
    
#ifdef TMNT2_BUILD_EU
    const wchar* pwszString = CGameText::GetText(GAMETEXT_MENU_START_BTN);
    Animation2D().SetText("TITLE_START", pwszString);

    TYPEDEF::CONFIG_LANG lang = CConfigure::GetLanguage();
    switch (lang)
    {
    case TYPEDEF::CONFIG_LANG_ENGLISH:
        Animation2D().SetTexture("title_012", "konami_w332");
        break;
        
    case TYPEDEF::CONFIG_LANG_GERMAN:
        Animation2D().SetTexture("title_012", "konami_w332_g");
        break;
        
    case TYPEDEF::CONFIG_LANG_FRENCH:
        Animation2D().SetTexture("title_012", "konami_w332_f");
        break;
        
    case TYPEDEF::CONFIG_LANG_SPANISH:
        Animation2D().SetTexture("title_012", "konami_w332_s");
        break;
        
    case TYPEDEF::CONFIG_LANG_ITALIAN:
        Animation2D().SetTexture("title_012", "konami_w332_i");
        break;

    default:
        ASSERT(false);
        break;
    };
#endif /* TMNT2_BUILD_EU */
};


void CTitleSequence::CheckPressStart(void)
{
	if (Animation2D().CheckMessageGetURL("start"))
	{
		CGameSound::FadeOut(CGameSound::FADESPEED_NORMAL);
		Animation2D().FlashUnlockKeyEnable(false);
		m_fTimer = 0.0f;
		m_phase = PHASE_CHOICE;
	};
};


void CTitleSequence::UpdateTimers(void)
{
	m_fTimer += CScreen::TimerStride();
};


void CTitleSequence::OpenNewGameWarning(void)
{
	ASSERT(m_phase != PHASE_CHOICE_WARNING);
	ASSERT(!m_dialog.IsOpen());
	ASSERT(!m_dialog.IsActive());

	m_dialog.SetColor(CDialog::COLOR_ERROR);
    m_dialog.SetStatus(CDialog::STATUS_NO);
    m_dialog.Set(0.0f, 0.0f, CSprite::m_fVirtualScreenW, 180.0f);
    m_dialog.SetText(CSystemText::GetText(SYSTEXT_WARN_NEWGAME),
                     CGameFont::GetHeightScaled() * 2.0f,
                     { 0xFF, 0xFF, 0xFF, 0xFF });
    m_dialog.Open();

    m_fTimer = 0.0f;
	m_phase = PHASE_CHOICE_WARNING;
};


void CTitleSequence::UpdateNewGameWarning(void)
{
	ASSERT(m_phase == PHASE_CHOICE_WARNING);

	if (m_dialog.IsOpen())
		return;

	switch (m_dialog.GetStatus())
	{
	case CDialog::STATUS_YES:
		m_nextSeq = m_aMenuItemInfoTable[m_iCurrentSelect].m_nextseq;		
		BeginFadeOut();
		break;

	case CDialog::STATUS_NO:
		m_phase = PHASE_CHOICE;
		break;

	default:
		ASSERT(false);
		break;
	};
};


void CTitleSequence::UpdateMenu(void)
{
	int32 iController = CGameData::Attribute().GetVirtualPad();
    if (TrainingQA::Enabled())
    {
        auto& run = TrainingQA::State();
        if (run.menu < 0) run.menu = SceneQA::Frame();
        run.selected = m_iCurrentSelect == (CConfigure::CheckArg("lanentryqa") ? MENUITEMID_LAN : MENUITEMID_RING);
        if (!run.selected && CController::GetDigitalTrigger(iController,CController::DIGITAL_OK))
            return;
    }
    if (ContinueQA::Enabled())
    {
        auto& run=ContinueQA::State();
        const int frame=SceneQA::Frame();
        if (run.menu<0)
        {
            run.menu=frame;
            const auto& item=m_aMenuItemInfoTable[MENUITEMID_GAME_CONTINUE];
            run.failed=!item.m_bVisible || !item.m_bEnabled || m_iCurrentSelect!=MENUITEMID_GAME_NEW;
            OUTPUT("[QA] continue menu=%d initial=%d available=%d\n",frame,int(m_iCurrentSelect),int(!run.failed));
        }
        if (run.failed) return;
        if (m_iCurrentSelect==MENUITEMID_GAME_CONTINUE && run.highlighted<0)
        {
            run.highlighted=frame;
            OUTPUT("[QA] continue highlighted=%d item=%d\n",frame,int(m_iCurrentSelect));
        }
        // Never allow a stray confirmation to enter the New Game dialog.
        if ((CController::GetDigitalTrigger(iController,CController::DIGITAL_OK) &&
             m_iCurrentSelect!=MENUITEMID_GAME_CONTINUE) ||
            (frame-run.menu>40 && run.highlighted<0))
        {
            run.failed=true;
            OUTPUT("[QA] continue failed title=%d item=%d\n",frame,int(m_iCurrentSelect));
            return;
        }
    }
	
	if (CController::GetDigitalTrigger(iController, CController::DIGITAL_OK))
	{
		CMenuSound::PlaySE(CMenuSound::SOUND_ID_OK);
		m_fTimer = 0.0f;

#ifdef TARGET_PC
        if (m_iCurrentSelect == MENUITEMID_LAN)
        {
            OUTPUT("[LAN] Multiplayer selected from title\n");
            Lan::Request(42);
            return;
        }
        if (m_iCurrentSelect == MENUITEMID_RING)
        {
            // Keep the original arcade minigame accessible with Shift.
            if (CPCPhysicalController::IsKeyDown(DIK_LSHIFT))
                m_ring.phase=Ring::Select;
            else
            {
                auto& challenge=Training::Current();
                challenge=Training::Session{};
                if (Lan::Players()>2)
                {
                    challenge.seats=int(Lan::Players());
                    challenge.cpu=false;
                }
                challenge.step=Training::Fighter;
                m_nextSeq = NEXT_SEQUENCE_TRAINING;
                BeginFadeOut();
            }
            return;
        }
#endif
        if (m_iCurrentSelect == MENUITEMID_GAME_NEW						&&
			m_aMenuItemInfoTable[MENUITEMID_GAME_CONTINUE].m_bVisible	&&
			m_aMenuItemInfoTable[MENUITEMID_GAME_CONTINUE].m_bEnabled)
		{
			OpenNewGameWarning();
		}
		else
		{
			m_nextSeq = m_aMenuItemInfoTable[m_iCurrentSelect].m_nextseq;
			BeginFadeOut();
		};
	}
	else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_CANCEL))
    {
        if (m_aMenuItemInfoTable[MENUITEMID_QUIT].m_bEnabled)
        {
            CMenuSound::PlaySE(CMenuSound::SOUND_ID_CANCEL);

            int32 iSelect = GetSelectByItemIndex(MENUITEMID_QUIT);
            if (m_iCurrentSelect == iSelect)
            {
                m_nextSeq = NEXT_SEQUENCE_QUIT;
                BeginFadeOut();
            }
            else
            {
                m_iCurrentSelect = iSelect;
            };
        };        
    }
	else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_LUP))
	{
		CMenuSound::PlaySE(CMenuSound::SOUND_ID_SELECT);
		
		m_fTimer = 0.0f;
		
		do
		{
			m_iCurrentSelect = InvClamp(--m_iCurrentSelect, 0, COUNT_OF(m_aMenuItemInfoTable) - 1);
		} while (!m_aMenuItemInfoTable[m_iCurrentSelect].m_bEnabled);
	}
	else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_LDOWN))
	{
		CMenuSound::PlaySE(CMenuSound::SOUND_ID_SELECT);

		m_fTimer = 0.0f;
		
		do
		{
			m_iCurrentSelect = InvClamp(++m_iCurrentSelect, 0, COUNT_OF(m_aMenuItemInfoTable) - 1);
		} while (!m_aMenuItemInfoTable[m_iCurrentSelect].m_bEnabled);
	};
};


void CTitleSequence::UpdateDemo(void)
{
	float fElapsedTimeForDemo = (m_phase == PHASE_START ? 30.0f : 15.0f);
	
	if (m_fTimer > fElapsedTimeForDemo)
	{
		//m_nextSeq = NEXT_SEQUENCE_DEMO;
		//BeginFadeOut();
	};
};


int32 CTitleSequence::GetSelectByItemIndex(int32 iItemIndex) const
{
	for (int32 i = 0; i < COUNT_OF(m_aMenuItemInfoTable); ++i)
	{
		if (m_aMenuItemInfoTable[i].m_iIndex == iItemIndex)
			return i;
	};

	return -1;
};


void CTitleSequence::SetMenuItem(void)
{
#if defined(TARGET_PC)
    m_aMenuItemInfoTable[MENUITEMID_LAN].m_bVisible =
        m_aMenuItemInfoTable[MENUITEMID_LAN].m_bEnabled = CConfigure::CheckArg("lanavailable") && !RemotePlay::Hosting();
    m_aMenuItemInfoTable[MENUITEMID_RING].m_bVisible=true;
    m_aMenuItemInfoTable[MENUITEMID_RING].m_bEnabled=true;
    m_aMenuItemInfoTable[MENUITEMID_QUIT].m_bEnabled = true;
	m_aMenuItemInfoTable[MENUITEMID_QUIT].m_bVisible = true;
#elif defined(TARGET_WEB)
    m_aMenuItemInfoTable[MENUITEMID_QUIT].m_bEnabled = false;
    m_aMenuItemInfoTable[MENUITEMID_QUIT].m_bVisible = false;
    m_aMenuItemInfoTable[MENUITEMID_ARCADE].m_bEnabled = false;
    m_aMenuItemInfoTable[MENUITEMID_ARCADE].m_bVisible = false;
#else
    if (CGameData::Record().Secret().IsUnlockedSecret(SECRETID::ID_HOME_ARCADEGAME))
    {
        m_aMenuItemInfoTable[MENUITEMID_ARCADE].m_bEnabled = true;
        m_aMenuItemInfoTable[MENUITEMID_ARCADE].m_bVisible = true;
    };
#endif

    m_aMenuItemInfoTable[MENUITEMID_GAME_CONTINUE].m_bEnabled = (!CGameData::IsNewGame());
};


void CTitleSequence::Branch(void)
{
	switch (m_nextSeq)
	{
	case NEXT_SEQUENCE_TRAINING:
        Ret();
        break;

    case NEXT_SEQUENCE_GAME_NEW:
		CGameData::OnNewGame();
		Ret();
		break;

	case NEXT_SEQUENCE_GAME_CONTINUE:
        if (ContinueQA::Enabled())
        {
            auto& run=ContinueQA::State();
            run.continued=run.highlighted>=0 && m_iCurrentSelect==MENUITEMID_GAME_CONTINUE;
            if (!run.continued) run.failed=true;
            OUTPUT("[QA] continue selected=%d item=%d frame=%d\n",int(run.continued),int(m_iCurrentSelect),SceneQA::Frame());
        }
		Ret();
		break;

	case NEXT_SEQUENCE_OPTIONS:
		Ret(reinterpret_cast<const void*>(PROCLABEL_SEQ_OPTIONS));
		break;

    case NEXT_SEQUENCE_QUIT:
        Ret(reinterpret_cast<const void*>(PROCESSTYPES::LABEL_EOL));
        break;

    case NEXT_SEQUENCE_ARCADE:
        {
#ifdef TMNT2_BUILD_EU
            Call(PROCLABEL_SEQ_PRE_ARCADE);
#else /* TMNT2_BUILD_EU */
            if (CGameData::Option().Play().IsAutosaveEnabled())
                Call(PROCLABEL_SEQ_SAVELOADAUTO);
            else
                Call(PROCLABEL_SEQ_SAVELOADMENUSAVE);
#endif /* TMNT2_BUILD_EU */
        }
        break;

    case NEXT_SEQUENCE_DEMO:
        {
            if (m_bMovie)
            {
                Ret(reinterpret_cast<const void*>(PROCLABEL_SEQ_MOVIE));
                m_bMovie = false;
            }
            else
            {
                Ret(reinterpret_cast<const void*>(PROCLABEL_SEQ_PLAYDEMO));
                m_bMovie = true;
            };
        }
		break;

	default:
		ASSERT(false);
		break;
	};
};
