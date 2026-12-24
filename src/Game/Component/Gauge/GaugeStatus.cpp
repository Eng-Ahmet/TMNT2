#include "GaugeStatus.hpp"
#include "GaugeManager.hpp"

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GamePlayer.hpp"
#include "Game/Component/GameMain/GameProperty.hpp"
#include "Game/System/Misc/Gamepad.hpp"
#include "Game/System/Texture/TextureManager.hpp"
#include "System/Common/Camera.hpp"
#include "System/Common/RenderState.hpp"
#include "System/Common/Screen.hpp"
#include "System/Common/Sprite.hpp"

#include <cmath>


static inline bool rect_intersect(float r1_x, float r1_y, float r1_w, float r1_h,
                                  float r2_x, float r2_y, float r2_w, float r2_h)
{
    return (r1_x < (r2_x + r2_w)) &&
           (r2_x < (r1_x + r1_w)) &&
           (r1_y < (r2_y + r2_h)) &&
           (r2_y < (r1_y + r1_h));
};


class CGaugeStatus_Container
{
private:
    struct TIMERINFO
    {
        bool  m_bWork;
        int32 m_nNo;
        float m_fValue;
    };

    struct COUNTERINFO
    {
        bool  m_bWork;
        int32 m_nNo;
        int32 m_nValue;
    };

    struct ZAKOINFO
    {
        enum STATE
        {
            STATE_INIT = 0,
            STATE_IDLE,
            STATE_RECOVER,
            STATE_DAMAGE,
        };

        bool   m_bWork;
        int32  m_nNo;
        STATE  m_eState;
        int32  m_nHp;
        int32  m_nHpOld;
        int32  m_nHpMove;
        int32  m_nHpTotal;
        float  m_fAnimCnt;
    };

public:
    CGaugeStatus_Container(void);
    ~CGaugeStatus_Container(void);
    void Period(void);
    void Draw(void);
    void TimerDispEnable(bool bEnable);
    void TimerDispSet(int32 no, float fValue);
    void CounterDispEnable(bool bEnable);
    void CounterDispSet(int32 no, int32 value);
    void ExGaugeDispEnable(CGaugeStatus::EX_GAUGE_TYPE type, bool bEnable);
    void ExGaugeDispInit(CGaugeStatus::EX_GAUGE_TYPE type, int32 value);
    void ExGaugeDispSet(int32 no, CGaugeStatus::EX_GAUGE_TYPE type, int32 value);
    void StatusWakuDisp(void);
    float StatusWakuDispSub(int32 nPlayerNo, float fX, float fY);
    void PlayerMarkerDisp(int32 nPlayerNo);
    float GetMarkerPosY(int32 nPlayerNo) const;
    void TimerDispProc(void);
    void CounterDispProc(void);
    void ExGaugeDispProc(void);
    void ZakoGaugeDisp(int32 nZakoNo, float fX, float fY);
    void NumDraw(int32 nFontNo, float fOfsX, float fOfsY, uint8 uAlpha, const char* pszFormat, ...);
    void SetNumColor(int32 nFontNo, int32 nPlayerNo);

private:
    uint32      m_uGaugeCnt;
    uint32      m_uGaugeStep;
    bool        m_bWakuCheck;
    bool        m_bWakuSayonara;
    bool        m_bGaugeSetting;
    RwV2d       m_aScreenPosBuff[4];
    CSprite     m_aSprite[12];
    RwRGBA      m_digitColor[2];
    float       m_fWakuStartX;
    float       m_fWakuStartY;
    float       m_fCondStartX;
    float       m_fCondStartY;
    TIMERINFO   m_timer;
    COUNTERINFO m_counter;
    ZAKOINFO    m_aZako[CGaugeStatus::EX_GAUGE_ZAKO_NUM];
    CSprite     m_SpriteMarker;
    CSprite     m_SpriteMarkerArr;
};


CGaugeStatus_Container::CGaugeStatus_Container(void)
: m_uGaugeCnt(0)
, m_uGaugeStep(0)
, m_bWakuCheck(false)
, m_bWakuSayonara(false)
, m_bGaugeSetting(false)
, m_fWakuStartX(0.0f)
, m_fWakuStartY(0.0f)
, m_fCondStartX(0.0f)
, m_fCondStartY(0.0f)
, m_timer({})
, m_counter({})
{
    std::memset(m_aScreenPosBuff, 0x00, sizeof(m_aScreenPosBuff));
    std::memset(m_aZako, 0x00, sizeof(m_aZako));
};


CGaugeStatus_Container::~CGaugeStatus_Container(void)
{
    ;
};


