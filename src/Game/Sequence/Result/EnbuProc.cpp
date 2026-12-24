#include "EnbuProc.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/Component/Module/BandanaModule.hpp"
#include "Game/System/2d/GameFont.hpp"
#include "Game/System/Text/GameText.hpp"
#include "Game/System/Character/Character.hpp"
#include "Game/System/Model/Model.hpp"
#include "Game/System/Model/ModelManager.hpp"
#include "Game/System/Motion/MotionManager.hpp"
#include "Game/System/Motion/MotionController.hpp"
#include "Game/System/Texture/TextureManager.hpp"
#include "Game/System/Sound/GameSound.hpp"
#include "Game/System/Misc/RenderStateManager.hpp"
#include "System/Common/Sprite.hpp"
#include "System/Common/Screen.hpp"
#include "System/Common/System2D.hpp"
#include "System/Common/RenderState.hpp"


class CEnbuProc_Container
{
private:
    friend CEnbuProc;

    enum RANKVALUE
    {
        RANKVALUE_HIGH = 0,
        RANKVALUE_NORMAL,
        RANKVALUE_LOW,
    };

    struct TESTREQUEST
    {
        bool bActive;
        PLAYERID::VALUE idPlayer;
        GAMETYPES::CLEARRANK rank;
    };

public:
    static void SetTestRequest(PLAYERID::VALUE idPlayer, GAMETYPES::CLEARRANK rank);

    CEnbuProc_Container(void);
    ~CEnbuProc_Container(void);
    void Settings(void);
    void Period(void);
    void Draw2D(void);
    void Draw3D(void);
    void EnbuBgDraw(void);
    void EnbuRankDraw(void);    
    void EnbuAtomicSet(void);
    void EnbuBandanaSet(void);
    const char* GetMvpNameStr(void) const;
    const char* GetBossModelNameStr(void) const;
    const char* GetBossEnbuMotionStr(void) const;
    int32 ComputeBossStageTier(void) const;
    void BuildBossCelebrationSequence(void);
    void UpdateBossCelebrationPose(void);
    const char* GetRankNameStr(void) const;

private:
    static const int32   BOSS_CELEB_MAX = 4;
    static TESTREQUEST   m_testRequest;
    PLAYERID::VALUE      m_idPlayerMvp;
    GAMETYPES::COSTUME   m_costume;
    GAMETYPES::CLEARRANK m_rankMvp;
    GAMETYPES::CLEARRANK m_rankTotal;
    CCharacter*          m_pCharacter;
    CModel*              m_pModel;
    CMotionController*   m_pMotionController;
    CBandanaModule*      m_pBandanaModule;
    RwTexture*           m_apTexture[11];
    CSprite              m_sprite;
    float                m_fTime;
    float                m_afAnimOfsX[3];
    float                m_afAnimCnt[10];
    bool                 m_bFlagEnd;
    bool                 m_bFlagBandana;
    bool                 m_bFlagIdle;
    RANKVALUE            m_rankValue;
    const char*          m_apszBossSteps[BOSS_CELEB_MAX];
    int32                m_nBossStepCount;
    int32                m_nBossStepIdx;
    int32                m_nStageTier;
    float                m_fDanceTime;
    float                m_fCurrentYaw;
};


/*static*/ CEnbuProc_Container::TESTREQUEST
    CEnbuProc_Container::m_testRequest = {};


/*static*/ void
CEnbuProc_Container::SetTestRequest(PLAYERID::VALUE idPlayer,
                                    GAMETYPES::CLEARRANK rank)
{
    m_testRequest.bActive = true;
    m_testRequest.idPlayer = idPlayer;
    m_testRequest.rank = rank;
};


CEnbuProc_Container::CEnbuProc_Container(void)
: m_idPlayerMvp(PLAYERID::ID_MAX)
, m_costume(GAMETYPES::COSTUME_NONE)
, m_rankMvp(GAMETYPES::CLEARRANK_NONE)
, m_rankTotal(GAMETYPES::CLEARRANK_NONE)
, m_pCharacter(nullptr)
, m_pModel(nullptr)
, m_pMotionController(nullptr)
, m_pBandanaModule(nullptr)
, m_fTime(0.0f)
, m_bFlagEnd(false)
, m_bFlagBandana(false)
, m_bFlagIdle(false)
, m_rankValue(RANKVALUE_HIGH)
, m_nBossStepCount(0)
, m_nBossStepIdx(0)
, m_nStageTier(0)
, m_fDanceTime(0.0f)
, m_fCurrentYaw(0.0f)
{
    std::memset(m_apTexture, 0x00, sizeof(m_apTexture));
    std::memset(m_afAnimOfsX, 0x00, sizeof(m_afAnimOfsX));
    std::memset(m_afAnimCnt, 0x00, sizeof(m_afAnimCnt));
    std::memset(m_apszBossSteps, 0x00, sizeof(m_apszBossSteps));

    int32 mvp = CGameData::PlayResult().GetMVP();

    m_idPlayerMvp = CGameData::PlayResult().GetPlayerCharacter(mvp);
	m_rankMvp = CGameData::PlayResult().GetPersonalRank(mvp);
    m_rankTotal = CGameData::PlayResult().GetTotalRank();
    
    int32 chrIndex = CGameData::PlayResult().IndexOfChara(m_idPlayerMvp);
    m_costume = CGameData::PlayParam().CharaInfo(chrIndex).m_Costume;

    if (m_testRequest.bActive)
    {
        m_testRequest.bActive = false;
        m_idPlayerMvp = m_testRequest.idPlayer;
        m_rankMvp = m_testRequest.rank;
        m_rankTotal = m_testRequest.rank;
        m_costume = GAMETYPES::COSTUME_NONE;
    };

    if (m_rankMvp == GAMETYPES::CLEARRANK_E)
        m_rankValue = RANKVALUE_LOW;
    else if (m_rankMvp < GAMETYPES::CLEARRANK_A)
        m_rankValue = RANKVALUE_NORMAL;
    else
        m_rankValue = RANKVALUE_HIGH;
};


