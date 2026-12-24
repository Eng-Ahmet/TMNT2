#include "CharacterSelectSequence.hpp"
#include "ShredderPortraitData.hpp"
#include "PortraitFrame.hpp"
#include "CustomCharSelectData.hpp"
#include "rtpng.h"
#include "System/Common/SceneQA.hpp"
#include "System/Common/ContinueQA.hpp"
#include <vector>
#include <cstdio>
#include "Game/System/Texture/DetailFilter.hpp"
#include "SelectionArt.inl"

namespace
{
    // These vertical bounds belong only to the reference captures.
    // The full-resolution display uses PortraitFrame instead.
    struct Card { const char* file; int w,h,top,bottom; };
    const Card cards[] = {
        { "../assets/portraits/shredder.png", 756,1344,222,1158 },
        { "../assets/portraits/usagi.png", 864,1152,28,1152 },
        { "../assets/portraits/elite_guard.png", 864,1152,48,1152 },
        { "../assets/portraits/hun.png", 756,1344,236,1344 }
    };
    static_assert(COUNT_OF(cards)==CUSTOM_PORTRAIT_COUNT, "Check selection order");

    bool OriginalCards()
    {
        static const bool original=CConfigure::CheckArg("originalskins");
        return original;
    }

    // The four replacement PNGs include an opaque background. Only feather
    // pixels reachable from the outside of a row or above the top silhouette.
    // Black line work and armour enclosed by the subject keep their alpha.
    void MaskPortrait(RwImage* image,const Card& card,int index)
    {
        const bool blueBackground=index==3;
        const auto background=[blueBackground](const RwRGBA& p) {
            return blueBackground ? (p.blue-p.red>12 && p.green-p.red>8) :
                                    (p.red<=20 && p.green<=20 && p.blue<=20);
        };
        auto* pixels=RwImageGetPixels(image);
        const int stride=RwImageGetStride(image);
        std::vector<int> top(card.w,card.h),bottom(card.w,card.h);
        for (int y=0;y<card.top;++y)
        {
            auto* row=reinterpret_cast<RwRGBA*>(pixels+y*stride);
            for(int x=0;x<card.w;++x) row[x].alpha=0;
        }
        for (int y=card.top;y<card.h;++y)
        {
            auto* row=reinterpret_cast<RwRGBA*>(pixels+y*stride);
            for (int x=0;x<card.w;++x)
                if (top[x]==card.h && !background(row[x]))
                    top[x]=y;
        }
        // The cape straddles a black gap open to the bottom of Shredder's
        // source. Trace only the exterior there, never enclosed armor shadows.
        if (index==0)
        {
            for (int x=0;x<card.w;++x)
            {
                int y=card.h-1;
                while (y>=card.h*2/3)
                {
                    const auto& p=reinterpret_cast<RwRGBA*>(pixels+y*stride)[x];
                    if (p.red>8 || p.green>8 || p.blue>8) break;
                    --y;
                }
                bottom[x]=y;
            }
        }
        for (int y=card.top;y<card.h;++y)
        {
            auto* row=reinterpret_cast<RwRGBA*>(pixels+y*stride);
            int left=0,right=card.w-1;
            while (left<=right && background(row[left])) ++left;
            while (right>=left && background(row[right])) --right;
            if (left>right)
            {
                for(int x=0;x<card.w;++x) row[x].alpha=0;
                continue;
            }
            for (int x=0;x<card.w;++x)
            {
                // Preserve an outline margin. Feather only the lower edge and
                // canvas sides where an arm meets the boundary of the source.
                const int edge=Min(Min(x-left,right-x),Min(y-top[x],bottom[x]-y));
                const int mask=Clamp(edge+10,0,6);
                const int fade=Clamp(2*Min(x,card.w-1-x),0,44);
                row[x].alpha=RwUInt8(int(row[x].alpha)*mask*fade/(6*44));
            }
        }
    }
    RwTexture* ReadCard(int index)
    {
        const Card& card=cards[index];
        auto* file=std::fopen(card.file,"rb");
        if (!file) return nullptr;
        std::fclose(file);
        RwImage* image=RtPNGImageRead(card.file);
        if (!image) return nullptr;
        RwRaster* raster=nullptr;
        if (RwImageGetWidth(image)==card.w && RwImageGetHeight(image)==card.h)
            raster=RwRasterCreate(card.w,card.h,32,rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
        if (raster && RwImageGetDepth(image)==32 && !OriginalCards())
            MaskPortrait(image,card,index);
        else if (raster && RwImageGetDepth(image)==32)
        {
            for (int y=card.top;y<card.bottom;++y)
            {
                auto* row=reinterpret_cast<RwRGBA*>(RwImageGetPixels(image)+y*RwImageGetStride(image));
                for (int x=0;x<card.w;++x)
                {
                    const int dx=x<card.w-1-x ? x : card.w-1-x;
                    const int dy=y-card.top<card.bottom-1-y ? y-card.top : card.bottom-1-y;
                    const int edge=dx<dy ? dx : dy;
                    if (edge<54) row[x].alpha=RwUInt8(int(row[x].alpha)*edge/54);
                }
            }
        }
        RwTexture* texture=nullptr;
        if (raster && RwRasterSetFromImage(raster,image))
            texture=RwTextureCreate(raster);
        RwImageDestroy(image);
        if (!texture && raster) RwRasterDestroy(raster);
        if (texture)
        {
            RwTextureSetFilterMode(texture,rwFILTERLINEAR);
            RwTextureSetAddressing(texture,rwTEXTUREADDRESSCLAMP);
        }
        return texture;
    }
}

#include "Game/Component/GameData/GameData.hpp"
#include "Game/Component/GameMain/GameTypes.hpp"
#include "Game/Component/Player/PlayerID.hpp"
#include "Game/System/2d/Animation2D.hpp"
#include "Game/System/2d/GameFont.hpp"
#include "Game/System/DataLoader/DataLoader.hpp"
#include "Game/System/Misc/ControllerMisc.hpp"
#include "Game/System/Misc/ScreenFade.hpp"
#include "Game/System/Misc/RenderStateManager.hpp"
#include "Game/System/Misc/Timeout.hpp"
#include "Game/System/Sound/GameSound.hpp"
#include "Game/System/Text/GameText.hpp"
#include "Game/System/Texture/TextureManager.hpp"
#include "Game/ProcessList.hpp"
#include "System/Common/Controller.hpp"
#include "System/Common/Sprite.hpp"
#include "System/Common/Screen.hpp"
#include "System/Common/System2D.hpp"
#include "System/Common/RenderState.hpp"
#include "System/Common/TextData.hpp"


class CPlayerSelectWorkPool
{
private:
    struct PLAYERINFO
    {
        enum STATE
        {
            STATE_INACTIVE = 0,
            STATE_ACTIVE,
        };

        enum ANIMDIR
        {
            ANIMDIR_NONE = 0,
            ANIMDIR_LEFT,
            ANIMDIR_RIGHT,
        };

        STATE   m_state;
        int32   m_iCursor;
        ANIMDIR m_CursorAnimDir;
        int32   m_iCursorDisplay;
        int32   m_iCharacterMax;
        int32   m_iCharacterNum;
        int32   m_iPlayerNo;
        int32   m_iController;
        PLAYERID::VALUE     m_aStackPlayerID[GAMETYPES::PLAYERS_MAX];
        GAMETYPES::COSTUME  m_aStackCostume[GAMETYPES::PLAYERS_MAX];

        float   m_fAnimPressStartCnt;
        float   m_fAnimPressStartDuration;
        bool    m_bAnimPressStartHold;
        bool    m_bAnimPressStartAlphaIn;

        float m_fAnimWakuSelCnt;
        float m_fAnimWakuSelDuration;
        bool  m_bAnimWakuSelAlphaIn;

        float m_fAnimCursorCnt;
        float m_fAnimCursorDuration;
        bool  m_bAnimCursorAlphaIn;

        float   m_fAnimCharChangeCnt;
        float   m_fAnimCharChangeDuration;
        int32   m_iPage;
    };