void CGaugeStatus_Container::Period(void)
{
    if (m_bGaugeSetting)
    {
        uint32 digitalTrigger = 0;
        digitalTrigger |= IGamepad::GetDigitalTrigger(IGamepad::CONTROLLER_UNLOCKED_ON_VIRTUAL);
        digitalTrigger |= IGamepad::GetDigitalTrigger(IGamepad::CONTROLLER_LOCKED_ON_VIRTUAL);
		
        if (IGamepad::CheckFunction(digitalTrigger, IGamepad::FUNCTION_SWITCH_GAUGE))
            m_bWakuCheck = !m_bWakuCheck;
    }
    else
    {
        m_fCondStartX =  -93.0f;
        m_fCondStartY = -184.0f;
        
        m_fWakuStartX =  270.0f;
        m_fWakuStartY = -200.0f;

        CTextureManager::SetCurrentTextureSet("gg_status");
        m_aSprite[2].SetTexture(CTextureManager::GetRwTexture("gg_chara1_bg_hikari"));
        m_aSprite[3].SetTexture(CTextureManager::GetRwTexture("gg_face"));
        m_aSprite[4].SetTexture(CTextureManager::GetRwTexture("gg_icon_shuriken"));

        m_SpriteMarker.SetTexture(CTextureManager::GetRwTexture("gg_marker"));
        m_SpriteMarkerArr.SetTexture(CTextureManager::GetRwTexture("gg_chara_ya"));

        m_aSprite[6].SetTexture(CTextureManager::GetRwTexture("gg_cond"));
        m_aSprite[8].SetTexture(CTextureManager::GetRwTexture("gg_chara_shuri_num"));
        m_aSprite[9].SetTexture(CTextureManager::GetRwTexture("gg_chara_dame_num"));
        m_aSprite[10].SetTexture(CTextureManager::GetRwTexture("gg_cond_num"));
        
        m_aSprite[11].SetTexture(CTextureManager::GetRwTexture("gg_e3_start_ps2"));
        m_aSprite[11].Move(234.0f, -149.0f);
        m_aSprite[11].Resize(64.0f, 64.0f);

        m_bGaugeSetting = true;
    };
};


void CGaugeStatus_Container::Draw(void)
{
    if (!m_bGaugeSetting)
        return;

    RENDERSTATE_PUSH(rwRENDERSTATETEXTUREADDRESS, rwTEXTUREADDRESSCLAMP);
    RENDERSTATE_PUSH(rwRENDERSTATEBORDERCOLOR, 0);
    RENDERSTATE_PUSH(rwRENDERSTATETEXTUREPERSPECTIVE, true);
    RENDERSTATE_PUSH(rwRENDERSTATETEXTUREFILTER, rwFILTERLINEAR);
    RENDERSTATE_PUSH(rwRENDERSTATEZTESTENABLE, true);
    RENDERSTATE_PUSH(rwRENDERSTATESHADEMODE, rwSHADEMODEGOURAUD);
    RENDERSTATE_PUSH(rwRENDERSTATEVERTEXALPHAENABLE, true);
    RENDERSTATE_PUSH(rwRENDERSTATEFOGENABLE, false);
    RENDERSTATE_PUSH(rwRENDERSTATECULLMODE, rwCULLMODECULLNONE);

    CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ALPHA);

    StatusWakuDisp();
    
    if (m_timer.m_bWork)
        TimerDispProc();

    if (m_counter.m_bWork)
        CounterDispProc();

    ExGaugeDispProc();
};


void CGaugeStatus_Container::TimerDispEnable(bool bEnable)
{
    m_timer.m_bWork = bEnable;
};


void CGaugeStatus_Container::TimerDispSet(int32 no, float fValue)
{
    m_timer.m_nNo = no;
	m_timer.m_fValue = fValue;
};


void CGaugeStatus_Container::CounterDispEnable(bool bEnable)
{
    m_counter.m_bWork = bEnable;
};


void CGaugeStatus_Container::CounterDispSet(int32 no, int32 value)
{
    m_counter.m_nNo = no;
    m_counter.m_nValue = value;
};


void CGaugeStatus_Container::ExGaugeDispEnable(CGaugeStatus::EX_GAUGE_TYPE type, bool bEnable)
{
    m_aZako[type].m_bWork = bEnable;
};


void CGaugeStatus_Container::ExGaugeDispInit(CGaugeStatus::EX_GAUGE_TYPE type, int32 value)
{
    m_aZako[type].m_nHpTotal = value;
};


void CGaugeStatus_Container::ExGaugeDispSet(int32 no, CGaugeStatus::EX_GAUGE_TYPE type, int32 value)
{
    m_aZako[type].m_nNo = no;
    m_aZako[type].m_nHp = value;
};