CEnbuProc_Container::~CEnbuProc_Container(void)
{
    if (m_pBandanaModule)
    {
        delete m_pBandanaModule;
        m_pBandanaModule = nullptr;
    };

    if (m_pCharacter)
    {
        delete m_pCharacter;
        m_pCharacter = nullptr;
    };

    if (m_pMotionController)
    {
        delete m_pMotionController;
        m_pMotionController = nullptr;
    };

    if (m_pModel)
    {
        CModelManager::DestroyModel(m_pModel);
        m_pModel = nullptr;
    };
};


void CEnbuProc_Container::Settings(void)
{
    const bool bIsCustomBoss = (m_idPlayerMvp >= PLAYERID::ID_HOMELANDER) && (m_idPlayerMvp < PLAYERID::ID_MAX);
    const char* pszModelName = bIsCustomBoss ? GetBossModelNameStr() : GetMvpNameStr();

    m_pModel = CModelManager::CreateModelToon(pszModelName);
    ASSERT(m_pModel);

#if defined(TMNT2_RWDRV_OPENGL)
    m_pModel->SetLightingEnable(true);
#endif /* defined(TMNT2_RWDRV_OPENGL) */
    
    RwV3d vPos = { 0.0f, 0.5f, 0.0f };
    m_pModel->SetPosition(&vPos);
    m_pModel->UpdateFrame();

    m_pMotionController = new CMotionController(m_pModel);

    m_pCharacter = new CCharacter(pszModelName, CCharacter::TYPE_PLAYER);
   
    CBandanaModule::BANDANACOLOR BandanaColor = CBandanaModule::BANDANACOLOR_BLUE;
    RwV3d vBandanaOffset = { 0.0f, 0.15f, 0.05f };
    m_bFlagBandana = true;

    switch (m_idPlayerMvp)
    {
    case PLAYERID::ID_LEO:
        BandanaColor = CBandanaModule::BANDANACOLOR_BLUE;
        break;

    case PLAYERID::ID_RAP:
        BandanaColor = CBandanaModule::BANDANACOLOR_RED;
        break;

    case PLAYERID::ID_MIC:
        BandanaColor = CBandanaModule::BANDANACOLOR_ORANGE;
        break;

    case PLAYERID::ID_DON:
        BandanaColor = CBandanaModule::BANDANACOLOR_PURPLE;
        break;

    case PLAYERID::ID_SLA:
        BandanaColor = CBandanaModule::BANDANACOLOR_SLASHUURGREY;
        vBandanaOffset = { -0.02f, 0.15f, -0.038f };
        break;

    default:
        m_bFlagBandana = false;
        break;
    };

    if (m_costume)
        m_bFlagBandana = false;

    if (m_bFlagBandana)
        m_pBandanaModule = new CBandanaModule(m_pCharacter, m_pModel, 10, &vBandanaOffset, BandanaColor);        

    if (bIsCustomBoss)
    {
        BuildBossCelebrationSequence();

        CMotionManager::SetCurrentMotionSet(pszModelName);
        for (int32 i = 0; i < m_nBossStepCount; ++i)
        {
            bool bDup = false;
            for (int32 j = 0; j < i; ++j)
            {
                if (std::strcmp(m_apszBossSteps[i], m_apszBossSteps[j]) == 0)
                {
                    bDup = true;
                    break;
                };
            };
            if (!bDup)
                m_pMotionController->AddMotion(m_apszBossSteps[i]);
        };

        bool bHasIdle = false;
        for (int32 i = 0; i < m_nBossStepCount; ++i)
        {
            if (std::strcmp(m_apszBossSteps[i], "Idle") == 0)
                bHasIdle = true;
        };
        if (!bHasIdle)
            m_pMotionController->AddMotion("Idle");

        m_nBossStepIdx = 0;
        m_fDanceTime = 0.0f;
        m_fCurrentYaw = 0.0f;
        const char* pszFirstMotion = (m_nBossStepCount > 0) ? m_apszBossSteps[0] : "Idle";
        m_pMotionController->SetCurrentMotion(pszFirstMotion, 0.0f, 0.0f, 0.0f, false);
        m_pMotionController->SetPlaymode(CMotionController::PLAYMODE_ONESHOT);
        m_pMotionController->Play();
    }
    else
    {
        CMotionManager::SetCurrentMotionSet("enbu");
        
        char szBuffer[32];
        szBuffer[0] = '\0';

        std::sprintf(szBuffer, "%s_%s1", GetMvpNameStr(), GetRankNameStr());
        m_pMotionController->AddMotion(szBuffer);

        std::sprintf(szBuffer, "%s_%s2", GetMvpNameStr(), GetRankNameStr());
        m_pMotionController->AddMotion(szBuffer);

        std::sprintf(szBuffer, "%s_%s1", GetMvpNameStr(), GetRankNameStr());
        m_pMotionController->SetCurrentMotion(szBuffer, 0.0f, 0.0f, 0.0f, false);
        m_pMotionController->SetPlaymode(CMotionController::PLAYMODE_ONESHOT);
        m_pMotionController->Play();
    };

    CTextureManager::SetCurrentTextureSet("enbu2d");
    m_apTexture[0] = CTextureManager::GetRwTexture("enbu_bg_common_a");
    m_apTexture[1] = CTextureManager::GetRwTexture("enbu_bg_common_b");
    m_apTexture[4] = CTextureManager::GetRwTexture("rank_e");
    m_apTexture[5] = CTextureManager::GetRwTexture("rank_d");
    m_apTexture[6] = CTextureManager::GetRwTexture("rank_c");
    m_apTexture[7] = CTextureManager::GetRwTexture("rank_b");
    m_apTexture[8] = CTextureManager::GetRwTexture("rank_a");
    m_apTexture[9] = CTextureManager::GetRwTexture("rank_s");
    m_apTexture[10] = CTextureManager::GetRwTexture("rank_ss");

    switch (m_idPlayerMvp)
    {
    case PLAYERID::ID_LEO:
    case PLAYERID::ID_SLA:
    case PLAYERID::ID_USAGI:
        CTextureManager::SetCurrentTextureSet("enbu2d_leo");
        m_apTexture[2] = CTextureManager::GetRwTexture("enbu_bg_leo1");
        m_apTexture[3] = CTextureManager::GetRwTexture("enbu_bg_leo");
        break;

    case PLAYERID::ID_RAP:
    case PLAYERID::ID_CAS:
    case PLAYERID::ID_HUN:
        CTextureManager::SetCurrentTextureSet("enbu2d_rap");
        m_apTexture[2] = CTextureManager::GetRwTexture("enbu_bg_rap1");
        m_apTexture[3] = CTextureManager::GetRwTexture("enbu_bg_rap");
        break;

    case PLAYERID::ID_MIC:
    case PLAYERID::ID_KAR:
    case PLAYERID::ID_ELITE_GUARD:
        CTextureManager::SetCurrentTextureSet("enbu2d_mic");
        m_apTexture[2] = CTextureManager::GetRwTexture("enbu_bg_mic1");
        m_apTexture[3] = CTextureManager::GetRwTexture("enbu_bg_mic");
        break;

    case PLAYERID::ID_DON:
    case PLAYERID::ID_SPL:
    case PLAYERID::ID_HOMELANDER:
        CTextureManager::SetCurrentTextureSet("enbu2d_don");
        m_apTexture[2] = CTextureManager::GetRwTexture("enbu_bg_don1");
        m_apTexture[3] = CTextureManager::GetRwTexture("enbu_bg_don");
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CEnbuProc_Container::Period(void)
{
    float dt = CGameProperty::GetElapsedTime();
    const bool bIsCustomBoss = (m_idPlayerMvp >= PLAYERID::ID_HOMELANDER) && (m_idPlayerMvp < PLAYERID::ID_MAX);

    m_fDanceTime += dt;
    if (bIsCustomBoss)
        UpdateBossCelebrationPose();
    
    m_pMotionController->Update(dt);
    EnbuBandanaSet();
    EnbuAtomicSet();

    if (!m_bFlagIdle)
    {
        if (!bIsCustomBoss && (m_pMotionController->GetCurrentMotionEndTime() < 3.0f) && (m_fTime > 3.0f))
            m_bFlagIdle = true;

		m_fTime += CGameProperty::GetElapsedTime();
    };

    if (!m_bFlagEnd)
    {
        if (m_pMotionController->GetCurrentMotionEndTime() <= m_pMotionController->GetTime())
        {
            if (bIsCustomBoss && ((m_nBossStepIdx + 1) < m_nBossStepCount))
            {
                ++m_nBossStepIdx;
                // Smoothly crossfade into the next progressive celebration step (no abrupt snap).
                m_pMotionController->SetCurrentMotion(m_apszBossSteps[m_nBossStepIdx], 0.0f, 0.0f, 0.18f, true);
                m_pMotionController->SetPlaymode(CMotionController::PLAYMODE_ONESHOT);
                m_pMotionController->Play();
                return;
            };

            m_bFlagEnd = true;
            
            if (bIsCustomBoss || (m_pMotionController->GetCurrentMotionEndTime() > 3.0f))
                m_bFlagIdle = true;
            
            m_pMotionController->Pause();

            if (bIsCustomBoss)
            {
                m_pMotionController->SetCurrentMotion("Idle", 0.0f, 0.0f, 0.20f, false);
                m_pMotionController->SetPlaymode(CMotionController::PLAYMODE_REPEAT);
                m_pMotionController->Play();
            }
            else
            {
                char szBuffer[32];
                szBuffer[0] = '\0';

                std::sprintf(szBuffer, "%s_%s2", GetMvpNameStr(), GetRankNameStr());
                m_pMotionController->SetCurrentMotion(szBuffer, 0.0f, 0.0f, 0.0f, false);
                m_pMotionController->SetPlaymode(CMotionController::PLAYMODE_REPEAT);
                m_pMotionController->Play();
            };

            if (m_rankMvp >= GAMETYPES::CLEARRANK_A)
            {
                switch (m_idPlayerMvp)
                {
                case PLAYERID::ID_LEO:
                    CGameSound::PlaySE(SDCODE_SE(8192));
                    break;

                case PLAYERID::ID_RAP:
                    CGameSound::PlaySE(SDCODE_SE(8193));
                    break;

                case PLAYERID::ID_MIC:
                    CGameSound::PlaySE(SDCODE_SE(8194));
                    break;

                case PLAYERID::ID_DON:
                    CGameSound::PlaySE(SDCODE_SE(8195));
                    break;

                default:
                    break;
                };
            };
        };
    };
};


void CEnbuProc_Container::Draw2D(void)
{
    CRenderStateManager::SetDefault();
    CSystem2D::PushRenderState();

    RENDERSTATE_PUSH(rwRENDERSTATETEXTUREADDRESS,       rwTEXTUREADDRESSCLAMP);
    RENDERSTATE_PUSH(rwRENDERSTATEBORDERCOLOR,          0);
    RENDERSTATE_PUSH(rwRENDERSTATETEXTUREPERSPECTIVE,   true);
    RENDERSTATE_PUSH(rwRENDERSTATETEXTUREFILTER,        rwFILTERLINEAR);
    RENDERSTATE_PUSH(rwRENDERSTATEZTESTENABLE,          true);
    RENDERSTATE_PUSH(rwRENDERSTATESHADEMODE,            rwSHADEMODEGOURAUD);
    RENDERSTATE_PUSH(rwRENDERSTATEVERTEXALPHAENABLE,    true);
    RENDERSTATE_PUSH(rwRENDERSTATEFOGENABLE,            false);
    RENDERSTATE_PUSH(rwRENDERSTATECULLMODE,             rwCULLMODECULLNONE);

    m_sprite.SetZ(RwIm2DGetFarScreenZ());
    EnbuBgDraw();
    
    m_sprite.SetZ(RwIm2DGetNearScreenZ());
    EnbuRankDraw();

    if (m_bFlagIdle)
    {
        const wchar* pwszText = CGameText::GetText(GAMETEXT_RES_RANK_PERF);

        CGameFont::SetHeightScaled(3.0f);
        CGameFont::SetRGBA(255, 180, 0, 255);
        CGameFont::Show(pwszText,
                        -(CGameFont::GetStringWidth(pwszText) * 0.5f),
                        70.0f);
    }
    else
    {
        const wchar* pwszText = CGameText::GetText(GAMETEXT_RES_RANK_MVP);

        CGameFont::SetHeightScaled(2.5f);
        CGameFont::SetRGBA(255, 180, 0, 255);
        CGameFont::Show(pwszText,
                        -(CGameFont::GetStringWidth(pwszText) * 0.5f),
                        40.0f);

        switch (m_idPlayerMvp)
        {
        case PLAYERID::ID_LEO:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_LEO);
            break;

        case PLAYERID::ID_RAP:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_RAP);
            break;

        case PLAYERID::ID_MIC:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_MIC);
            break;
            
        case PLAYERID::ID_DON:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_DON);
            break;

        case PLAYERID::ID_SLA:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_SLA);
            break;

        case PLAYERID::ID_CAS:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_CAS);
            break;

        case PLAYERID::ID_KAR:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_KAR);
            break;

        case PLAYERID::ID_SPL:
            pwszText = CGameText::GetText(GAMETEXT_DB_CHR_SPL);
            break;

        case PLAYERID::ID_HOMELANDER:
            pwszText = L"SHREDDER";
            break;

        case PLAYERID::ID_USAGI:
            pwszText = L"USAGI";
            break;

        case PLAYERID::ID_ELITE_GUARD:
            pwszText = L"ELITE GUARD";
            break;

        case PLAYERID::ID_HUN:
            pwszText = L"HUN";
            break;

        default:
            ASSERT(false);
            break;
        };

        CGameFont::SetHeightScaled(2.5f);
        CGameFont::SetRGBA(PLAYERID::GetColor(m_idPlayerMvp));
        CGameFont::Show(pwszText, -(CGameFont::GetStringWidth(pwszText) * 0.5f), 65.0f);
    };

    CSystem2D::PopRenderState();
};