    struct CHARACTERINFO
    {
        int32   m_iLockPlayer;
        bool    m_bLocked;
        bool    m_bEnable;
    };

public:
    CPlayerSelectWorkPool(void);
    virtual ~CPlayerSelectWorkPool(void);
    void Attach(void);
    void Detach(void);
    void Move(void);    
    void Draw(void);
    void DrawBg(int32 iPlayerNo, bool bCheckLock);
    void DrawChr(int32 iPlayerNo);
    void DrawWaku(int32 iPlayerNo);
    void DrawIcon(int32 iPlayerNo);
    void DrawCursor(int32 iPlayerNo);
    void DrawNames(int32 iPlayerNo);
    void DrawWakuSelect(int32 iPlayerNo);
    void DrawIconEx(int32 iPlayerNo);
    void DrawPressStart(int32 iPlayerNo);
    void DrawPlayerLabels(int32 iPlayerNo);
    void DrawDecideCheck(void);
    void Setting(void);
    bool PushStackCharacter(int32 iPlayerNo);
    bool PopStackCharacter(int32 iPlayerNo);
    void UnselectCharacterSearch(int32 iPlayerNo);
    bool Decide(void);
    void LimitCheck(void);
    PLAYERID::VALUE GetCharacterID(int32 iCursor) const;
    int32 GetCharacterIndex(PLAYERID::VALUE PlayerID) const;
    PLAYERINFO* GetPlayerInfo(int32 iPlayerNo);
    int32 GetRealCursor(int32 iPlayerNo) const;
    int32 GetTotalCharNum(void) const;
    bool IsCostumeTaken(int32 i, GAMETYPES::COSTUME Costume) const;
    bool DecideCheck(void) const;
    bool IsDecideCheck(void) const;
    bool ReturnCheck(void) const;
    bool IsReturnCheck(void) const;
    void UpdatePressStartAnim(int32 iPlayerNo);
    void UpdateChrChangeAnim(int32 iPlayerNo);
    void UpdateWakuSelAnim(int32 iPlayerNo);
    void UpdateCursorSelAnim(int32 iPlayerNo);

private:
    float               m_fTimer;
    bool                m_bDecideCheck;
    bool                m_bReturnCheck;
    CSprite             m_sprite;
    PLAYERINFO          m_aPlayerInfo[GAMETYPES::PLAYERS_MAX];
    PortraitFrame::Panel m_panels[GAMETYPES::PLAYERS_MAX];
    CHARACTERINFO       m_aCharacterInfo[PLAYERID::ID_MAX];
    GAMETYPES::COSTUME  m_aCostumeSelect[GAMETYPES::PLAYERS_MAX];    
    RwTexture*          m_pTextureWaku;
    RwTexture*          m_pTextureBg[5];
    RwTexture*          m_pTextureChr[PLAYERID::ID_MAX];
    RwTexture*          m_fullSheets[COUNT_OF(SelectionArt::sheets)] = {};
    RwTexture*          m_pTextureIconSelect;
    RwTexture*          m_pTextureIcon[4];
    RwTexture*          m_pTextureTurnNone;
    RwTexture*          m_pTextureTurn[4];    
    RwTexture*          m_pTextureName[PLAYERID::ID_MAX];    
    RwTexture*          m_pTexturePressStart;
    RwTexture*          m_pTextureStartP[4];    
    RwTexture*          m_pTextureP[4];
    RwTexture*          m_pTextureWindow;
    RwTexture*          m_pTextureCursorLeft;
    RwTexture*          m_pTextureCursorRight;
    RwTexture*          m_pTextureCursorUpDown;
    RwTexture*          m_pTextureCostumeSam;
    RwTexture*          m_pTextureCostumeNex;
    RwTexture*          m_pTextureCustomOwned[CUSTOM_PORTRAIT_COUNT];
    RwTexture*          m_pTextureCustomTurnOwned[CUSTOM_PORTRAIT_COUNT];
    RwTexture*          m_pTextureCustomNameOwned[CUSTOM_PORTRAIT_COUNT];
    int32               m_nChrMax;
    bool                m_bTextureLoad;
};


CPlayerSelectWorkPool::CPlayerSelectWorkPool(void)
: m_fTimer(0.0f)
, m_bDecideCheck(false)
, m_bReturnCheck(false)
, m_bTextureLoad(false)
, m_nChrMax(0)
{
    for (int32 i = 0; i < COUNT_OF(m_pTextureCustomOwned); ++i)
    {
        m_pTextureCustomOwned[i] = nullptr;
        m_pTextureCustomTurnOwned[i] = nullptr;
        m_pTextureCustomNameOwned[i] = nullptr;
    };
    for (int32 i = 0; i < COUNT_OF(m_aCharacterInfo); ++i)
    {
        m_aCharacterInfo[i].m_bLocked = false;
        // The isolated face replay must also exercise secret characters on a
        // fresh test save. Do not write to the save or change normal unlocks.
        m_aCharacterInfo[i].m_bEnable = SceneQA::Faces()
            ? PLAYERID::IsImplemented(PLAYERID::VALUE(i))
            : PLAYERID::IsEnabled(PLAYERID::VALUE(i));
        m_aCharacterInfo[i].m_iLockPlayer = -1;

        m_nChrMax = Clamp(++m_nChrMax, 0, 4);
    };

    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
    {
        PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[i];

        std::memset(pPlayerInfo, 0x00, sizeof(*pPlayerInfo));
        
        if (i >= CController::Max())
            pPlayerInfo->m_iController = -1;
        else
            pPlayerInfo->m_iController = i;

        pPlayerInfo->m_iCursor = i;
        pPlayerInfo->m_iCursorDisplay = i;
        pPlayerInfo->m_iCharacterMax = GAMETYPES::PLAYERS_MAX;
        pPlayerInfo->m_iPlayerNo = i;

        for (int32 j = 0; j < COUNT_OF(PLAYERINFO::m_aStackCostume); ++j)
            pPlayerInfo->m_aStackCostume[j] = GAMETYPES::COSTUME_NONE;        
    }; 
};


CPlayerSelectWorkPool::~CPlayerSelectWorkPool(void)
{
    ;
};


void CPlayerSelectWorkPool::Attach(void)
{
    m_bTextureLoad = false;
    m_bDecideCheck = false;
    m_bReturnCheck = false;
    m_fTimer = 0.0f;
};


void CPlayerSelectWorkPool::Detach(void)
{
    for (auto& sheet:m_fullSheets)
    {
        if (sheet) RwTextureDestroy(sheet);
        sheet=nullptr;
    }
    for (int32 i = 0; i < COUNT_OF(m_pTextureCustomOwned); ++i)
    {
        if (m_pTextureCustomOwned[i])
        {
            RwTextureDestroy(m_pTextureCustomOwned[i]);
            m_pTextureCustomOwned[i] = nullptr;
        };
        if (m_pTextureCustomTurnOwned[i])
        {
            RwTextureDestroy(m_pTextureCustomTurnOwned[i]);
            m_pTextureCustomTurnOwned[i] = nullptr;
        };
        if (m_pTextureCustomNameOwned[i])
        {
            RwTextureDestroy(m_pTextureCustomNameOwned[i]);
            m_pTextureCustomNameOwned[i] = nullptr;
        };
    };
};


void CPlayerSelectWorkPool::Move(void)
{
    m_bDecideCheck = DecideCheck();
    m_bReturnCheck = ReturnCheck();
    m_fTimer += CScreen::TimerStride();
    
    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
    {
        PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[i];
        int32 iController = pPlayerInfo->m_iController;

        if (iController == -1)
            continue;

        if (CController::IsLocked(iController))
            pPlayerInfo->m_state = PLAYERINFO::STATE_ACTIVE;
        else
            pPlayerInfo->m_state = PLAYERINFO::STATE_INACTIVE;

        UpdatePressStartAnim(i);
        
        if (pPlayerInfo->m_state != PLAYERINFO::STATE_ACTIVE)
            continue;

        const bool navigate=ContinueQA::Enabled() && SceneQA::Frame()<240;
        if (!navigate && i==0 && SceneQA::Roster() && (SceneQA::Faces() ?
            pPlayerInfo->m_iCharacterNum<4 : !pPlayerInfo->m_iCharacterNum))
        {
            const int tick=SceneQA::Frame()-240;
            const int slot=SceneQA::Faces() ? SceneQA::FaceRow()*4+pPlayerInfo->m_iCharacterNum :
                (tick>=0 && tick<240 ? tick/20 : PLAYERID::ID_HOMELANDER);
            pPlayerInfo->m_iPage=slot/4;
            pPlayerInfo->m_iCursor=pPlayerInfo->m_iCursorDisplay=slot%4;
        }
        UpdateChrChangeAnim(i);
        UpdateWakuSelAnim(i);
        UpdateCursorSelAnim(i);
        if (!navigate && SceneQA::Roster() && SceneQA::Frame()<SceneQA::RosterStart()) continue;

        if (CController::GetDigitalTrigger(iController, CController::DIGITAL_OK))
        {
            if (!m_bDecideCheck && PushStackCharacter(i))
            {
                UnselectCharacterSearch(i);
                CGameSound::PlaySE(SDCODE_SE(4098));
            };
        }
        else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_CANCEL))
        {
            PopStackCharacter(i);
            CGameSound::PlaySE(SDCODE_SE(4097));
        }
        else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_LLEFT))
        {
            CGameSound::PlaySE(SDCODE_SE(4100));
            pPlayerInfo->m_CursorAnimDir = PLAYERINFO::ANIMDIR_LEFT;
            pPlayerInfo->m_fAnimCharChangeCnt = 0.0f;
            pPlayerInfo->m_iCursorDisplay = pPlayerInfo->m_iCursor;

            do
            {
                pPlayerInfo->m_iCursor = InvClamp(--pPlayerInfo->m_iCursor, 0, COUNT_OF(m_aPlayerInfo) - 1);
            } while ((GetRealCursor(i) >= PLAYERID::ID_MAX) ||
                     !m_aCharacterInfo[ GetRealCursor(i) ].m_bEnable);
        }
        else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_LRIGHT))
        {
            CGameSound::PlaySE(SDCODE_SE(4100));
            pPlayerInfo->m_CursorAnimDir = PLAYERINFO::ANIMDIR_RIGHT;
            pPlayerInfo->m_fAnimCharChangeCnt = 0.0f;
            pPlayerInfo->m_iCursorDisplay = pPlayerInfo->m_iCursor;

            do
            {
                pPlayerInfo->m_iCursor = InvClamp(++pPlayerInfo->m_iCursor, 0, COUNT_OF(m_aPlayerInfo) - 1);
            } while ((GetRealCursor(i) >= PLAYERID::ID_MAX) ||
                     !m_aCharacterInfo[ GetRealCursor(i) ].m_bEnable);
        }
        else if (CController::GetDigitalTrigger(iController, CController::DIGITAL_LUP) ||
                 CController::GetDigitalTrigger(iController, CController::DIGITAL_LDOWN))
        {
            static const int32 PAGE_COUNT = (PLAYERID::ID_MAX + 3) / 4;
            int32 iDir = CController::GetDigitalTrigger(iController, CController::DIGITAL_LDOWN) ? 1 : -1;
            int32 iNextPage = pPlayerInfo->m_iPage;

            for (int32 step = 0; step < PAGE_COUNT; ++step)
            {
                iNextPage = InvClamp(iNextPage + iDir, 0, PAGE_COUNT - 1);
                int32 iCandidate = pPlayerInfo->m_iCursor + (iNextPage * 4);
                int32 iTargetCursor = pPlayerInfo->m_iCursor;

                if (iCandidate >= PLAYERID::ID_MAX || !m_aCharacterInfo[iCandidate].m_bEnable)
                {
                    iCandidate = -1;
                    for (int32 col = 0; col < 4; ++col)
                    {
                        int32 iSlot = col + (iNextPage * 4);
                        if (iSlot < PLAYERID::ID_MAX && m_aCharacterInfo[iSlot].m_bEnable)
                        {
                            iCandidate = iSlot;
                            iTargetCursor = col;
                            break;
                        };
                    };
                };

                if (iCandidate >= 0 && iCandidate < PLAYERID::ID_MAX && m_aCharacterInfo[iCandidate].m_bEnable)
                {
                    if (iNextPage != pPlayerInfo->m_iPage)
                    {
                        pPlayerInfo->m_iPage = iNextPage;
                        pPlayerInfo->m_iCursor = iTargetCursor;
                        pPlayerInfo->m_iCursorDisplay = iTargetCursor;
                        CGameSound::PlaySE(SDCODE_SE(4100));
                    };
                    break;
                };
            };
        };

        if (CController::GetDigital(iController, CController::DIGITAL_L1))
        {
            if (IsCostumeTaken(pPlayerInfo->m_iCursor, GAMETYPES::COSTUME_NEXUS))
                m_aCostumeSelect[iController] = GAMETYPES::COSTUME_NEXUS;
        }
        else if (CController::GetDigital(iController, CController::DIGITAL_R1))
        {
            if (IsCostumeTaken(pPlayerInfo->m_iCursor, GAMETYPES::COSTUME_SAMURAI))
                m_aCostumeSelect[iController] = GAMETYPES::COSTUME_SAMURAI;
        }
        else
        {
            m_aCostumeSelect[iController] = GAMETYPES::COSTUME_NONE;
        };
    };
};