void CGaugeStatus_Container::StatusWakuDisp(void)
{
    float x = m_fWakuStartX;
    float y = m_fWakuStartY;
    
    int32 nPlayerNum = CGameProperty::GetPlayerNum();
	if (!nPlayerNum)
		return;

    for (int32 i = 0; i < nPlayerNum; ++i)
    {
        if ((CGameData::PlayParam().GetStageMode() != GAMETYPES::STAGEMODE_RIDE) && !m_bWakuCheck)
            x = StatusWakuDispSub(nPlayerNum - i - 1, x, y) - 3.0f;

        PlayerMarkerDisp(nPlayerNum - i - 1);
    };

    m_bWakuSayonara = false;

    float fScrW = static_cast<float>(CScreen::Width());
    float fScrH = static_cast<float>(CScreen::Height());

    for (int32 i = 0; i < CGameProperty::GetPlayerNum(); ++i)
    {
        IGamePlayer* pGamePlayer = CGameProperty::Player(i);
        if (!pGamePlayer->IsAlive())
            continue;

        RwV2d plScrPos = m_aScreenPosBuff[i];
        RwV2d plScrSize = { 16.0f, 18.0f };

        RwV2d rcScrPos = { ((fScrW * 0.5f) + x), 0.0f };
        RwV2d rcScrSize = { (fScrW - rcScrPos.x),
                            ((fScrH * 0.5f) + y + 80.0f) };

        if (rect_intersect(plScrPos.x, plScrPos.y, plScrSize.x, plScrSize.y,
                           rcScrPos.x, rcScrPos.y, rcScrSize.x, rcScrSize.y))
        {
            m_bWakuSayonara = true;
        };
    };
};


namespace
{
    // One untextured batch per player. Coordinates follow the same virtual
    // screen and right anchor as the damage and shuriken digits.
    void DrawPlayerPlate(int32 playerNo, const IGamePlayer& player, float x, float y, float width)
    {
        RwCamera* camera = CCamera::CameraCurrent();
        if (!camera)
            return;

        const float sx = CScreen::Width() / CSprite::m_fVirtualScreenW;
        const float sy = CScreen::Height() / CSprite::m_fVirtualScreenH;
        CSprite::GetRealScreenPos(&x, &y);
        const float rhw = 1.0f / RwCameraGetNearClipPlane(camera);
        const float z = RwIm2DGetNearScreenZ();
        // Five panel quads, four gems (18 triangles each), nine glyph
        // strokes drawn twice for the ink outline and the coloured face.
        RwIm2DVertex vertices[(5 * 2 + 4 * 18 + 9 * 4) * 3];
        int32 count = 0;
        auto point = [&](float u, float v, const RwRGBA& c)
        {
            ASSERT(count < COUNT_OF(vertices));
            RwIm2DVertex& p = vertices[count++];
            RwIm2DVertexSetScreenX(&p, std::floor(x + u * sx + 0.5f));
            RwIm2DVertexSetScreenY(&p, std::floor(y + v * sy + 0.5f));
            RwIm2DVertexSetScreenZ(&p, z);
            RwIm2DVertexSetRecipCameraZ(&p, rhw);
            RwIm2DVertexSetU(&p, 0.0f, rhw);
            RwIm2DVertexSetV(&p, 0.0f, rhw);
            RwIm2DVertexSetIntRGBA(&p, c.red, c.green, c.blue, c.alpha);
        };
        auto band = [&](float l, float t, float r, float b, RwRGBA top, RwRGBA bottom, float cut = 0.0f)
        {
            point(l,t,top); point(r,t,top); point(l+cut,b,bottom);
            point(l+cut,b,bottom); point(r,t,top); point(r,b,bottom);
        };
        auto tint = [](RwRGBA color, int light, int opacity = 255)
        {
            auto channel = [light](int c) -> uint8
            {
                return static_cast<uint8>(c + (light > 0 ? 255 - c : c) * light / 100);
            };
            return RwRGBA{channel(color.red), channel(color.green), channel(color.blue), static_cast<uint8>(opacity)};
        };

        const RwRGBA ink = {6, 5, 16, 255};
        const RwRGBA team = PLAYERID::GetColor(player.GetCurrentCharacterID());
        const float left = 1.0f - width;
        band(left, 2, -1, 21, tint(team,-21,216), tint(team,-62,224));
        band(left, 21, -1, 22, tint(team,39), team);
        band(left, 22, -1, 42, tint(team,-64,210), tint(team,-78,212));
        band(left, 42, -1, 51, tint(team,-78,212), tint(team,-70,220), 9);
        band(left, 2, -1, 3, tint(team,28), team);

        // Start one slot behind the active character, then draw the active
        // icon last and larger. Use the character palette for every roster.
        const int32 size = player.GetCharacterNum();
        int32 active = size - 1;
        while (active > 0 && player.GetCharacterID(active) != player.GetCurrentCharacterID())
            --active;
        const RwV2d rim[] = {{0,-1}, {.86f,-.5f}, {.86f,.5f}, {0,1}, {-.86f,.5f}, {-.86f,-.5f}};
        const int light[] = {39, 20, -8, -24, 0, 29};
        for (int32 slot = 0; slot < size; ++slot)
        {
            const int32 index = (active + size - 1 - slot) % size;
            const RwRGBA base = PLAYERID::GetColor(player.GetCharacterID(index));
            const bool front = (slot == size - 1);
            const float cx = -42.0f - (size - slot) * 8.0f;
            const float cy = front ? 11.0f : 12.0f;
            const float radius = front ? 9.0f : 7.5f;
            for (int edge = 0; edge < 6; ++edge)
            {
                const RwV2d a = rim[edge], b = rim[(edge + 1) % 6];
                const RwRGBA facet = tint(base, light[edge]);
                auto corner = [&](RwV2d p, float r, RwRGBA color)
                {
                    point(cx + p.x * r, cy + p.y * r, color);
                };
                point(cx,cy,ink); corner(a,radius,ink); corner(b,radius,ink);
                point(cx,cy,facet); corner(a,radius-1,facet); corner(b,radius-1,facet);
                point(cx,cy,base); corner(a,radius-2.6f,base); corner(b,radius-2.6f,base);
            }
        }

        // Match the chunky original P1-P4 lettering without scaling the
        // low-resolution atlas. Keep the outline inside the header.
        for (int pass = 0; pass < 2; ++pass)
        {
            const float inset = pass ? 0.0f : 1.0f;
            auto stroke = [&](float l, float t, float r, float b)
            {
                const RwRGBA top = pass ? tint(team, 60 - int(t * 3)) : ink;
                const RwRGBA bottom = pass ? tint(team, 60 - int(b * 3)) : ink;
                band(l-inset, t-inset, r+inset, b+inset*2, top, bottom);
            };
            stroke(-32,4,-28,17);
            stroke(-28,4,-19,7);
            stroke(-22,7,-19,10);
            stroke(-28,10,-19,13);
            switch (playerNo)
            {
            case 0:
                stroke(-10,4,-6,17);
                stroke(-13,5,-10,8);
                break;
            case 1:
                stroke(-15,4,-5,7);
                stroke(-8,7,-5,9);
                stroke(-15,9,-5,12);
                stroke(-15,12,-12,14);
                stroke(-15,14,-5,17);
                break;
            case 2:
                stroke(-15,4,-8,7);
                stroke(-8,4,-5,17);
                stroke(-14,9,-8,12);
                stroke(-15,14,-8,17);
                break;
            case 3:
                stroke(-15,4,-12,12);
                stroke(-12,9,-8,12);
                stroke(-8,4,-5,17);
                break;
            }
        }
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER, 0);
        RwIm2DRenderPrimitive(rwPRIMTYPETRILIST, vertices, count);
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
    }
}