void CEnbuProc_Container::Draw3D(void)
{
    RENDERSTATE_PUSH(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);

    ASSERT(m_pModel);
    m_pModel->Draw();

    if (m_bFlagBandana)
    {
        ASSERT(m_pBandanaModule);
        m_pBandanaModule->Draw();
    };
};


void CEnbuProc_Container::EnbuBgDraw(void)
{    
    m_sprite.SetTexture(m_apTexture[3]);
    m_sprite.SetRGBA(255, 255, 255, 128);
    m_sprite.Move(0.0f, 0.0f);
    m_sprite.Resize(640.0f, 512.0f);
    m_sprite.Draw();

    RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE, false);
    RENDERSTATE_PUSH(rwRENDERSTATESRCBLEND,     rwBLENDSRCALPHA);
    RENDERSTATE_PUSH(rwRENDERSTATEDESTBLEND,    rwBLENDONE);

    for (int32 i = COUNT_OF(m_afAnimOfsX); i > 0; --i)
    {
        int32 nIndex = i - 1;

        m_sprite.SetTexture(m_apTexture[nIndex]);
        m_sprite.SetRGBA(255, 255, 255, 128);
        m_sprite.Move(m_afAnimOfsX[nIndex], 0.0f);
        m_sprite.Resize(1024.0f, 512.0f);
        m_sprite.Draw();

        m_sprite.SetTexture(m_apTexture[nIndex]);
        m_sprite.SetRGBA(255, 255, 255, 128);
        m_sprite.Move(m_afAnimOfsX[nIndex] - 1024.0f, 0.0f);
        m_sprite.Resize(1024.0f, 512.0f);
        m_sprite.Draw();
    };

    RENDERSTATE_POP(rwRENDERSTATEDESTBLEND);
    RENDERSTATE_POP(rwRENDERSTATESRCBLEND);
    RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);

    float fStep = 0.0f;

    if (m_rankValue == RANKVALUE_LOW)
        fStep = 4.0f;
    else if (m_rankValue == RANKVALUE_NORMAL)
        fStep = 8.0f;
    else
        fStep = 16.0f;

    fStep *= (CScreen::TimerStride() * CScreen::Framerate());

    m_afAnimOfsX[0] += (fStep * 4.0f);
    if (m_afAnimOfsX[0] >= 1024.0f)
        m_afAnimOfsX[0] = 0.0f;

    m_afAnimOfsX[1] += (fStep * 2.0f);
    if (m_afAnimOfsX[1] >= 1024.0f)
        m_afAnimOfsX[1] = 0.0f;

    m_afAnimOfsX[2] += fStep;
    if (m_afAnimOfsX[2] >= 1024.0f)
        m_afAnimOfsX[2] = 0.0f;
};