void CPlayerSelectWorkPool::Draw(void)
{
    if (!m_bTextureLoad)
        return;

    CSprite::PushRenderStates();

    static_assert(GAMETYPES::PLAYERS_MAX==4,"Check the bamboo column layout");
    unsigned active=0;
    if (!OriginalCards())
        for (int i=0;i<GAMETYPES::PLAYERS_MAX && i<CController::Max();++i)
            if (m_aPlayerInfo[i].m_state==PLAYERINFO::STATE_ACTIVE &&
                CController::GetState(i)==CController::STATE_CONNECT)
                active|=1u<<i;

    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
    {
        m_panels[i]=PortraitFrame::Column(active,i);
        bool bConnected = false;

        if (i < CController::Max())
            bConnected = (CController::GetState(i) == CController::STATE_CONNECT);

        if (bConnected)
        {
            if (m_aPlayerInfo[i].m_state == PLAYERINFO::STATE_ACTIVE)
            {
                // Compare one fixed drawing at all five team sizes in the
                // isolated replay. Never pass this preview to input or saves.
                auto& info=m_aPlayerInfo[i];
                const bool preview=i==0 && ContinueQA::Preview();
                const int oldPage=info.m_iPage, oldCursor=info.m_iCursor, oldDisplay=info.m_iCursorDisplay;
                if (preview)
                {
                    info.m_iPage=PLAYERID::ID_ELITE_GUARD/4;
                    info.m_iCursor=info.m_iCursorDisplay=PLAYERID::ID_ELITE_GUARD%4;
                }
                DrawBg(i, false);
                DrawChr(i);
                DrawBg(i, true);
                DrawWaku(i);
                DrawIcon(i);
                DrawNames(i);
                DrawWakuSelect(i);
                DrawCursor(i);
                DrawIconEx(i);
                DrawPlayerLabels(i);
                if (preview)
                {
                    info.m_iPage=oldPage;
                    info.m_iCursor=oldCursor;
                    info.m_iCursorDisplay=oldDisplay;
                }
            }
            else
            {
                DrawBg(i, false);
                DrawWaku(i);
                DrawPressStart(i);
            };
        }
        else
        {
            DrawBg(i, false);
            DrawWaku(i);
        };
    };

#ifdef TMNT2_BUILD_EU
    CGameFont::SetHeightScaled(2.0f);
    CGameFont::SetRGBA(255, 255, 255, 255);

    const wchar* pwszText = CGameText::GetText(GAMETEXT_EU_HELP_1);
    if (CGameFont::GetStringWidth(pwszText) >= 500.0f)
    {
        Rt2dBBox bbox;
        bbox.x = -272.0f;
        bbox.y = -230.0f;
        bbox.w =  500.0f;
        bbox.h =   60.0f;

        CGameFont::Flow(pwszText, &bbox);
    }
    else
    {
        CGameFont::Show(pwszText, -272.0f, 190.0f);
    };
#endif /* TMNT2_BUILD_EU */

    if (IsDecideCheck() && !ContinueQA::Preview())
        DrawDecideCheck();

    CSprite::PopRenderStates();
};


void CPlayerSelectWorkPool::DrawBg(int32 iPlayerNo, bool bCheckLock)
{
    PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[iPlayerNo];

    if (pPlayerInfo->m_state == PLAYERINFO::STATE_ACTIVE)
    {
        if (bCheckLock)
        {
            if (!m_aCharacterInfo[pPlayerInfo->m_iCursor].m_bLocked)
                return;

            m_sprite.SetTexture(m_pTextureBg[0]);
            m_sprite.SetRGBA(55, 55, 55, OriginalCards() ? 200 : 96);
        }
        else
        {
            static const int32 s_aPage2ColorIdx[4] = { 3, 0, 2, 1 }; // Shredder=Purple, Usagi=Blue, Elite=Orange, Hun=Red
            int32 iBgColor = (pPlayerInfo->m_iPage == 2) ? s_aPage2ColorIdx[pPlayerInfo->m_iCursor] : pPlayerInfo->m_iCursor;
            m_sprite.SetTexture(m_pTextureBg[iBgColor + 1]);
            m_sprite.SetRGBA(255, 255, 255, 255);
        };
    }
    else
    {
        m_sprite.SetTexture(m_pTextureBg[0]);
        m_sprite.SetRGBA(255, 255, 255, 255);
    };
    
    m_sprite.ResetUV();
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.Move(m_panels[iPlayerNo].x,1.f);
    m_sprite.Resize(128.f*m_panels[iPlayerNo].scale,512.f);
    m_sprite.Draw();
};


void CPlayerSelectWorkPool::DrawChr(int32 iPlayerNo)
{
    PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[iPlayerNo];

    const int32 iCurrentMain=GetRealCursor(iPlayerNo);
    if (iCurrentMain<0 || iCurrentMain>=PLAYERID::ID_MAX) return;
    const auto& panel=m_panels[iPlayerNo];
    // Fit in physical pixels. The sprite grid is stretched independently on each axis.
    const float sx=float(CScreen::Width())/CSprite::m_fVirtualScreenW;
    const float sy=float(CScreen::Height())/CSprite::m_fVirtualScreenH;
    const float move=pPlayerInfo->m_CursorAnimDir==PLAYERINFO::ANIMDIR_RIGHT ? 3.f : -3.f;
    const float duration=pPlayerInfo->m_fAnimCharChangeDuration;
    const float shift=duration>0.f ? Math::LinearTween(0.f,move,pPlayerInfo->m_fAnimCharChangeCnt,duration) : move;
    static_assert(COUNT_OF(PortraitFrame::roster)==PLAYERID::ID_MAX,"Check portrait order");
    static_assert(COUNT_OF(PortraitFrame::fallback)==CUSTOM_PORTRAIT_COUNT,"Check fallback order");
    const int id=iCurrentMain;
    RwTexture* tex=m_pTextureChr[id];
    if (!tex || !RwTextureGetRaster(tex) || sx<=0.f || sy<=0.f) return;
    const auto* raster=RwTextureGetRaster(tex);
    const int custom=id-PLAYERID::ID_HOMELANDER;
    const bool full=m_fullSheets[SelectionArt::SheetFor(id)]==tex;
    const bool external=custom>=0 && RwRasterGetWidth(raster)==cards[custom].w &&
                        RwRasterGetHeight(raster)==cards[custom].h;
    m_sprite.SetTexture(tex);
    m_sprite.SetRGBA(255,255,255,255);
    m_sprite.SetOffset(.5f,.5f);
    m_sprite.ResetUV();
    if (OriginalCards())
    {
        float ratio=.5f;
        if (external)
        {
            const auto& c=cards[custom];
            ratio=float(c.w)/(c.bottom-c.top);
            m_sprite.SetUV(0.f,float(c.top)/c.h,1.f,float(c.bottom)/c.h);
        }
        const float aspect=ratio*sy/sx;
        const float h=Min(96.f,90.f/aspect);
        m_sprite.Resize(h*aspect,h);
        m_sprite.Move(panel.x+shift-move,-98.f+h*.5f);
        m_sprite.Draw();
    }
    else
    {
        // Use the entire drawing, even when the team already contains players.
        const auto& art=full ? PortraitFrame::full[id] :
                        custom>=0 && !external ? PortraitFrame::fallback[custom] : PortraitFrame::roster[id];
        const auto box=PortraitFrame::Fit(art,sx,sy,panel.scale);
        m_sprite.SetUV(box.u0,box.v0,box.u1,box.v1);
        m_sprite.Resize(box.width,box.height);
        // Offset in output pixels so the shadow follows the same trimmed UVs.
        m_sprite.SetRGBA(3,12,25,142);
        m_sprite.Move(panel.Center()+.85f*sy/sx,box.y+1.4f);
        m_sprite.Draw();
        m_sprite.SetRGBA(255,255,255,255);
        m_sprite.Move(panel.Center(),box.y);
        m_sprite.Draw();
        if (iPlayerNo==0 && ContinueQA::Enabled())
        {
            const int frame=SceneQA::Frame()+1;
            ContinueQA::Observe(frame,pPlayerInfo->m_iCharacterNum,id,box.width*sx,box.height*sy,
                                box.y*sy,IsDecideCheck() && !ContinueQA::Preview());
            if (frame>=146 && frame<=226 && frame%20==6)
                OUTPUT("[QA] navigation frame=%d id=%d enabled=%d\n",frame,id,int(m_aCharacterInfo[id].m_bEnable));
            if (frame==510 || frame==547 || frame==590 || frame==625)
                OUTPUT("[QA] team frame=%d picked=%d current=%d pixels=%.2fx%.2f\n",
                       frame,pPlayerInfo->m_iCharacterNum,id,box.width*sx,box.height*sy);
        }
        if (SceneQA::Roster() && !SceneQA::Faces() && iPlayerNo==0 &&
            SceneQA::Frame()==249+20*id)
        {
            OUTPUT("[QA] portrait id=%d frame=%d pixels=%.1fx%.1f source=%dx%d external=%d full=%d\n",
                   id,SceneQA::Frame()+1,box.width*sx,box.height*sy,
                   RwRasterGetWidth(raster),RwRasterGetHeight(raster),int(external || full),int(full));
        }
    }
    m_sprite.ResetUV();
};