float CGaugeStatus_Container::StatusWakuDispSub(int32 nPlayerNo, float fX, float fY)
{
    IGamePlayer* pGamePlayer = CGameProperty::GetGamePlayer(nPlayerNo);
    static const float widths[] = {70.0f, 82.0f, 99.0f, 112.0f};
    const int32 size = pGamePlayer->GetCharacterNum();
    if (size < 1 || size > COUNT_OF(widths))
    {
        pGamePlayer->Release();
        return fX;
    }
    const float width = widths[size - 1];
    if (!m_bWakuSayonara)
    {
        DrawPlayerPlate(nPlayerNo, *pGamePlayer, fX, fY, width);
        const float fBuffX = fX - 2.0f;
        m_aSprite[4].Move(fBuffX - 29.0f, fY + 43.0f);
        m_aSprite[4].Resize(32.0f, 16.0f);
        m_aSprite[4].Draw();

        SetNumColor(8, nPlayerNo);
        NumDraw(8, fBuffX + 5.0f, fY + 43.0f, 255, "%02d", pGamePlayer->GetShurikenNum());

        SetNumColor(9, nPlayerNo);
        NumDraw(9, fBuffX + 6.0f, fY + 29.0f, 255, "-%04d", pGamePlayer->GetDamage());
    }

    pGamePlayer->Release();
    return fX - width;
}