void CEnbuProc_Container::EnbuRankDraw(void)
{
    if (m_bFlagIdle)
    {
        switch (m_rankTotal)
        {
        case GAMETYPES::CLEARRANK_E:
            {
                const float fDuration = ANIM_DURATION_FRAMES(45);
                
                if (m_afAnimCnt[0] < fDuration)
                {
                    m_afAnimCnt[0] += CScreen::TimerStride();
                    m_afAnimCnt[0] = Clamp(m_afAnimCnt[0], m_afAnimCnt[0], fDuration);
                };

                uint8 uAlphaBasis = Math::LinearTweenAutoRet(0.0f, 255.0f, m_afAnimCnt[0], fDuration);

                m_sprite.SetOffset(0.5f, 0.5f);
                m_sprite.SetTexture(m_apTexture[m_rankTotal + 3]);
                m_sprite.Move(0.0f, 120.0f);
                m_sprite.Resize(128.0f, 64.0f);
                m_sprite.SetRGBA(255, 255, 255, uAlphaBasis);
                m_sprite.Draw();
                
                m_sprite.SetAlpha(255);
            }
            break;

        default:
            {
                for (int32 i = 0; i < COUNT_OF(m_afAnimCnt); ++i)
                {
                    float fDurationFrames = (60.0f - static_cast<float>(i * 2));
                    float fDuration = ANIM_DURATION_FRAMES(fDurationFrames);
                    
                    float fCnt = m_afAnimCnt[i];
                    float fDelta = (fCnt / fDuration);

                    if (m_afAnimCnt[i] < fDuration)
                    {
                        m_afAnimCnt[i] += CScreen::TimerStride();
                        m_afAnimCnt[i] = Clamp(m_afAnimCnt[i], m_afAnimCnt[i], fDuration);
                    };

                    float fSize = fDelta + fDelta + 6.0f;

                    m_sprite.SetOffset(0.5f, 0.5f);
                    m_sprite.SetTexture(m_apTexture[m_rankTotal + 3]);
                    m_sprite.Move(0.0f, 120.0f);
                    m_sprite.SetRGBA(255, 255, 255, static_cast<uint8>(fDelta * 255.0f));
                    m_sprite.Resize(
                        fSize * 128.0f - (fSize * 128.0f - 128.0f) * fDelta,
                        fSize * 64.0f - (fSize * 64.0f - 64.0f) * fDelta
                    );

                    if ((fDelta < 1.0f) && (i != 9))
                    {
                        RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE, false);
                        RENDERSTATE_PUSH(rwRENDERSTATESRCBLEND,     rwBLENDSRCALPHA);
                        RENDERSTATE_PUSH(rwRENDERSTATEDESTBLEND,    rwBLENDONE);
                    };

                    m_sprite.Draw();

                    if ((fDelta < 1.0f) && (i != 9))
                    {
                        RENDERSTATE_POP(rwRENDERSTATEDESTBLEND);
                        RENDERSTATE_POP(rwRENDERSTATESRCBLEND);
                        RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
                    };
                };
            }
            break;
        };
    }
    else
    {
        if (m_rankMvp)
        {
            m_sprite.SetOffset(0.5f, 0.5f);
            m_sprite.SetTexture(m_apTexture[m_rankMvp + 3]);
            m_sprite.Move(0.0f, 120.0f);
            m_sprite.Resize(128.0f, 64.0f);
            m_sprite.SetRGBA(255, 255, 255, 255);
            m_sprite.Draw();
        };
    };
};