void CPlayerSelectWorkPool::DrawWaku(int32 iPlayerNo)
{
    m_sprite.ResetUV();
    m_sprite.SetTexture(m_pTextureWaku);
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.SetRGBA(255, 255, 255, 255);
    m_sprite.Move(m_panels[iPlayerNo].x,1.f);
    m_sprite.Resize(256.f*m_panels[iPlayerNo].scale,512.f);
    m_sprite.Draw();
};


void CPlayerSelectWorkPool::DrawIcon(int32 iPlayerNo)
{
    m_sprite.ResetUV();
    
    static const int32 s_aPage2IconIdx[4] = { 3, 0, 2, 1 }; // Shredder=Purple, Usagi=Blue, Elite=Orange, Hun=Red

    for (int32 i = 0; i < 4; ++i)
    {
        int32 iIconTex = (m_aPlayerInfo[iPlayerNo].m_iPage == 2) ? s_aPage2IconIdx[i] : i;
        m_sprite.SetTexture(m_pTextureIcon[iIconTex]);
        m_sprite.SetOffset(0.5f, 0.5f);

        // StackCharacter reserves a column across pages. Availability belongs to the slot.
        if (m_aCharacterInfo[i].m_bLocked)
            m_sprite.SetRGBA(255, 166, 89, 255);
        else
            m_sprite.SetRGBA(255, 255, 255, 255);

        int32 iOffset = (m_aPlayerInfo[iPlayerNo].m_iPage * 4);
        int32 iSlot = i + iOffset;
        if (iSlot >= PLAYERID::ID_MAX || !m_aCharacterInfo[iSlot].m_bEnable)
            m_sprite.SetRGBA(65, 75, 96, 205);

        m_sprite.Move(m_panels[iPlayerNo].x-8.f+i*16.f,-113.f);
        m_sprite.Resize(16.0f, 16.0f);
        m_sprite.Draw();
    };

    m_sprite.SetTexture(m_pTextureIconSelect);
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.SetRGBA(144, 255, 202, 255);
    m_sprite.Resize(18.0f, 18.0f);
    m_sprite.Move(
        m_panels[iPlayerNo].x-8.f + m_aPlayerInfo[iPlayerNo].m_iCursor * 16.0f,
        -113.0f
    );
    m_sprite.Draw();
};