void CGaugeStatus_Container::PlayerMarkerDisp(int32 nPlayerNo)
{
    if (!CGameData::Option().Display().IsEnabledPlayerMarker())
        return;

    float fMarkerPosY = 1.0f;

    if (CGameData::PlayParam().GetStageMode() == GAMETYPES::STAGEMODE_RIDE)
    {
        fMarkerPosY = GetMarkerPosY(nPlayerNo);

        if ((CGameProperty::Player(nPlayerNo)->GetStatus() == PLAYERTYPES::RIDESTATUS_CRASH_WALL) ||
            (CGameProperty::Player(nPlayerNo)->GetStatus() == PLAYERTYPES::RIDESTATUS_SHIP_CRASH))
            return;
    };
    
    RwV3d vPlayerPos = Math::VECTOR3_ZERO;
    CGameProperty::Player(nPlayerNo)->GetPosition(&vPlayerPos);
    vPlayerPos.y += fMarkerPosY;

    RwMatrix matrix;
    RwMatrixSetIdentity(&matrix);
    CGameProperty::GetCameraViewMatrix(&matrix);

    RwV3d vScreenPos = Math::VECTOR3_ZERO;
    RwV3dTransformPoint(&vScreenPos, &vPlayerPos, &matrix);

    if (vScreenPos.z > 0.0f)
    {
        vScreenPos.x *= (1.0f / vScreenPos.z);
        vScreenPos.y *= (1.0f / vScreenPos.z);
    };

    float screenW = static_cast<float>(CScreen::Width());
    float screenH = static_cast<float>(CScreen::Height());

    vScreenPos.x *= screenW;
    vScreenPos.y *= screenH;
    vScreenPos.z  = RwIm2DGetNearScreenZ();

    enum
    {
        OUTFLAG_RIGHT   = (1 << 0),
        OUTFLAG_LEFT    = (1 << 1),
        OUTFLAG_BOTTOM  = (1 << 2),
        OUTFLAG_TOP     = (1 << 3),
    };

    uint32 outflag = 0;

    if (vScreenPos.x >= screenW)
    {
        vScreenPos.x = (screenW - 16.0f);
        outflag |= OUTFLAG_RIGHT;
    }
    else if (vScreenPos.x <= 0.0f)
    {
        vScreenPos.x = 16.0f;
        outflag |= OUTFLAG_LEFT;
    };

    if (vScreenPos.y >= screenH)
    {
		vScreenPos.y = (screenH - 18.0f);
        outflag |= OUTFLAG_BOTTOM;
    }
    else if (vScreenPos.y <= 0.0f)
    {
		vScreenPos.y = 18.0f;
        outflag |= OUTFLAG_TOP;
    };

    m_aScreenPosBuff[nPlayerNo] = { vScreenPos.x, vScreenPos.y };

    if (outflag)
    {
        for (int32 i = 0; i < nPlayerNo; ++i)
        {
            RwV2d& scrPos = m_aScreenPosBuff[i];

            if (rect_intersect(vScreenPos.x, vScreenPos.y, 32.0f, 18.0f,
                               scrPos.x, scrPos.y, 32.0f, 18.0f))
            {
                if (outflag & OUTFLAG_RIGHT)
                {
                    vScreenPos.x -= 32.0f;
                }
                else if (outflag & OUTFLAG_LEFT)
                {
                    vScreenPos.x += 32.0f;
                }
                else if (outflag & OUTFLAG_BOTTOM)
                {
                    vScreenPos.y -= 18.0f;
                }
                else if (outflag & OUTFLAG_TOP)
                {
                    vScreenPos.y += 18.0f;
                };
            };
        };
    };

    CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ALPHA);

    m_SpriteMarker.SetRGBA(PLAYERID::GetColor(CGameProperty::Player(nPlayerNo)->GetCurrentCharacterID()));
    m_SpriteMarker.SetOffset(0.5f, 0.0f);

    m_SpriteMarker.SetPositionAndSizeRealScreen(vScreenPos.x, vScreenPos.y - 18.0f, 32.0f, 18.0f);
    m_SpriteMarker.SetUV(0.0f,
                         (nPlayerNo * 22.0f) * (1.0f / 128.0f),
                         1.0f,
                         ((nPlayerNo * 22.0f) + 18.0f) * (1.0f / 128.0f));
    m_SpriteMarker.Draw();

    if (outflag)
    {
        float fRotate = Math::ATan2(((screenH * 0.5f) + 16.0f) - ((vScreenPos.y - 18.0f) + 16.0f),
                                    ((screenW * 0.5f) + 16.0f) - (vScreenPos.x - 16.0f));

        fRotate += MATH_PI;

        PLAYERID::VALUE playerId = CGameProperty::Player(nPlayerNo)->GetCurrentCharacterID();
        RwRGBA playerColor = PLAYERID::GetColor(playerId);

        m_SpriteMarkerArr.SetRGBA(playerColor);
        m_SpriteMarkerArr.SetRotate(fRotate);
        m_SpriteMarkerArr.SetPositionAndSizeRealScreen(vScreenPos.x - 8.0f,
                                                       vScreenPos.y - 18.0f + 24.0f,
                                                       16.0f,
                                                       16.0f);
        m_SpriteMarkerArr.SetUV(0.0f, 0.0f, 1.0f, 1.0f);
        m_SpriteMarkerArr.DrawRotate();
    };    
};


float CGaugeStatus_Container::GetMarkerPosY(int32 nPlayerNo) const
{
    if ((CGameData::PlayParam().GetArea() == AREAID::ID_AREA22) ||
        (CGameData::PlayParam().GetArea() == AREAID::ID_AREA32))
        return 0.6f;

    if (CGameProperty::Player(nPlayerNo)->GetCurrentCharacterID() == PLAYERID::ID_SLA)
        return 1.2f;
    
    return 1.7f;
};