void CEnbuProc_Container::EnbuAtomicSet(void)
{
    switch (m_idPlayerMvp)
    {
    case PLAYERID::ID_LEO:
        {
            switch (m_costume)
            {
            case GAMETYPES::COSTUME_SAMURAI:
                {
                    m_pModel->SetPartsDrawEnable(0, true);
                    m_pModel->SetPartsDrawEnable(1, true);
                    m_pModel->SetPartsDrawEnable(2, true);
                    m_pModel->SetPartsDrawEnable(3, true);
                    m_pModel->SetPartsDrawEnable(4, true);
                    m_pModel->SetPartsDrawEnable(5, true);
                    m_pModel->SetPartsDrawEnable(6, false);
                    m_pModel->SetPartsDrawEnable(7, false);
                    m_pModel->SetPartsDrawEnable(8, true);
                    m_pModel->SetPartsDrawEnable(9, true);
                    m_pModel->SetPartsDrawEnable(10, true);
                    m_pModel->SetPartsDrawEnable(11, true);

                    if (m_rankMvp == GAMETYPES::CLEARRANK_E)
                    {
                        m_pModel->SetPartsDrawEnable(6, true);
                        m_pModel->SetPartsDrawEnable(8, false);
                    }
                    else if ((m_rankMvp == GAMETYPES::CLEARRANK_C) && (m_fTime > 1.5f))
                    {
                        m_pModel->SetPartsDrawEnable(0, true);
                        m_pModel->SetPartsDrawEnable(1, true);
                        m_pModel->SetPartsDrawEnable(2, true);
                        m_pModel->SetPartsDrawEnable(3, true);
                        m_pModel->SetPartsDrawEnable(4, true);
                        m_pModel->SetPartsDrawEnable(5, true);
                        m_pModel->SetPartsDrawEnable(6, true);
                        m_pModel->SetPartsDrawEnable(7, true);
                        m_pModel->SetPartsDrawEnable(8, false);
                        m_pModel->SetPartsDrawEnable(9, false);
                        m_pModel->SetPartsDrawEnable(10, true);
                        m_pModel->SetPartsDrawEnable(11, true);
                    }
                    else if ((m_rankMvp == GAMETYPES::CLEARRANK_D) && (m_fTime < 2.75f))
                    {
                        m_pModel->SetPartsDrawEnable(0, true);
                        m_pModel->SetPartsDrawEnable(1, true);
                        m_pModel->SetPartsDrawEnable(2, true);
                        m_pModel->SetPartsDrawEnable(3, true);
                        m_pModel->SetPartsDrawEnable(4, true);
                        m_pModel->SetPartsDrawEnable(5, true);
                        m_pModel->SetPartsDrawEnable(6, true);
                        m_pModel->SetPartsDrawEnable(7, false);
                        m_pModel->SetPartsDrawEnable(8, false);
                        m_pModel->SetPartsDrawEnable(9, true);
                        m_pModel->SetPartsDrawEnable(10, true);
                        m_pModel->SetPartsDrawEnable(11, true);
                    };
                }
                break;

            case GAMETYPES::COSTUME_NEXUS:
                {
                    m_pModel->SetPartsDrawEnable(0, true);
                    m_pModel->SetPartsDrawEnable(1, true);
                    m_pModel->SetPartsDrawEnable(2, true);
                    m_pModel->SetPartsDrawEnable(3, true);

                    if (m_rankMvp == GAMETYPES::CLEARRANK_E)
                        m_pModel->SetPartsDrawEnable(0, false);
                }
                break;

            default:
                {
                    m_pModel->SetPartsDrawEnable(0, true);
                    m_pModel->SetPartsDrawEnable(1, true);
                    m_pModel->SetPartsDrawEnable(2, true);
                    m_pModel->SetPartsDrawEnable(3, true);
                    m_pModel->SetPartsDrawEnable(4, false);
                    m_pModel->SetPartsDrawEnable(5, false);

                    if (m_rankMvp == GAMETYPES::CLEARRANK_E)
                    {
                        m_pModel->SetPartsDrawEnable(2, false);
                        m_pModel->SetPartsDrawEnable(5, true);
                    }
                    else if ((m_rankMvp == GAMETYPES::CLEARRANK_C) && (m_fTime > 1.5f))
                    {
                        m_pModel->SetPartsDrawEnable(0, true);
                        m_pModel->SetPartsDrawEnable(1, false);
                        m_pModel->SetPartsDrawEnable(2, false);
                        m_pModel->SetPartsDrawEnable(3, true);
                        m_pModel->SetPartsDrawEnable(4, true);
                        m_pModel->SetPartsDrawEnable(5, true);
                    }
                    else if ((m_rankMvp == GAMETYPES::CLEARRANK_D) && (m_fTime < 2.75f))
                    {
                        m_pModel->SetPartsDrawEnable(0, true);
                        m_pModel->SetPartsDrawEnable(1, true);
                        m_pModel->SetPartsDrawEnable(2, false);
                        m_pModel->SetPartsDrawEnable(3, true);
                        m_pModel->SetPartsDrawEnable(4, false);
                        m_pModel->SetPartsDrawEnable(5, true);
                    };
                }
                break;
            };
        }
        break;

    case PLAYERID::ID_RAP:
        {
            ;
        }
        break;

    case PLAYERID::ID_MIC:
        {
            ;
        }
        break;

    case PLAYERID::ID_DON:
        {
            ;
        }
        break;

    case PLAYERID::ID_SLA:
        {
            ;
        }
        break;

    case PLAYERID::ID_CAS:
        {
            bool bEnable = false;
            
            for (int32 i = SECRETID::CHALLENGESTART; i < SECRETID::CHALLENGEMAX; ++i)
            {
                if (CGameData::Record().Secret().IsUnlockedSecret(SECRETID::VALUE(i)))
                    bEnable = true;
            };

            m_pModel->SetPartsDrawEnable(3, bEnable);
        }
        break;

    case PLAYERID::ID_KAR:
        {
            m_pModel->SetPartsDrawEnable(2, true);
            m_pModel->SetPartsDrawEnable(3, true);

            if (m_rankMvp == GAMETYPES::CLEARRANK_A)
            {
                m_pModel->SetPartsDrawEnable(2, false);
                m_pModel->SetPartsDrawEnable(3, false);
            }
            else if (m_rankMvp == GAMETYPES::CLEARRANK_S ||
                     m_rankMvp == GAMETYPES::CLEARRANK_SS)
            {
                m_pModel->SetPartsDrawEnable(2, false);
            };
        }
        break;

    case PLAYERID::ID_SPL:
    case PLAYERID::ID_HOMELANDER:
    case PLAYERID::ID_USAGI:
    case PLAYERID::ID_ELITE_GUARD:
    case PLAYERID::ID_HUN:
        {
            ;
        }
        break;

    default:
        ASSERT(false);
        break;
    };
};