void CPlayerSelectWorkPool::DrawCursor(int32 iPlayerNo)
{
    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    float fAnimCnt = pPlayerInfo->m_fAnimCursorCnt;
    float fAnimDuration = pPlayerInfo->m_fAnimCursorDuration;

    float fStart = (pPlayerInfo->m_bAnimCursorAlphaIn ? 0.0f : 255.0f);
    float fChange = (pPlayerInfo->m_bAnimCursorAlphaIn ? 255.0f : -255.0f);
    uint8 animAlphaBasis = Math::LinearTweenAutoRet(fStart, fChange, fAnimCnt, fAnimDuration);

    const int id=GetRealCursor(iPlayerNo);
    const bool reference=OriginalCards();
    const auto& panel=m_panels[iPlayerNo];
    const float fHorOffset = reference ? (id==PLAYERID::ID_ELITE_GUARD ? 63.f : 55.f) : 49.f*panel.scale;
    const float cx=reference ? panel.x : panel.Center();
    const float cy=PortraitFrame::nameY;
    int32 iCursor = pPlayerInfo->m_iCursor;

    for (int32 i = 0; i < 4; ++i)
    {
        if (i > 2)
        {
            RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE, false);
            RENDERSTATE_PUSH(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RENDERSTATE_PUSH(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        };
        
        m_sprite.ResetUV();
        m_sprite.SetOffset(0.5f, 0.5f);
        m_sprite.SetRGBA(255, 255, 255, (i > 2 ? animAlphaBasis : 255));
        m_sprite.Resize(32.0f, 32.0f);
        
        m_sprite.SetTexture(m_pTextureCursorLeft);
        m_sprite.Move(cx-fHorOffset,cy-3.f);
        m_sprite.Draw();

        m_sprite.SetTexture(m_pTextureCursorRight);
        m_sprite.Move(cx+fHorOffset,cy-3.f);
        m_sprite.Draw();

        if (i > 2)
        {
            RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
            RENDERSTATE_POP(rwRENDERSTATESRCBLEND);
            RENDERSTATE_POP(rwRENDERSTATEDESTBLEND);
        };
    };

    ASSERT(iCursor >= 0);
    ASSERT(iCursor < (COUNT_OF(m_aCharacterInfo) / 2));

    // An unavailable middle page can still be skipped to reach page three.
    bool canChangePage=false;
    for (int i=0;i<PLAYERID::ID_MAX;++i)
        if (i/4!=pPlayerInfo->m_iPage && m_aCharacterInfo[i].m_bEnable)
            canChangePage=true;
    if (!canChangePage) return;

    for (int32 i = 0; i < 4; ++i)
    {
        if (i > 2)
        {
            RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE, false);
            RENDERSTATE_PUSH(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
            RENDERSTATE_PUSH(rwRENDERSTATEDESTBLEND, rwBLENDONE);
        };
        
        m_sprite.ResetUV();
        m_sprite.SetRGBA(255, 255, 255, (i > 2 ? animAlphaBasis : 255));
        m_sprite.SetTexture(m_pTextureCursorUpDown);
        m_sprite.Resize(16.0f, 16.0f);
        m_sprite.SetOffset(0.5f, 0.5f);

        m_sprite.SetUV(0.0f, 0.0f, 0.5f, 1.0f);
        m_sprite.Move(cx,cy-15.f);
        m_sprite.Draw();

        m_sprite.SetUV(0.5f, 0.0f, 1.0f, 1.0f);
        m_sprite.Move(cx,cy+15.f);
        m_sprite.Draw();

        if (i > 2)
        {
            RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
            RENDERSTATE_POP(rwRENDERSTATESRCBLEND);
            RENDERSTATE_POP(rwRENDERSTATEDESTBLEND);
        };
    };
};


void CPlayerSelectWorkPool::DrawNames(int32 iPlayerNo)
{
    int32 iReal = GetRealCursor(iPlayerNo);

    m_sprite.ResetUV();
    m_sprite.SetTexture(m_pTextureName[iReal]);
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.SetRGBA(255, 255, 255, 255);
    if (OriginalCards())
    {
        m_sprite.Resize(iReal==PLAYERID::ID_ELITE_GUARD ? 108.f : 128.f, 16.0f);
        m_sprite.Move(-205.0f + (iPlayerNo * 140.0f), 18.0f);
    }
    else
    {
        const float width=iReal==PLAYERID::ID_ELITE_GUARD ? 84.f : 94.f;
        m_sprite.Resize(width*m_panels[iPlayerNo].scale,16.f);
        m_sprite.Move(m_panels[iPlayerNo].Center(),
                      PortraitFrame::nameY);
    }
    m_sprite.Draw();
};


void CPlayerSelectWorkPool::DrawWakuSelect(int32 iPlayerNo)
{
    static const RwV2d s_aTurnAnchors[GAMETYPES::PLAYERS_MAX] =
    {
        { -214.0f,  50.0f   },
        { -201.0f,  83.0f   },
        { -215.0f, 110.0f   },
        { -207.0f, 139.0f   },
    };

    const auto& panel=m_panels[iPlayerNo];
    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    float fAnimCnt = pPlayerInfo->m_fAnimWakuSelCnt;
    float fAnimDuration = pPlayerInfo->m_fAnimWakuSelDuration;

    float fStart = (pPlayerInfo->m_bAnimWakuSelAlphaIn ? 0.0f : 255.0f);
    float fChange = (pPlayerInfo->m_bAnimWakuSelAlphaIn ? 255.0f : -255.0f);
    uint8 animAlphaBasis = Math::LinearTweenAutoRet(fStart, fChange, fAnimCnt, fAnimDuration);

    m_sprite.ResetUV();
    m_sprite.SetTexture(m_pTextureTurnNone);
    m_sprite.Resize(128.0f, 64.0f);
    m_sprite.SetOffset(0.5f, 0.5f);
    
    if ((pPlayerInfo->m_iCharacterNum < pPlayerInfo->m_iCharacterMax) &&
        (GetTotalCharNum() < COUNT_OF(m_aPlayerInfo)))
    {
        m_sprite.SetRGBA(255, 255, 255, 255);
        m_sprite.SetTexture(m_pTextureTurnNone);
        m_sprite.SetUV(
            0.0f,
            (pPlayerInfo->m_iCharacterNum * 64.0f) * (1.0f / 256.0f),
            1.0f,
            ((pPlayerInfo->m_iCharacterNum * 64.0f) + 64.0f) * (1.0f / 256.0f)
        );
        m_sprite.Move(
            panel.x + (s_aTurnAnchors[pPlayerInfo->m_iCharacterNum].x + 205.f) * panel.scale,
            s_aTurnAnchors[pPlayerInfo->m_iCharacterNum].y
        );
        m_sprite.Draw();

        RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE, false);
        RENDERSTATE_PUSH(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RENDERSTATE_PUSH(rwRENDERSTATEDESTBLEND, rwBLENDONE);

        m_sprite.SetRGBA(255, 255, 255, animAlphaBasis);
        m_sprite.Draw();

        RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
        RENDERSTATE_POP(rwRENDERSTATESRCBLEND);
        RENDERSTATE_POP(rwRENDERSTATEDESTBLEND);
    };

    for (int32 i = 0; i < pPlayerInfo->m_iCharacterNum; ++i)
    {
        float fTextureOffset = 0.0f;
        int32 iCharacterNo = GetCharacterIndex(pPlayerInfo->m_aStackPlayerID[i]);

        if (iCharacterNo >= PLAYERID::ID_HOMELANDER)
        {
            int32 idx = iCharacterNo - PLAYERID::ID_HOMELANDER;
            RwTexture* pTurnTex = (idx >= 0 && idx < CUSTOM_PORTRAIT_COUNT && m_pTextureCustomTurnOwned[idx])
                ? m_pTextureCustomTurnOwned[idx]
                : m_pTextureTurnNone;

            m_sprite.ResetUV();
            m_sprite.SetTexture(pTurnTex);
            m_sprite.SetRGBA(255, 255, 255, 255);
            m_sprite.SetUV(
                0.0f,
                (i * 64.0f) * (1.0f / 256.0f),
                1.0f,
                ((i * 64.0f) + 64.0f) * (1.0f / 256.0f)
            );
            m_sprite.Move(
                panel.x + (s_aTurnAnchors[i].x + 205.f) * panel.scale,
                s_aTurnAnchors[i].y
            );
            m_sprite.Draw();
            continue;
        };

        if (iCharacterNo >= 4)
        {
            iCharacterNo -= 4;
            fTextureOffset = 256.0f;
        };

        m_sprite.ResetUV();
        m_sprite.SetTexture(m_pTextureTurn[iCharacterNo]);
        m_sprite.SetRGBA(255, 255, 255, 255);
        m_sprite.SetUV(
            0.0f,
            ((i * 64.0f) + fTextureOffset) * (1.0f / 512.0f),
            1.0f,
            (((i * 64.0f) + fTextureOffset) + 64.0f) * (1.0f / 512.0f)
        );
        m_sprite.Move(
            panel.x + (s_aTurnAnchors[i].x + 205.f) * panel.scale,
            s_aTurnAnchors[i].y
        );
        m_sprite.Draw();
    };
};


void CPlayerSelectWorkPool::DrawIconEx(int32 iPlayerNo)
{
    const float badgeY=OriginalCards()?-14.f:PortraitFrame::nameY-13.f;

    if (m_aCharacterInfo[m_aPlayerInfo[iPlayerNo].m_iCursor].m_bLocked)
        return;

    if (GetRealCursor(iPlayerNo) >= 4)
        return;

    m_sprite.ResetUV();
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.Resize(32.0f, 32.0f);
    if (!OriginalCards()) m_sprite.Resize(12.f,12.f);

    int32 iCursor = m_aPlayerInfo[iPlayerNo].m_iCursor;

    if (IsCostumeTaken(iCursor, GAMETYPES::COSTUME_NEXUS))
    {
        m_sprite.SetTexture(m_pTextureCostumeNex);
        m_sprite.Move(m_panels[iPlayerNo].x-23.f,badgeY);
        if (m_aCostumeSelect[iPlayerNo] == GAMETYPES::COSTUME_NEXUS)
            m_sprite.SetRGBA(255, 255, 255, 255);
        else
            m_sprite.SetRGBA(0, 0, 0, 255);
        m_sprite.Draw();
    };

    if (IsCostumeTaken(iCursor, GAMETYPES::COSTUME_SAMURAI))
    {
        m_sprite.SetTexture(m_pTextureCostumeSam);
        m_sprite.Move(m_panels[iPlayerNo].x+20.f,badgeY);
        if (m_aCostumeSelect[iPlayerNo] == GAMETYPES::COSTUME_SAMURAI)
            m_sprite.SetRGBA(255, 255, 255, 255);
        else
            m_sprite.SetRGBA(0, 0, 0, 255);
        m_sprite.Draw();
    };    
};


void CPlayerSelectWorkPool::DrawPressStart(int32 iPlayerNo)
{    
    float fPressStartWH = 128.0f;
    uint8 animAlphaBasis = 255;

    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    float fAnimCnt = pPlayerInfo->m_fAnimPressStartCnt;
    float fAnimDuration = pPlayerInfo->m_fAnimPressStartDuration;

    if (pPlayerInfo->m_bAnimPressStartHold)
    {
        float fStart = (pPlayerInfo->m_bAnimPressStartAlphaIn ? 0.0f : 255.0f);
        float fChange = (pPlayerInfo->m_bAnimPressStartAlphaIn ? 255.0f : -255.0f);
        animAlphaBasis = Math::LinearTweenAutoRet(fStart, fChange, fAnimCnt, fAnimDuration);
    }
    else
    {
        fPressStartWH = Math::LinearTweenAutoRet(256.0f, -128.0f, fAnimCnt, fAnimDuration);
    };

    m_sprite.SetTexture(m_pTexturePressStart);
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.SetRGBA(255, 255, 255, 255);
    m_sprite.Move(m_panels[iPlayerNo].x,-53.f);
    m_sprite.Resize(fPressStartWH*m_panels[iPlayerNo].scale,fPressStartWH);
    m_sprite.Draw();

    if (pPlayerInfo->m_bAnimPressStartHold)
    {
        RENDERSTATE_PUSH(rwRENDERSTATEZWRITEENABLE, false);
        RENDERSTATE_PUSH(rwRENDERSTATESRCBLEND, rwBLENDSRCALPHA);
        RENDERSTATE_PUSH(rwRENDERSTATEDESTBLEND, rwBLENDONE);

        m_sprite.SetRGBA(255, 255, 255, animAlphaBasis);
        m_sprite.Draw();

        RENDERSTATE_POP(rwRENDERSTATEZWRITEENABLE);
        RENDERSTATE_POP(rwRENDERSTATESRCBLEND);
        RENDERSTATE_POP(rwRENDERSTATEDESTBLEND);
    };

    m_sprite.SetTexture(m_pTextureStartP[iPlayerNo]);
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.SetRGBA(255, 255, 255, 255);
    m_sprite.Move(m_panels[iPlayerNo].x,16.f);
    m_sprite.Resize(128.f*m_panels[iPlayerNo].scale,64.f);
    m_sprite.Draw();
};


void CPlayerSelectWorkPool::DrawPlayerLabels(int32 iPlayerNo)
{
    m_sprite.ResetUV();
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.SetRGBA(255, 255, 255, 255);
    m_sprite.SetTexture(m_pTextureP[iPlayerNo]);
    m_sprite.Move(m_panels[iPlayerNo].x-43.f*m_panels[iPlayerNo].scale,-132.f);
    m_sprite.Resize(64.0f, 32.0f);
    m_sprite.Draw();
};


void CPlayerSelectWorkPool::DrawDecideCheck(void)
{
    m_sprite.ResetUV();
    m_sprite.SetTexture(m_pTextureWindow);
    m_sprite.SetOffset(0.5f, 0.5f);
    m_sprite.Move(0.0f, -60.0f);
    m_sprite.SetRGBA(255, 255, 255, 255);
    m_sprite.Resize(CSprite::m_fVirtualScreenW, 128.0f);
    m_sprite.Draw();

    CGameFont::SetRGBA(255, 255, 255, 255);

    CGameFont::SetHeightScaled(2.5f);
    CGameFont::Show(CGameText::GetText(GAMETEXT_CHRSEL_SURE), -220.0f, -80.0f);

    CGameFont::SetHeightScaled(2.0f);

#ifdef TMNT2_BUILD_EU    
    CGameFont::Show(CGameText::GetText(GAMETEXT_EU_HELP_1), -200.0f, -50.0f);    
#else /* TMNT2_BUILD_EU */
    wchar wszBuffer[256];
    wszBuffer[0] = UCHAR('\0');

    const wchar* pwszOk = CGameText::GetText(GAMETEXT_MENU_HELP);
    const wchar* pwszCancel = CGameText::GetText(GAMETEXT_HELP_FUNC_BACK);

    CTextData::StrCpy(wszBuffer, pwszOk);
    CTextData::StrCat(wszBuffer, UTEXT("   "));
    CTextData::StrCat(wszBuffer, pwszCancel);

    CGameFont::Show(wszBuffer, -200.0f, -50.0f);
#endif /* TMNT2_BUILD_EU */
};


void CPlayerSelectWorkPool::Setting(void)
{
    if (m_bTextureLoad)
        return;
    
    CTextureManager::SetCurrentTextureSet("charselect");
    
    m_pTextureWaku          = CTextureManager::GetRwTexture("chsel_waku");
    m_pTextureBg[0]         = CTextureManager::GetRwTexture("chsel_chbg_none");
    m_pTextureBg[1]         = CTextureManager::GetRwTexture("chsel_chbg_leo");
    m_pTextureBg[2]         = CTextureManager::GetRwTexture("chsel_chbg_rap");
    m_pTextureBg[3]         = CTextureManager::GetRwTexture("chsel_chbg_mic");
    m_pTextureBg[4]         = CTextureManager::GetRwTexture("chsel_chbg_don");
    m_pTextureChr[0]        = CTextureManager::GetRwTexture("chsel_chara_leo");
    m_pTextureChr[1]        = CTextureManager::GetRwTexture("chsel_chara_rap");
    m_pTextureChr[2]        = CTextureManager::GetRwTexture("chsel_chara_mic");
    m_pTextureChr[3]        = CTextureManager::GetRwTexture("chsel_chara_don");
    m_pTextureChr[4]        = CTextureManager::GetRwTexture("chsel_chara_sla");
    m_pTextureChr[5]        = CTextureManager::GetRwTexture("chsel_chara_cas");
    m_pTextureChr[6]        = CTextureManager::GetRwTexture("chsel_chara_kar");
    m_pTextureChr[7]        = CTextureManager::GetRwTexture("chsel_chara_spl");
    if (!OriginalCards())
    {
        static_assert(COUNT_OF(PortraitFrame::full)==PLAYERID::ID_MAX,"Check roster order");
        for (int i=0;i<COUNT_OF(m_fullSheets);++i)
        {
            if (!m_fullSheets[i]) m_fullSheets[i]=SelectionArt::Read(i,i<4 ? m_pTextureChr[i] : nullptr);
            OUTPUT("[DBG][Card] %s loaded=%d\n",SelectionArt::sheets[i],int(m_fullSheets[i]!=nullptr));
        }
        for (int id=0;id<PLAYERID::ID_HOMELANDER;++id)
            if (auto* tex=m_fullSheets[SelectionArt::SheetFor(id)]) m_pTextureChr[id]=tex;
    }
    for (int32 c = 0; c < CUSTOM_PORTRAIT_COUNT; ++c)
    {
        const int id=PLAYERID::ID_HOMELANDER+c;
        auto* full=m_fullSheets[SelectionArt::SheetFor(id)];
        if (!full && !m_pTextureCustomOwned[c])
        {
            m_pTextureCustomOwned[c]=ReadCard(c);
            OUTPUT("[DBG][Card] %s loaded=%d\n",cards[c].file,int(m_pTextureCustomOwned[c]!=nullptr));
        }
        if (!full && !m_pTextureCustomOwned[c])
        {
            RwRaster* pRaster = RwRasterCreate(SHREDDER_PORTRAIT_W,
                                               SHREDDER_PORTRAIT_H,
                                               32,
                                               rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            if (pRaster)
            {
                uint8* pDst = static_cast<uint8*>(RwRasterLock(pRaster, 0, rwRASTERLOCKWRITE));
                if (pDst)
                {
                    const int32 rowBytes = SHREDDER_PORTRAIT_W * 4;
                    for (int32 y = 0; y < SHREDDER_PORTRAIT_H; ++y)
                    {
                        std::memcpy(pDst + (y * pRaster->stride),
                                    &s_auCustomPortraitsBGRA[c][y * SHREDDER_PORTRAIT_W],
                                    rowBytes);
                    };
                    RwRasterUnlock(pRaster);
                };
                m_pTextureCustomOwned[c] = pDst ? RwTextureCreate(pRaster) : nullptr;
                if (!m_pTextureCustomOwned[c]) RwRasterDestroy(pRaster);
                if (m_pTextureCustomOwned[c])
                {
                    RwTextureSetFilterMode(m_pTextureCustomOwned[c], rwFILTERLINEAR);
                    RwTextureSetAddressing(m_pTextureCustomOwned[c], rwTEXTUREADDRESSCLAMP);
                };
            };
        };
        m_pTextureChr[id] = full ? full : m_pTextureCustomOwned[c];
        if (!m_pTextureChr[id]) m_pTextureChr[id]=CTextureManager::GetRwTexture("chsel_chara_leo");

        if (!m_pTextureCustomTurnOwned[c])
        {
            RwRaster* pRaster = RwRasterCreate(CUSTOM_TURN_W,
                                               CUSTOM_TURN_H,
                                               32,
                                               rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            if (pRaster)
            {
                uint8* pDst = static_cast<uint8*>(RwRasterLock(pRaster, 0, rwRASTERLOCKWRITE));
                if (pDst)
                {
                    const int32 rowBytes = CUSTOM_TURN_W * 4;
                    for (int32 y = 0; y < CUSTOM_TURN_H; ++y)
                    {
                        std::memcpy(pDst + (y * pRaster->stride),
                                    &s_auCustomTurnBGRA[c][y * CUSTOM_TURN_W],
                                    rowBytes);
                    };
                    RwRasterUnlock(pRaster);
                };
                m_pTextureCustomTurnOwned[c] = RwTextureCreate(pRaster);
                if (m_pTextureCustomTurnOwned[c])
                {
                    RwTextureSetFilterMode(m_pTextureCustomTurnOwned[c], rwFILTERLINEAR);
                    RwTextureSetAddressing(m_pTextureCustomTurnOwned[c], rwTEXTUREADDRESSCLAMP);
                };
            };
        };

        if (!m_pTextureCustomNameOwned[c])
        {
            RwRaster* pRaster = RwRasterCreate(CUSTOM_NAME_W,
                                               CUSTOM_NAME_H,
                                               32,
                                               rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            if (pRaster)
            {
                uint8* pDst = static_cast<uint8*>(RwRasterLock(pRaster, 0, rwRASTERLOCKWRITE));
                if (pDst)
                {
                    const int32 rowBytes = CUSTOM_NAME_W * 4;
                    for (int32 y = 0; y < CUSTOM_NAME_H; ++y)
                    {
                        std::memcpy(pDst + (y * pRaster->stride),
                                    &s_auCustomNameBGRA[c][y * CUSTOM_NAME_W],
                                    rowBytes);
                    };
                    RwRasterUnlock(pRaster);
                };
                m_pTextureCustomNameOwned[c] = RwTextureCreate(pRaster);
                if (m_pTextureCustomNameOwned[c])
                {
                    RwTextureSetFilterMode(m_pTextureCustomNameOwned[c], rwFILTERLINEAR);
                    RwTextureSetAddressing(m_pTextureCustomNameOwned[c], rwTEXTUREADDRESSCLAMP);
                };
            };
        };
    };
    m_pTextureIconSelect    = CTextureManager::GetRwTexture("chsel_icon_select");
    m_pTextureIcon[0]       = CTextureManager::GetRwTexture("chsel_icon_leo");
    m_pTextureIcon[1]       = CTextureManager::GetRwTexture("chsel_icon_rap");
    m_pTextureIcon[2]       = CTextureManager::GetRwTexture("chsel_icon_mic");
    m_pTextureIcon[3]       = CTextureManager::GetRwTexture("chsel_icon_don");
    m_pTextureTurnNone      = CTextureManager::GetRwTexture("chsel_turn_none");
    m_pTextureTurn[0]       = CTextureManager::GetRwTexture("chsel_turn_leo");
    m_pTextureTurn[1]       = CTextureManager::GetRwTexture("chsel_turn_rap");
    m_pTextureTurn[2]       = CTextureManager::GetRwTexture("chsel_turn_mic");
    m_pTextureTurn[3]       = CTextureManager::GetRwTexture("chsel_turn_don");
    m_pTextureName[0]       = CTextureManager::GetRwTexture("chsel_name_leo");
    m_pTextureName[1]       = CTextureManager::GetRwTexture("chsel_name_rap");
    m_pTextureName[2]       = CTextureManager::GetRwTexture("chsel_name_mic");
    m_pTextureName[3]       = CTextureManager::GetRwTexture("chsel_name_don");
    m_pTextureName[4]       = CTextureManager::GetRwTexture("chsel_name_sla");
    m_pTextureName[5]       = CTextureManager::GetRwTexture("chsel_name_cas");
    m_pTextureName[6]       = CTextureManager::GetRwTexture("chsel_name_kar");
    m_pTextureName[7]       = CTextureManager::GetRwTexture("chsel_name_spl");
    m_pTextureName[8]       = m_pTextureCustomNameOwned[0] ? m_pTextureCustomNameOwned[0] : CTextureManager::GetRwTexture("chsel_name_don");
    m_pTextureName[9]       = m_pTextureCustomNameOwned[1] ? m_pTextureCustomNameOwned[1] : CTextureManager::GetRwTexture("chsel_name_leo");
    m_pTextureName[10]      = m_pTextureCustomNameOwned[2] ? m_pTextureCustomNameOwned[2] : CTextureManager::GetRwTexture("chsel_name_mic");
    m_pTextureName[11]      = m_pTextureCustomNameOwned[3] ? m_pTextureCustomNameOwned[3] : CTextureManager::GetRwTexture("chsel_name_rap");
    m_pTexturePressStart    = CTextureManager::GetRwTexture("chsel_pressstart_ps");
    m_pTextureStartP[0]     = CTextureManager::GetRwTexture("chsel_start_p1");
    m_pTextureStartP[1]     = CTextureManager::GetRwTexture("chsel_start_p2");
    m_pTextureStartP[2]     = CTextureManager::GetRwTexture("chsel_start_p3");
    m_pTextureStartP[3]     = CTextureManager::GetRwTexture("chsel_start_p4");
    m_pTextureP[0]          = CTextureManager::GetRwTexture("chsel_p1");
    m_pTextureP[1]          = CTextureManager::GetRwTexture("chsel_p2");
    m_pTextureP[2]          = CTextureManager::GetRwTexture("chsel_p3");
    m_pTextureP[3]          = CTextureManager::GetRwTexture("chsel_p4");
    m_pTextureWindow        = CTextureManager::GetRwTexture("chsel_window");
    m_pTextureCursorLeft    = CTextureManager::GetRwTexture("chsel_ya_l");
    m_pTextureCursorRight   = CTextureManager::GetRwTexture("chsel_ya_r");
    m_pTextureCursorUpDown  = CTextureManager::GetRwTexture("chsel_ya_ud");
    m_pTextureCostumeSam    = CTextureManager::GetRwTexture("chsel_cos_sam");
    m_pTextureCostumeNex    = CTextureManager::GetRwTexture("chsel_cis_nex");

    m_bTextureLoad = true;
};


bool CPlayerSelectWorkPool::PushStackCharacter(int32 iPlayerNo)
{
    ASSERT(iPlayerNo >= 0);
    ASSERT(iPlayerNo < COUNT_OF(m_aPlayerInfo));

    PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[iPlayerNo];
    int32 iCursor = pPlayerInfo->m_iCursor;

    if (m_aCharacterInfo[iCursor].m_bLocked)
        return false;

    if (pPlayerInfo->m_iCharacterNum >= pPlayerInfo->m_iCharacterMax)
        return false;

    if (pPlayerInfo->m_iCharacterMax == 2)
    {
        for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
        {
            if ((pPlayerInfo->m_iCharacterNum == 1) && (m_aPlayerInfo[i].m_iCharacterNum == 2))
                return false;
        };
    };

    m_aCharacterInfo[iCursor].m_iLockPlayer = iPlayerNo;
    m_aCharacterInfo[iCursor].m_bLocked = true;

    if (IsCostumeTaken(iCursor, m_aCostumeSelect[iPlayerNo]) && (pPlayerInfo->m_iPage == 0))
        pPlayerInfo->m_aStackCostume[pPlayerInfo->m_iCharacterNum] = m_aCostumeSelect[iPlayerNo];
        
    iCursor += (pPlayerInfo->m_iPage * 4);
    ASSERT(iCursor < PLAYERID::ID_MAX);
    pPlayerInfo->m_aStackPlayerID[pPlayerInfo->m_iCharacterNum++] = GetCharacterID(iCursor);

    
    return true;
};


bool CPlayerSelectWorkPool::PopStackCharacter(int32 iPlayerNo)
{
    ASSERT(iPlayerNo >= 0);
    ASSERT(iPlayerNo < COUNT_OF(m_aPlayerInfo));

    PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[iPlayerNo];

    if (pPlayerInfo->m_iCharacterNum > 0)
    {
        int32 iChrIndex = GetCharacterIndex(pPlayerInfo->m_aStackPlayerID[pPlayerInfo->m_iCharacterNum - 1]);
        
        --pPlayerInfo->m_iCharacterNum;
        pPlayerInfo->m_aStackPlayerID[pPlayerInfo->m_iCharacterNum] = PLAYERID::ID_MAX;
        pPlayerInfo->m_aStackCostume[pPlayerInfo->m_iCharacterNum] = GAMETYPES::COSTUME_NONE;
        
        if (iChrIndex >= 4)
            iChrIndex %= 4;

        if(iChrIndex >= 0)
        {
            m_aCharacterInfo[iChrIndex].m_bLocked = false;
            m_aCharacterInfo[iChrIndex].m_iLockPlayer = -1;
        };

        return true;
    };

    return false;
};


void CPlayerSelectWorkPool::UnselectCharacterSearch(int32 iPlayerNo)
{
    PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[iPlayerNo];

    if (GetTotalCharNum() >= GAMETYPES::PLAYERS_MAX)
        return;

    if (pPlayerInfo->m_iCharacterNum >= pPlayerInfo->m_iCharacterMax)
        return;

    pPlayerInfo->m_iCursorDisplay = pPlayerInfo->m_iCursor;
    
    int32 i = 0;
    do
    {
        pPlayerInfo->m_iCursor = InvClamp(++pPlayerInfo->m_iCursor, 0, COUNT_OF(m_aPlayerInfo) - 1);
        pPlayerInfo->m_CursorAnimDir = PLAYERINFO::ANIMDIR_RIGHT;
        pPlayerInfo->m_fAnimCharChangeCnt = 0.0f;

        int32 iReal = GetRealCursor(iPlayerNo);
        bool bEnable = (iReal < PLAYERID::ID_MAX) && m_aCharacterInfo[iReal].m_bEnable;
        bool bLocked = m_aCharacterInfo[pPlayerInfo->m_iCursor].m_bLocked;

        if (bEnable && !bLocked)
            break;
    } while (++i < 4);
};


bool CPlayerSelectWorkPool::Decide(void)
{
    CGameData::PlayParam().ClearPlayer();

    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
    {
        PLAYERINFO* pPlayerInfo = &m_aPlayerInfo[i];
        
        for (int32 j = 0; j < pPlayerInfo->m_iCharacterNum; ++j)
        {
            if (SceneQA::Faces())
                OUTPUT("[QA] menu player=%d slot=%d selected=%d expected=%d\n",
                    i,j,int(pPlayerInfo->m_aStackPlayerID[j]),SceneQA::FaceRow()*4+j);
            CGameData::PlayParam().AddPlayerCharacter(pPlayerInfo->m_iPlayerNo,
                                                      pPlayerInfo->m_aStackPlayerID[j],
                                                      pPlayerInfo->m_aStackCostume[j]);
        };
    };

    CGameData::Attribute().SetVirtualPad(CController::CONTROLLER_LOCKED_ON_VIRTUAL);

    return true;
};


void CPlayerSelectWorkPool::LimitCheck(void)
{
    int32 iLockedCounter = 0;

    for (int32 i = 0; i < CController::Max(); ++i)
    {
        if (CController::IsLocked(i))
            ++iLockedCounter;
    };

    iLockedCounter = Clamp(iLockedCounter, 0, static_cast<int32>(GAMETYPES::PLAYERS_MAX));

    int32 iSelectMax = GAMETYPES::PLAYERS_MAX;
    if (iLockedCounter)
        iSelectMax = (GAMETYPES::PLAYERS_MAX - (iLockedCounter - 1));        

    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
    {
        while (m_aPlayerInfo[i].m_iCharacterNum > iSelectMax)
            PopStackCharacter(i);

        m_aPlayerInfo[i].m_iCharacterMax = iSelectMax;
    };
};


PLAYERID::VALUE CPlayerSelectWorkPool::GetCharacterID(int32 iCursor) const
{
    ASSERT(iCursor >= 0);
    ASSERT(iCursor < PLAYERID::ID_MAX);

    return static_cast<PLAYERID::VALUE>(iCursor);
};


int32 CPlayerSelectWorkPool::GetCharacterIndex(PLAYERID::VALUE playerId) const
{
    ASSERT(playerId >= 0);
    ASSERT(playerId < PLAYERID::ID_MAX);

    return static_cast<int32>(playerId);
};


CPlayerSelectWorkPool::PLAYERINFO* CPlayerSelectWorkPool::GetPlayerInfo(int32 iPlayerNo)
{
    ASSERT(iPlayerNo >= 0);
    ASSERT(iPlayerNo < COUNT_OF(m_aPlayerInfo));

    return &m_aPlayerInfo[iPlayerNo];
};


int32 CPlayerSelectWorkPool::GetRealCursor(int32 iPlayerNo) const
{
    ASSERT(iPlayerNo >= 0);
    ASSERT(iPlayerNo < COUNT_OF(m_aPlayerInfo));

    return (m_aPlayerInfo[iPlayerNo].m_iCursor + (m_aPlayerInfo[iPlayerNo].m_iPage * 4));
};


int32 CPlayerSelectWorkPool::GetTotalCharNum(void) const
{
    int32 iResult = 0;
    
    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
        iResult += m_aPlayerInfo[i].m_iCharacterNum;

    return iResult;
};


bool CPlayerSelectWorkPool::IsCostumeTaken(int32 iCursor, GAMETYPES::COSTUME Costume) const
{
    SECRETID::VALUE secretId = SECRETID::ID_NONE;

    switch (Costume)
    {
    case GAMETYPES::COSTUME_SAMURAI:
        {
            switch (GetCharacterID(iCursor))
            {
            case PLAYERID::ID_LEO: secretId = SECRETID::ID_HOME_SAMURAI_LEO; break;
            case PLAYERID::ID_RAP: secretId = SECRETID::ID_HOME_SAMURAI_RAP; break;
            case PLAYERID::ID_MIC: secretId = SECRETID::ID_HOME_SAMURAI_MIC; break;
            case PLAYERID::ID_DON: secretId = SECRETID::ID_HOME_SAMURAI_DON; break;
            default: break;
            };
        }
        break;
        
    case GAMETYPES::COSTUME_NEXUS:
        {
            switch (GetCharacterID(iCursor))
            {
            case PLAYERID::ID_LEO: secretId = SECRETID::ID_HOME_NEXUS_LEO; break;
            case PLAYERID::ID_RAP: secretId = SECRETID::ID_HOME_NEXUS_RAP; break;
            case PLAYERID::ID_MIC: secretId = SECRETID::ID_HOME_NEXUS_MIC; break;
            case PLAYERID::ID_DON: secretId = SECRETID::ID_HOME_NEXUS_DON; break;
            default: break;
            };
        }
        break;

    default:
        break;
    };

    if (secretId == SECRETID::ID_NONE)
        return false;

    return CGameData::Record().Secret().IsUnlockedSecret(secretId);
};


bool CPlayerSelectWorkPool::DecideCheck(void) const
{
    int32 iTotalCharacterNum = 0;

    for (int32 i = 0; i < COUNT_OF(m_aPlayerInfo); ++i)
        iTotalCharacterNum += m_aPlayerInfo[i].m_iCharacterNum;

    return (iTotalCharacterNum >= m_nChrMax ? true : false);
};


bool CPlayerSelectWorkPool::IsDecideCheck(void) const
{
    return m_bDecideCheck;
};


bool CPlayerSelectWorkPool::ReturnCheck(void) const
{
    return false;
};


bool CPlayerSelectWorkPool::IsReturnCheck(void) const
{
    return m_bReturnCheck;
};


void CPlayerSelectWorkPool::UpdatePressStartAnim(int32 iPlayerNo)
{
    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    if (pPlayerInfo->m_bAnimPressStartHold)
    {
        float fDuration = ANIM_DURATION_FRAMES(15);
#ifdef TMNT2_BUILD_EU
        fDuration = ANIM_DURATION_FRAMES(24);
#endif /* TMNT2_BUILD_EU */

        pPlayerInfo->m_fAnimPressStartDuration = fDuration;
        pPlayerInfo->m_fAnimPressStartCnt += CScreen::TimerStride();

        if (pPlayerInfo->m_fAnimPressStartCnt >= pPlayerInfo->m_fAnimPressStartDuration)
        {
            pPlayerInfo->m_fAnimPressStartCnt = 0.0f;
            pPlayerInfo->m_bAnimPressStartAlphaIn = !pPlayerInfo->m_bAnimPressStartAlphaIn;
        };
    }
    else
    {
        float fDuration = ANIM_DURATION_FRAMES(12);
#ifdef TMNT2_BUILD_EU
        fDuration = ANIM_DURATION_FRAMES(24);
#endif /* TMNT2_BUILD_EU */
        
        pPlayerInfo->m_fAnimPressStartDuration = fDuration;
        pPlayerInfo->m_fAnimPressStartCnt += CScreen::TimerStride();

        if (pPlayerInfo->m_fAnimPressStartCnt >= pPlayerInfo->m_fAnimPressStartDuration)
            pPlayerInfo->m_bAnimPressStartHold = true;
    };
};


void CPlayerSelectWorkPool::UpdateChrChangeAnim(int32 iPlayerNo)
{
    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    float fDuration = ANIM_DURATION_FRAMES(15);
#ifdef TMNT2_BUILD_EU
    fDuration = ANIM_DURATION_FRAMES(24);
#endif /* TMNT2_BUILD_EU */
    pPlayerInfo->m_fAnimCharChangeDuration = fDuration;

    if (pPlayerInfo->m_iCursorDisplay != pPlayerInfo->m_iCursor)
    {
        if (pPlayerInfo->m_fAnimCharChangeCnt >= pPlayerInfo->m_fAnimCharChangeDuration)
        {
            pPlayerInfo->m_iCursorDisplay = pPlayerInfo->m_iCursor;
        }
        else
        {
            pPlayerInfo->m_fAnimCharChangeCnt += CScreen::TimerStride();
            pPlayerInfo->m_fAnimCharChangeCnt = Clamp(pPlayerInfo->m_fAnimCharChangeCnt,
                                                      pPlayerInfo->m_fAnimCharChangeCnt,
                                                      pPlayerInfo->m_fAnimCharChangeDuration);
        };
    }
    else
    {
        pPlayerInfo->m_fAnimCharChangeCnt = pPlayerInfo->m_fAnimCharChangeDuration;
    };
};


void CPlayerSelectWorkPool::UpdateWakuSelAnim(int32 iPlayerNo)
{    
    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    pPlayerInfo->m_fAnimWakuSelDuration = ANIM_DURATION_FRAMES(30);
    pPlayerInfo->m_fAnimWakuSelCnt += CScreen::TimerStride();

    if (pPlayerInfo->m_fAnimWakuSelCnt >= pPlayerInfo->m_fAnimWakuSelDuration)
    {
        pPlayerInfo->m_fAnimWakuSelCnt = 0.0f;
        pPlayerInfo->m_bAnimWakuSelAlphaIn = !pPlayerInfo->m_bAnimWakuSelAlphaIn;
    };
};


void CPlayerSelectWorkPool::UpdateCursorSelAnim(int32 iPlayerNo)
{
    PLAYERINFO* pPlayerInfo = GetPlayerInfo(iPlayerNo);

    float fDuration = ANIM_DURATION_FRAMES(15);
#ifdef TMNT2_BUILD_EU
    fDuration = ANIM_DURATION_FRAMES(24);    
#endif /* TMNT2_BUILD_EU */
    
    pPlayerInfo->m_fAnimCursorDuration = fDuration;
    pPlayerInfo->m_fAnimCursorCnt += CScreen::TimerStride();

    if (pPlayerInfo->m_fAnimCursorCnt >= pPlayerInfo->m_fAnimCursorDuration)
    {
        pPlayerInfo->m_fAnimCursorCnt = 0.0f;
        pPlayerInfo->m_bAnimCursorAlphaIn = !pPlayerInfo->m_bAnimCursorAlphaIn;
    };
};


/*static*/ CProcess* CCharacterSelectSequence::Instance(void)
{
    return new CCharacterSelectSequence;
};


CCharacterSelectSequence::CCharacterSelectSequence(void)
: CAnim2DSequence("charselect")
, m_pWorkPool(nullptr)
{
    ;
};


CCharacterSelectSequence::~CCharacterSelectSequence(void)
{
    ASSERT(!m_pWorkPool);
};


bool CCharacterSelectSequence::OnAttach(const void* pParam)
{
    CSystem2D::SetLayerDepth(1.01f);

    m_pWorkPool = new CPlayerSelectWorkPool;
    m_pWorkPool->Attach();

#ifdef TMNT2_TRIAL
    CTimeoutProcess::Enable(this, true);
    CTimeoutProcess::Start(this);
#endif /* TMNT2_TRIAL */
    
    CGameData::Attribute().SetInteractive(true);
    
    UnlockAllControllers();
    m_pWorkPool->LimitCheck();
    
#ifdef TMNT2_BUILD_EU
    CDataLoader::Regist(FPATH("Common/Menu/CharacterSelect/CharSelect.lpac"));
    return CAnim2DSequence::OnAttach(FPATH_LANG("Language/English/CharSelect/CharSelect.lpac"));
#else /* TMNT2_BUILD_EU */
    return CAnim2DSequence::OnAttach(FPATH("Common/Menu/CharacterSelect/CharSelect.lpac"));
#endif /* TMNT2_BUILD_EU */
};


void CCharacterSelectSequence::OnDetach(void)
{
    CAnim2DSequence::OnDetach();
    
    CGameData::Attribute().SetInteractive(false);

    if (m_pWorkPool)
    {
        m_pWorkPool->Detach();
        delete m_pWorkPool;
        m_pWorkPool = nullptr;
    };

    CSystem2D::SetLayerDepth(1.0f);
};


void CCharacterSelectSequence::OnMove(bool bRet, const void* pReturnValue)
{
    switch (AnimStep())
    {
    case ANIMSTEP_FADEIN:
        {
            m_pWorkPool->Move();
            
            if (!CScreenFade::IsFading())
                CGameSound::PlayBGM(SDCODE_BGM(12321));
        }
        break;
    
    case ANIMSTEP_DRAW:
        {
            m_pWorkPool->Move();

            if (m_pWorkPool->IsReturnCheck())
            {
                CGameSound::FadeOut(CGameSound::FADESPEED_SLOW);
                CGameSound::PlaySE(SDCODE_SE(4097));
                BeginFadeOut();                
                break;
            };

            if (m_pWorkPool->IsDecideCheck() &&
                CController::GetDigitalTrigger(CController::CONTROLLER_LOCKED_ON_VIRTUAL, CController::DIGITAL_OK) &&
                m_pWorkPool->Decide())
            {
                CGameSound::FadeOut(CGameSound::FADESPEED_SLOW);
                CGameSound::PlaySE(SDCODE_SE(4101));
                BeginFadeOut();
                break;
            };

            if (CController::GetDigitalTrigger(CController::CONTROLLER_UNLOCKED_ON_VIRTUAL, CController::DIGITAL_START))
            {
                if (LockTriggeredController(CController::DIGITAL_START) != -1)
                {
                    m_pWorkPool->LimitCheck();
                    CGameSound::PlaySE(SDCODE_SE(4098));
                };
            }
            else if (CController::GetDigitalTrigger(CController::CONTROLLER_UNLOCKED_ON_VIRTUAL, CController::DIGITAL_OK))
            {
                if (LockTriggeredController(CController::DIGITAL_OK) != -1)
                {
                    m_pWorkPool->LimitCheck();
                    CGameSound::PlaySE(SDCODE_SE(4098));
                };
            };
        }
        break;

    case ANIMSTEP_END:
        {
            if (m_pWorkPool->IsReturnCheck())
                Ret(reinterpret_cast<const void*>(PROCLABEL_SEQ_TITLE));
            else
                Ret();
        }
        break;

    default:
        break;
    };

    CAnim2DSequence::OnMove(bRet, pReturnValue);
};


void CCharacterSelectSequence::OnDraw(void) const
{
    CAnim2DSequence::OnDraw();
    CRenderStateManager::SetDefault();

    if (CAnim2DSequence::IsDrawing())
    {
        m_pWorkPool->Setting();
        m_pWorkPool->Draw();
        CRenderStateManager::SetDefault();
    };
};


void CCharacterSelectSequence::BeginFadeIn(void)
{
#ifdef TMNT2_BUILD_EU
    Animation2D().SetText("CHARSEL_TITLE", CGameText::GetText(GAMETEXT_CHRSEL_TIT));
#else /* TMNT2_BUILD_EU */    
    Animation2D().SetText("#@OK  '@CANCEL", "#@OK  ;@CANCEL");
#endif /* TMNT2_BUILD_EU */
    
    CAnim2DSequence::BeginFadeIn();
};