void CGaugeStatus_Container::TimerDispProc(void)
{
    CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ADD);

    float x = m_fCondStartX;
    float y = (float(m_timer.m_nNo) * 42.0f) + m_fCondStartY;

    m_aSprite[6].Move(x, y);
    m_aSprite[6].Resize(128.0f, 32.0f);
    m_aSprite[6].SetUV(0.0f, 0.0f, 1.0f, 0.125f);
    m_aSprite[6].Draw();

    x = -30.0f;
    y = (float(m_timer.m_nNo) * 42.0f) - 174.0f;

    NumDraw(10,
            x,
            y,
            128,
            "%02d:%02d:%02d",
            static_cast<int32>(m_timer.m_fValue) / 60,
            static_cast<int32>(m_timer.m_fValue) % 60,
            static_cast<int32>(m_timer.m_fValue * 100.0f) % 100);

    CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ALPHA);
};


void CGaugeStatus_Container::CounterDispProc(void)
{
    CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ADD);

    float x = m_fCondStartX;
    float y = (float(m_counter.m_nNo) * 42.0f) + m_fCondStartY;

    m_aSprite[6].Move(x, y);
    m_aSprite[6].Resize(128.0f, 32.0f);
    m_aSprite[6].SetUV(0.0f, 0.125f, 1.0f, 0.25f);
    m_aSprite[6].Draw();

    x = -30.0f;
    y = (float(m_counter.m_nNo) * 42.0f) - 174.0f;

    NumDraw(10, x, y, 128, "%02d", m_counter.m_nValue);

    CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ALPHA);
};


void CGaugeStatus_Container::ExGaugeDispProc(void)
{   
    for (int32 i = 0; i < COUNT_OF(m_aZako); ++i)
    {
        if (!m_aZako[i].m_bWork)
            continue;

        CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ADD);

        m_aSprite[6].Resize(128.0f, 32.0f);
        m_aSprite[6].SetUV(0.0f,
                           (float(i + 2) * 32.0f) * (1.0f / 256.0f),
                           1.0f,
                           ((float(i + 2) * 32.0f) + 32.0f) * (1.0f / 256.0f));

        if (i == CGaugeStatus::EX_GAUGE_ZAKO_FUGITOID_LIVE)
        {
            float OfsY = (float(m_aZako[i].m_nNo) * 42.0f);
            
            m_aSprite[6].Move(m_fCondStartX, m_fCondStartY + OfsY);
            m_aSprite[6].Draw();

            ZakoGaugeDisp(i, -30.0f, (OfsY - 174.0f));
        }
        else
        {
            float OfsX = (float(i - 1) * 200.0f);
            m_aSprite[6].Move(OfsX - 194.0f, 181.0f);
            m_aSprite[6].Draw();

            ZakoGaugeDisp(i, OfsX - 130.0f, 191.0f);
        };

        CGaugeManager::SetGaugeAlphaMode(CGaugeManager::ALPHAMODE_ALPHA);
    };
};


void CGaugeStatus_Container::ZakoGaugeDisp(int32 nZakoNo, float fX, float fY)
{
    ZAKOINFO* pZakoInfo = &m_aZako[nZakoNo];

    if (pZakoInfo->m_eState)
    {
        if ((pZakoInfo->m_eState == ZAKOINFO::STATE_IDLE) ||
            (pZakoInfo->m_nHp != pZakoInfo->m_nHpOld))
        {
            int32 HpNow = pZakoInfo->m_nHp;
            int32 HpOld = pZakoInfo->m_nHpOld;

            pZakoInfo->m_nHpMove = pZakoInfo->m_nHpOld;
            pZakoInfo->m_nHpOld = pZakoInfo->m_nHp;

            if (HpOld > HpNow)
            {
                pZakoInfo->m_eState = ZAKOINFO::STATE_DAMAGE;
                pZakoInfo->m_fAnimCnt = 0.0f;
            }
            else
            {
                pZakoInfo->m_eState = ZAKOINFO::STATE_RECOVER;
                pZakoInfo->m_fAnimCnt = 0.0f;
            };
        };
    }
    else
    {
        pZakoInfo->m_nHpMove = pZakoInfo->m_nHpTotal;
        pZakoInfo->m_nHpOld = pZakoInfo->m_nHpTotal;
        pZakoInfo->m_eState = ZAKOINFO::STATE_IDLE;
    };

    float fAnimDuration = ANIM_DURATION_FRAMES(4);
    float fAnimStep = (pZakoInfo->m_fAnimCnt / fAnimDuration);
    float hpMove = float(pZakoInfo->m_nHpMove);

    if (pZakoInfo->m_eState == ZAKOINFO::STATE_RECOVER)
    {
        hpMove = (hpMove - ((hpMove - float(pZakoInfo->m_nHpOld)) * fAnimStep));
    }
    else if (pZakoInfo->m_eState == ZAKOINFO::STATE_DAMAGE)
    {
        hpMove = (hpMove + ((float(pZakoInfo->m_nHpOld) - hpMove) * fAnimStep));
    };

    if (pZakoInfo->m_eState > ZAKOINFO::STATE_IDLE)
    {
        if (pZakoInfo->m_fAnimCnt >= fAnimDuration)
        {
            pZakoInfo->m_eState = ZAKOINFO::STATE_IDLE;
        }
        else
        {
            pZakoInfo->m_fAnimCnt += CGameProperty::GetElapsedTime();
            pZakoInfo->m_fAnimCnt = Clamp(pZakoInfo->m_fAnimCnt,
                                          pZakoInfo->m_fAnimCnt,
                                          fAnimDuration);
        };
    };

    const RwRGBA aZakoColor[] =
    {
        { 0x70, 0xFF, 0xFF, 0x80 },
        { 0xB3, 0x28, 0xFF, 0x80 },
        { 0xFF, 0x28, 0x41, 0x80 },
        { 0x28, 0xB0, 0xFF, 0x80 },
    };

    static_assert(COUNT_OF(aZakoColor) == COUNT_OF(m_aZako), "update me");

    float fHeight = 13.0f;
    if (nZakoNo)
        fHeight = 7.0f;

    RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER, 0);
    
    m_aSprite[0].SetOffset(1.0f, 0.0f);
    m_aSprite[0].SetUV((140.0f - ((140.0f / float(pZakoInfo->m_nHpTotal)) * hpMove)) * (1.0f / 140.0f),
                        0.0f,
                        1.0f,
                        1.0f);
    m_aSprite[0].Resize((140.0f / float(pZakoInfo->m_nHpTotal)) * hpMove,
                         fHeight);
    m_aSprite[0].Move(fX, fY);
    m_aSprite[0].SetRGBA(aZakoColor[nZakoNo]);
    m_aSprite[0].Draw();
};