void CEnbuProc_Container::EnbuBandanaSet(void)
{
    if (m_bFlagBandana)
    {
        ASSERT(m_pBandanaModule);
        
        RwV3d vBonePos = *m_pModel->GetBonePositionFromID(10);
        RwV3d vWind = { 3.5f, (vBonePos.y - 1.0f), -1.0f };

        if (m_bFlagEnd && (m_rankValue == RANKVALUE_LOW))
            vWind.y = vBonePos.y - 1.5f;

        m_pBandanaModule->SetWind(&vWind);
        m_pBandanaModule->Run();
    };
};


const char* CEnbuProc_Container::GetMvpNameStr(void) const
{
    switch (m_idPlayerMvp)
    {
    case PLAYERID::ID_LEO: return "leo";        
    case PLAYERID::ID_RAP: return "rap";        
    case PLAYERID::ID_MIC: return "mic";        
    case PLAYERID::ID_DON: return "don";        
    case PLAYERID::ID_SLA: return "sls";        
    case PLAYERID::ID_CAS: return "cas";        
    case PLAYERID::ID_KAR: return "kri";        
    case PLAYERID::ID_SPL: return "spl";
    case PLAYERID::ID_HOMELANDER:
    case PLAYERID::ID_USAGI:
    case PLAYERID::ID_ELITE_GUARD:
    case PLAYERID::ID_HUN:
        return "leo";
    default:ASSERT(false); return nullptr;
    };
};


const char* CEnbuProc_Container::GetBossModelNameStr(void) const
{
    switch (m_idPlayerMvp)
    {
    case PLAYERID::ID_HOMELANDER:   return "enemy090";
    case PLAYERID::ID_USAGI:        return "enemy085";
    case PLAYERID::ID_ELITE_GUARD:  return "enemy076";
    case PLAYERID::ID_HUN:          return "enemy083";
    default:                        return "leo";
    };
};


int32 CEnbuProc_Container::ComputeBossStageTier(void) const
{
    const AREAID::VALUE idArea = CGameData::PlayParam().GetArea();

    // Progressive stage tiers:
    //  Tier 0 (Early):        Areas 01..11 (Worlds 0-2, New York opening)
    //  Tier 1 (Intermediate): Areas 12..24 (Worlds 3-4, Space / D'Hoonnib)
    //  Tier 2 (Advanced):     Areas 25..47 (Worlds 5-9, Triceraton / Japan / NY Return)
    //  Tier 3 (Final/Nexus):  Areas 48..58 (Worlds 10-11, Future NY / Kuraiyama) & Battle Nexus
    if ((idArea >= AREAID::ID_AREA48) && (idArea <= AREAID::ID_AREA58))
        return 3;
    if ((idArea >= AREAID::NEXUSSTART) && (idArea < AREAID::NEXUSMAX))
        return 3;
    if ((idArea >= AREAID::ID_AREA25) && (idArea <= AREAID::ID_AREA47))
        return 2;
    if ((idArea >= AREAID::ID_AREA12) && (idArea <= AREAID::ID_AREA24))
        return 1;
    return 0;
};


void CEnbuProc_Container::BuildBossCelebrationSequence(void)
{
    m_nStageTier = ComputeBossStageTier();
    const AREAID::VALUE idArea = CGameData::PlayParam().GetArea();
    const int32 nVariant = (static_cast<int32>(idArea) + static_cast<int32>(m_rankValue)) & 1;

    m_nBossStepCount = 0;

    auto setSteps = [&](const char* s0, const char* s1 = nullptr, const char* s2 = nullptr, const char* s3 = nullptr)
    {
        if (s0) m_apszBossSteps[m_nBossStepCount++] = s0;
        if (s1) m_apszBossSteps[m_nBossStepCount++] = s1;
        if (s2) m_apszBossSteps[m_nBossStepCount++] = s2;
        if (s3) m_apszBossSteps[m_nBossStepCount++] = s3;
    };

    switch (m_idPlayerMvp)
    {
    case PLAYERID::ID_HOMELANDER: // Shredder
        switch (m_nStageTier)
        {
        case 0:  if (nVariant == 0) setSteps("AA");                    else setSteps("C");                      break;
        case 1:  if (nVariant == 0) setSteps("B1", "AA");              else setSteps("C", "E");                 break;
        case 2:  if (nVariant == 0) setSteps("B1", "B2", "E");         else setSteps("AA", "C", "F3");          break;
        default: if (nVariant == 0) setSteps("B1", "B2", "AA", "E");   else setSteps("C", "B3", "F3", "E");     break;
        };
        break;

    case PLAYERID::ID_USAGI: // Miyamoto Usagi
        switch (m_nStageTier)
        {
        case 0:  if (nVariant == 0) setSteps("Counter");                        else setSteps("Kick");                           break;
        case 1:  if (nVariant == 0) setSteps("Counter", "AAA");                 else setSteps("DAttack1", "DAttack3");           break;
        case 2:  if (nVariant == 0) setSteps("Counter", "AAAAA", "DAttack3");   else setSteps("Kick", "AAA", "BB");              break;
        default: if (nVariant == 0) setSteps("DAttack1", "AAAAA", "Counter", "BB"); else setSteps("Kick", "DAttack2", "DAttack3", "BB"); break;
        };
        break;

    case PLAYERID::ID_ELITE_GUARD: // Elite Guard
        switch (m_nStageTier)
        {
        case 0:  if (nVariant == 0) setSteps("A");                      else setSteps("AAB");                    break;
        case 1:  if (nVariant == 0) setSteps("A", "AAC");               else setSteps("B", "AAB");               break;
        case 2:  if (nVariant == 0) setSteps("AAB", "AAA", "AAC");      else setSteps("A", "B", "AAA");          break;
        default: if (nVariant == 0) setSteps("A", "AAA", "B", "AAC");   else setSteps("AAB", "AAA", "A", "B");   break;
        };
        break;

    case PLAYERID::ID_HUN: // Hun
        switch (m_nStageTier)
        {
        case 0:  if (nVariant == 0) setSteps("A");                      else setSteps("C");                      break;
        case 1:  if (nVariant == 0) setSteps("A", "D");                 else setSteps("C", "B");                 break;
        case 2:  if (nVariant == 0) setSteps("A", "C", "D");            else setSteps("D", "B", "C");            break;
        default: if (nVariant == 0) setSteps("A", "D", "C", "B");       else setSteps("Nage1", "D", "B", "C");   break;
        };
        break;

    default:
        setSteps("Idle");
        break;
    };
};