void CGaugeStatus_Container::NumDraw(int32 nFontNo, float fOfsX, float fOfsY, uint8 uAlpha, const char* pszFormat, ...)
{
    char szBuffer[256];
    szBuffer[0] = '\0';

    va_list vl;
    va_start(vl, pszFormat);
    std::vsprintf(szBuffer, pszFormat, vl);
    va_end(vl);

    int32 numDelimiters = 0;
    int32 len = static_cast<int32>(std::strlen(szBuffer));

    float rasterW = 0.0f;
    float digitW = 0.0f;
    float digitH = 0.0f;
    float startPosX = 0.0f;
    float startPosY = 0.0f;
    float spriteW = 0.0f;
    float spriteH = 0.0f;
    float stepX = 0.0f;

    switch (nFontNo)
    {
    case 8:
        {
            m_aSprite[8].SetOffset(1.0f, 0.0f);
            digitW = 12.0f;
            digitH = 14.0f;
            spriteW = 8.5f;
            spriteH = 12.0f;
            rasterW = 256.0f;
            stepX = 10.0f;
            startPosY = fOfsY - 6.0f;
            startPosX = fOfsX - 5.0f - (len - 1) * 10.0f;
        }
        break;

    case 9:
        {
            m_aSprite[9].SetOffset(1.0f, 0.0f);
            digitW = 16.0f;
            digitH = 20.5f;
            spriteW = 11.0f;
            spriteH = 12.0f;
            rasterW = 256.0f;
            stepX = 13.0f;
            startPosY = fOfsY - 6.0f;
            startPosX = fOfsX - 6.0f - (len - 1) * 13.0f;
        }
        break;

    case 10:
        {
            m_aSprite[10].SetOffset(1.0f, 0.0f);
            digitW = 20.0f;
            digitH = 24.0f;
            spriteW = 20.0f;
            spriteH = 32.0f;
            rasterW = 512.0f;
            stepX = 20.0f;
            startPosY = fOfsY - 6.0f;

            for (int32 i = 0; i < len; ++i)
            {
                if (szBuffer[i] == ':')
                    ++numDelimiters;
            };

            startPosX = (fOfsX - (float(len - 1) * 20.0f)) + (numDelimiters * 8.0f);
        }
        break;

    default:
        ASSERT(false);
        break;
    };

    float posX = 0.0f;
    float posY = 0.0f;
    float u_start = 0.0f;
    float u_end = 0.0f;
    float u_factor = (1.0f / rasterW);
    int32 i = 0;
    
    while (szBuffer[i])
    {
        char ch = szBuffer[i];

        if ((ch == '\n') ||
            (ch == '\r'))
        {
            posX = 0.0f;
            ++i;
            posY += spriteH;
        }
        else if (nFontNo == 10)
        {
            if (ch == ':')
            {
                stepX = 16.0f;
                posX -= 4.0f;
            }
            else
            {
                stepX = 20.0f;
            };
        }
        else if ((ch == '-') && (nFontNo == 9))
        {
            szBuffer[i] = ':';
        };

        float t = ((szBuffer[i] - '0') * digitH);
        u_end = (digitW + t) * u_factor;
        u_start = u_factor * t;

        m_aSprite[nFontNo].SetAlpha(uAlpha);
        m_aSprite[nFontNo].Resize(spriteW, spriteH);
        m_aSprite[nFontNo].SetUV(u_start, 0.0f, u_end, 1.0f);
        // Advance is smaller than the atlas cell. Keep a gutter even for solid HD glyphs.
        if (nFontNo==8 || nFontNo==9)
        {
            CSprite& glyph=m_aSprite[nFontNo];
            glyph.SetRGBA(8,6,16,uAlpha);
            glyph.Move(posX+startPosX+0.75f,posY+startPosY+1.f);
            glyph.Draw();
            glyph.SetRGBA(m_digitColor[nFontNo-8]);
            glyph.SetAlpha(uAlpha);
        }
        m_aSprite[nFontNo].Move(posX + startPosX, posY + startPosY);
        m_aSprite[nFontNo].Draw();

        posX += stepX;
        ++i;
    };
};