void CEnbuProc_Container::UpdateBossCelebrationPose(void)
{
    if (!m_pModel)
        return;

    // Smooth, coordinated stage-tier presentation sway (no teleportation, no light flashes).
    // Returns smoothly to facing the camera once the choreography finishes.
    float fTargetYaw = 0.0f;
    if (!m_bFlagEnd)
    {
        const float afAmp[4]  = { 0.14f, 0.28f, 0.45f, 0.62f };
        const float afFreq[4] = { 1.4f,  1.8f,  2.2f,  2.6f  };
        const int32 tier = Clamp(m_nStageTier, 0, 3);
        fTargetYaw = Math::Sin(m_fDanceTime * afFreq[tier]) * afAmp[tier];
    };

    const float dt = CGameProperty::GetElapsedTime();
    const float fLerp = Clamp(dt * 6.0f, 0.0f, 1.0f);
    m_fCurrentYaw += (fTargetYaw - m_fCurrentYaw) * fLerp;

    RwV3d vRot = { 0.0f, m_fCurrentYaw, 0.0f };
    m_pModel->SetRotation(&vRot);
    m_pModel->UpdateFrame();
};


const char* CEnbuProc_Container::GetBossEnbuMotionStr(void) const
{
    return (m_nBossStepCount > 0) ? m_apszBossSteps[0] : "Idle";
};


const char* CEnbuProc_Container::GetRankNameStr(void) const
{
    switch (m_rankMvp)
    {
    case GAMETYPES::CLEARRANK_E:  return  "E";
    case GAMETYPES::CLEARRANK_D:  return  "D";
    case GAMETYPES::CLEARRANK_C:  return  "C";
    case GAMETYPES::CLEARRANK_B:  return  "B";
    case GAMETYPES::CLEARRANK_A:  return  "A";
    case GAMETYPES::CLEARRANK_S:  return  "S";
    case GAMETYPES::CLEARRANK_SS: return  "SS";        
    default: ASSERT(false); return nullptr;
    };
};


static CEnbuProc_Container* s_pEnbuProcContainer = nullptr;


static inline CEnbuProc_Container& EnbuProcContainer(void)
{
    ASSERT(s_pEnbuProcContainer);
    return *s_pEnbuProcContainer;
};


/*static*/ void CEnbuProc::Initialize(void)
{
    if (!s_pEnbuProcContainer)
        s_pEnbuProcContainer = new CEnbuProc_Container;
};


/*static*/ void CEnbuProc::Terminate(void)
{
    if (s_pEnbuProcContainer)
    {
        delete s_pEnbuProcContainer;
        s_pEnbuProcContainer = nullptr;
    };
};


/*static*/ void CEnbuProc::Settings(void)
{
    EnbuProcContainer().Settings();
};


/*static*/ void CEnbuProc::Period(void)
{
    EnbuProcContainer().Period();
};


/*static*/ void CEnbuProc::Draw2D(void)
{
    EnbuProcContainer().Draw2D();
};


/*static*/ void CEnbuProc::Draw3D(void)
{
    EnbuProcContainer().Draw3D();
};


/*static*/ PLAYERID::VALUE CEnbuProc::GetEnbuMvp(void)
{
    return EnbuProcContainer().m_idPlayerMvp;
};


/*static*/ GAMETYPES::CLEARRANK CEnbuProc::GetEnbuRank(void)
{
    return EnbuProcContainer().m_rankMvp;
};


/*static*/ GAMETYPES::COSTUME CEnbuProc::GetEnbuCostume(void)
{
    return EnbuProcContainer().m_costume;
};


/*static*/ float CEnbuProc::GetEnbuTime(void)
{
    return EnbuProcContainer().m_fTime;
};


/*static*/ float CEnbuProc::GetEnbuEndTime(void)
{
	return EnbuProcContainer().m_pMotionController->GetCurrentMotionEndTime();
};


/*static*/ bool CEnbuProc::IsEnbuIdle(void)
{
    return EnbuProcContainer().m_bFlagIdle;
};


/*static*/ void CEnbuProc::SetTestRankAndMvp(PLAYERID::VALUE idPlayer,
                                             GAMETYPES::CLEARRANK rank)
{
    CEnbuProc_Container::SetTestRequest(idPlayer, rank);
};