void CGaugeStatus_Container::SetNumColor(int32 nFontNo, int32 nPlayerNo)
{
    int32 nColorNo = 0;

    switch (nFontNo)
    {
    case 8:
        {
            if (CGameProperty::Player(nPlayerNo)->GetShurikenNum() > 0)
                nColorNo = 1;
            else
                nColorNo = 2;
        }
        break;

    case 9:
        {
            int32 nWorstDamage = 0;
            
            if (CGameProperty::GetPlayerNum() > 1)
            {
                int32 nWorstPlayer = 0;

                for (int32 i = 0; i < CGameProperty::GetPlayerNum(); ++i)
                {
                    IGamePlayer* pGamePlayer = CGameProperty::Player(i);
                    if (!pGamePlayer->IsAlive())
                        continue;

                    int32 nDamage = pGamePlayer->GetDamage();
                    if (nDamage)
                    {
                        if (nDamage == nWorstDamage)
                            break;

                        if (nWorstDamage <= nDamage)
                        {
                            nWorstPlayer = i;
                            nWorstDamage = nDamage;
                        };
                    };
                };

                if (nWorstDamage && (nPlayerNo == nWorstPlayer))
                    nColorNo = 3;
            };
        }
        break;

    default:
        break;
    };

    static const RwRGBA s_aColor[] =
    {
        { 0xFF, 0xFF, 0xFF, 0xFF },
        { 0xC2, 0xE0, 0xED, 0xFF },
        { 0xFF, 0x5A, 0x00, 0xFF },
        { 0xFF, 0x5A, 0x00, 0xFF },
    };

    if (nFontNo==8 || nFontNo==9) m_digitColor[nFontNo-8]=s_aColor[nColorNo];
    m_aSprite[nFontNo].SetRGBA(s_aColor[nColorNo]);
};


static CGaugeStatus_Container* s_pGaugeStatusContainer = nullptr;


static CGaugeStatus_Container& GaugeStatusContainer(void)
{
    ASSERT(s_pGaugeStatusContainer);
    return *s_pGaugeStatusContainer;
};


/*static*/ void CGaugeStatus::Initialize(void)
{
    if (!s_pGaugeStatusContainer)
        s_pGaugeStatusContainer = new CGaugeStatus_Container;
};


/*static*/ void CGaugeStatus::Termiante(void)
{
    if (s_pGaugeStatusContainer)
    {
        delete s_pGaugeStatusContainer;
        s_pGaugeStatusContainer = nullptr;
    };
};


/*static*/ void CGaugeStatus::Period(void)
{
    GaugeStatusContainer().Period();
};


/*static*/ void CGaugeStatus::Draw(void)
{
    GaugeStatusContainer().Draw();
};


/*static*/ void CGaugeStatus::TimerDispEnable(bool bEnable)
{
    GaugeStatusContainer().TimerDispEnable(bEnable);
};


/*static*/ void CGaugeStatus::TimerDispSet(int32 no, float fValue)
{
    GaugeStatusContainer().TimerDispSet(no, fValue);
};


/*static*/ void CGaugeStatus::CounterDispEnable(bool bEnable)
{
    GaugeStatusContainer().CounterDispEnable(bEnable);
};


/*static*/ void CGaugeStatus::CounterDispSet(int32 no, int32 value)
{
    GaugeStatusContainer().CounterDispSet(no, value);
};


/*static*/ void CGaugeStatus::ExGaugeDispEnable(EX_GAUGE_TYPE type, bool bEnable)
{
    GaugeStatusContainer().ExGaugeDispEnable(type, bEnable);
};


/*static*/ void CGaugeStatus::ExGaugeDispInit(EX_GAUGE_TYPE type, int32 value)
{
    GaugeStatusContainer().ExGaugeDispInit(type, value);
};


/*static*/ void CGaugeStatus::ExGaugeDispSet(int32 no, EX_GAUGE_TYPE type, int32 value)
{
    GaugeStatusContainer().ExGaugeDispSet(no, type, value);
};
