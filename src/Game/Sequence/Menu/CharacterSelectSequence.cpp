#include "System/PC/PCLan.hpp"
#include "System/PC/PCOnline.hpp"
#include "Game/Component/GameMain/TrainingMaps.hpp"
#include "Game/Component/GameMain/TrainingProgress.hpp"
#include "Game/Component/GameMain/StageInfo.hpp"
#ifdef TARGET_PC
#include "System/PC/PCPhysicalController.hpp"
#include "System/PC/PCPhysicalControllerKey.hpp"
#endif
#include "CharacterSelectSequence.hpp"
#include "ShredderPortraitData.hpp"
#include "PortraitFrame.hpp"
#include "CustomCharSelectData.hpp"
#include "Game/Component/GameMain/TrainingArtwork.hpp"
#include "System/Common/SceneQA.hpp"
#include "System/Common/TrainingQA.hpp"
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
    RwTexture*          m_trainingMaps = nullptr;
    RwTexture*          m_entitySheet = nullptr;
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
        m_aCharacterInfo[i].m_bEnable = (Training::Current().Selecting() || SceneQA::Faces())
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
    if (m_trainingMaps) RwTextureDestroy(m_trainingMaps);
    if (m_entitySheet) RwTextureDestroy(m_entitySheet);
    m_entitySheet=nullptr;
    m_trainingMaps = nullptr;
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
                if (TrainingQA::Coop()) OUTPUT("[OnlineQA] P%d selected %d\n", i+1, pPlayerInfo->m_iCharacterNum);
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

    const auto& t = Training::Current();
    if (t.step != Training::Off)
    {
        const bool picking = t.step == Training::Fighter || t.step == Training::Rival;
        const int cursor = t.step == Training::Fighter ? t.fighter : t.rival;
        const float oldHeight = CGameFont::GetHeight();
        auto text = [](const char* str, float x, float y, float h, float limit, bool gold)
        {
            float width = CGameFont::GetStringWidth(str, h);
            if (width > limit) { h *= limit / width; width = limit; }
            CGameFont::SetHeight(h);
            CGameFont::SetRGBA(12, 9, 18, 245);
            CGameFont::Show(str, x-width/2+1.5f, y+2.f);
            CGameFont::SetRGBA(255, gold ? 219 : 255, gold ? 63 : 255, 255);
            CGameFont::Show(str, x-width/2, y);
        };
        auto banner = [&](float y, float height, bool reverse=false)
        {
            m_sprite.ResetUV();
            if (reverse) m_sprite.SetUV(1.f,0.f,0.f,1.f);
            m_sprite.SetTexture(m_pTextureWindow);
            m_sprite.SetOffset(.5f,.5f);
            m_sprite.SetRGBA(255,255,255,255);
            m_sprite.Move(0,y);
            m_sprite.Resize(CSprite::m_fVirtualScreenW,height);
            m_sprite.Draw();
            m_sprite.ResetUV();
        };
        auto card=[&](int id,float x,float y,float width,float height,bool selected)
        {
            const int tile=id-Training::FighterCount;
            if (tile<0 || tile>=Training::EntityCount) return;
            m_sprite.SetOffset(.5f,.5f);
            m_sprite.ResetUV();
            if (m_entitySheet)
            {
                // Share the menu backdrop and preserve the model's aspect.
                const float sx=float(CScreen::Width())/CSprite::m_fVirtualScreenW;
                const float sy=float(CScreen::Height())/CSprite::m_fVirtualScreenH;
                const float ratio=(382.f/446.f)*sy/sx;
                const float h=Min(height,width/ratio);
                const float u=float((tile%10)*384),v=float((tile/10)*448);
                m_sprite.SetTexture(m_entitySheet);
                m_sprite.SetUV((u+1)/3840,(v+1)/3584,(u+383)/3840,(v+447)/3584);
                m_sprite.Resize(h*ratio,h);
                m_sprite.SetRGBA(3,12,25,142);
                m_sprite.Move(x+.85f*sy/sx,y+1.4f);
                m_sprite.Draw();
                m_sprite.SetRGBA(255,255,255,255);
                m_sprite.Move(x,y);
                m_sprite.Draw();
                m_sprite.ResetUV();
                if (selected && width<=52.f)
                    text(">",x-width*.5f+2.f,y,13,9,true);
            }
            else text(Training::Name(id),x,y,15,width,false);
        };
        if (t.formation || t.reward)
        {
            banner(-170,80);
            text(t.reward?"CHALLENGE CLEARED":"THE EMBER COURT",0,-167,26,480,true);
            banner(-8,232);
            if (t.reward)
            {
                for (int i=0;i<3;++i)
                {
                    auto choice=t;
                    choice.rewardIndex=i;
                    const float x=(i-1)*164.f;
                    card(choice.RewardPick(),x,-24,128,149,i==t.rewardIndex);
                    text(Training::Name(choice.RewardPick()),x,83,15,145,i==t.rewardIndex);
                }
                text("CHOOSE A CHAMPION FOR THIS TRAINING SESSION",0,139,14,496,true);
            }
            else
            {
                for (int i=0;i<12;++i)
                {
                    const int id=Training::FindEnemy(Training::Lineup[i]);
                    const float x=(i%6-2.5f)*87.f,y=i<6?-68.f:44.f;
                    card(id,x,y,69,80,i==0);
                    char wave[12];
                    std::snprintf(wave,sizeof(wave),"%02d",i+1);
                    text(Training::Family(id)==Training::Family(t.fighter)?"SKIP":wave,x,y+54,11,67,false);
                }
                text("12 WAVES     /     WIN A CHAMPION",0,139,16,480,true);
            }
            banner(184,52);
            text(t.reward?"LEFT / RIGHT    SELECT      F   CLAIM":"F   START GAUNTLET      ESC   BACK",0,190,14,505,false);
            CGameFont::SetHeight(oldHeight);
            CGameFont::SetRGBA(255,255,255,255);
            CSprite::PopRenderStates();
            return;
        }
        const auto* entity=picking?Training::Entry(cursor):nullptr;
        if (entity)
        {
            int rank=0,total=0;
            for (int id=Training::FighterCount;id<Training::Total;++id)
                if (t.Filtered(id)) {++total;if (id==cursor) rank=total;}
            banner(12,346,true);
            card(cursor,-149,-17,168,196,true);
            char line[116];
            std::snprintf(line,sizeof(line),"%s    /    %02d OF %02d",Training::Group(t.group),rank,total);
            text(line,112,-89,14,260,false);
            text(entity->name,112,-57,25,284,true);
            std::snprintf(line,sizeof(line),"%s     /     %s     /     %s",entity->group,entity->style,entity->stage);
            text(line,112,-31,13,280,false);
            if (*entity->light)
                std::snprintf(line,sizeof(line),"F   %s       D   %s       R   %s",entity->light,entity->heavy,entity->special);
            else std::snprintf(line,sizeof(line),"ESCORT   /   EVASION ONLY");
            text(line,112,-3,15,277,true);
            text("E   VIEW MOTIONS",112,24,14,266,false);
            const bool boss=Training::Matches(cursor,1) || Training::Matches(cursor,6);
            const bool earned=Training::Earned(cursor) || cursor==t.prize;
            text(earned?"CHAMPION UNLOCKED":boss?"FREE TRAINING   /   CHAMPION LOCKED":"FREE TRAINING",112,57,14,265,earned);
            const int radius=Min(4,(total-1)/2);
            auto copy=t;
            if (radius) copy.Browse(-radius);
            for (int i=-radius;i<=radius;++i)
            {
                card(copy.Cursor(),i*57.f,116,i?44.f:52.f,i?51.f:61.f,!i);
                copy.Browse(1);
            }
        }
        else
        for (int i=0; i<4; ++i)
        {
            if (!picking && (i==1 || i==2)) continue;
            const int id = picking ? cursor/4*4+i : (i==0 ? t.fighter : t.rival);
            if (Training::Entry(id))
            {
                auto& info=m_aPlayerInfo[i];
                info.m_state=PLAYERINFO::STATE_ACTIVE;
                info.m_iCursor=info.m_iCursorDisplay=i;
                info.m_iPage=0;
                m_panels[i]=PortraitFrame::Column(15,i);
                DrawBg(i,false);
                card(id,m_panels[i].Center(),0,82,191,false);
                DrawWaku(i);
                text(Training::Name(id),m_panels[i].x,148,17,118,true);
                continue;
            }
            auto& info = m_aPlayerInfo[i];
            info.m_state = PLAYERINFO::STATE_ACTIVE;
            info.m_iCursor = info.m_iCursorDisplay = id%4;
            info.m_iPage = id/4;
            m_panels[i] = PortraitFrame::Column(15,i);
            DrawBg(i,false);
            DrawChr(i);
            DrawWaku(i);
            if (picking && cursor==id) DrawIcon(i);
            text(Training::Name(id),m_panels[i].x,148,17,118,picking && cursor==id);
        }
        banner(-172,86);
        const char* heading = t.step==Training::Fighter ? "1 / 4    YOUR FIGHTER" :
            t.step==Training::Control ? "2 / 4    OPPONENT" :
            t.step==Training::Rival ? (t.cpu ? "3 / 4    CPU FIGHTER" : "3 / 4    PLAYER 2 FIGHTER") :
            "4 / 4    TRAINING ARENA";
        const bool race=t.step==Training::Arena && CStageInfo::IsRideStage(Training::Map(t.arena).stage);
        char raceTitle[48];
        if (race) heading=t.cpu && !Lan::Active() ? "SOLO COIN RUN" : "COIN RACE";
        if (t.seats>2 && picking)
        {
            std::snprintf(raceTitle,sizeof(raceTitle),"COIN RACE    /    PLAYER %d",t.step==Training::Fighter?1:t.choosing+1);
            heading=raceTitle;
        }
        if (t.champions && t.step==Training::Fighter) heading="CHAMPIONS    /    EARNED FORMS";
        if (t.seats==2 && t.step==Training::Fighter && !Lan::Active() && !RemotePlay::Hosting())
            text(t.champions?"S   FREE PLAY":"S   CHAMPIONS",235,-164,12,134,false);
        text(heading,0,-163,21,322,true);
        if (!picking)
        {
            if (t.step==Training::Control)
            {
                text(t.cpu ? "- CPU -" : "CPU",0,-28,24,222,t.cpu);
                text(Lan::Active() ? "LAN P2" : RemotePlay::Hosting() ? "ONLINE P2" : t.cpu ? "PLAYER 2" : "- PLAYER 2 -",0,23,24,230,!t.cpu);
                text(t.cpu ? "COMPUTER" : Lan::Active() ? "LAN MATCH" : RemotePlay::Hosting() ? "REMOTE MATCH" : "LOCAL MATCH",0,72,15,230,false);
            }
            else
            {
                char page[40];
                if (t.seats>2)
                {
                    int number=0,total=0;
                    for (int i=0;i<Training::ArenaCount;++i)
                        if (CStageInfo::IsRideStage(Training::Map(i).stage))
                        {
                            ++total;
                            if (i==t.arena) number=total;
                        }
                    std::snprintf(page,sizeof(page),"TRACK   %02d / %02d",number,total);
                    // The outside panels show P1 and the last rider.
                    for (int i=1;i<t.seats-1;++i)
                    {
                        char middle[32];
                        std::snprintf(middle,sizeof(middle),"P%d   %s",i+1,Training::Name(t.riders[i]));
                        text(middle,(i-(t.seats-1)*.5f)*140.f,148,13,127,true);
                    }
                }
                else std::snprintf(page, sizeof(page), "MAP   %02d / %02d", t.arena+1, Training::ArenaCount);
                text(page, 0, -89.f, 15.f, 198.f, false);
                if (m_trainingMaps)
                {
                    m_sprite.ResetUV();
                    m_sprite.SetTexture(m_pTextureWindow);
                    m_sprite.SetRGBA(255,255,255,255);
                    m_sprite.SetOffset(.5f,.5f);
                    m_sprite.Move(0,-5);
                    m_sprite.Resize(232,134);
                    m_sprite.Draw();
                    const float u = (t.arena%8)*384.f, v = (t.arena/8)*216.f;
                    m_sprite.SetTexture(m_trainingMaps);
                    m_sprite.SetUV((u+1)/3072.f, (v+1)/1944.f, (u+383)/3072.f, (v+215)/1944.f);
                    m_sprite.Resize(224,126);
                    m_sprite.Draw();
                    m_sprite.ResetUV();
                }
                text(Training::Map(t.arena).name, 0, 93.f, 20.f, 225.f, true);
            }
        }
        banner(184,52);
        const char* help = picking ? "LEFT / RIGHT   FIGHTER     UP / DOWN   PAGE     F   OK     ESC   BACK" :
            t.step==Training::Control ? "ARROWS   SELECT      F   OK      ESC   BACK" :
            "LEFT / RIGHT   MAP    UP / DOWN   PAGE    F   START    ESC   BACK";
        if (picking && t.seats==2) help=entity?
            "D  HEROES     R  FILTER     ARROWS  BROWSE     F  OK     ESC  BACK":
            "D  ALL ENTITIES    E  VIEW MOTIONS    ARROWS  BROWSE    F  OK    ESC  BACK";
        if (entity && !Lan::Active() && !RemotePlay::Hosting())
            text("/  SEARCH",-241,-164,13,121,false);
        if (race) help="MOST COINS WINS     LEFT / RIGHT   TRACK     F   START     ESC   BACK";
        if (race && Lan::Active() && t.cpu) help="CHOOSE LAN P2 FOR A NETWORK RACE     ESC   BACK";
        else if (race && (t.fighter>=8 || (!t.cpu && t.rival>=8))) help="SELECT ORIGINAL RIDERS ON PAGES 1 OR 2     ESC   BACK";
        if (t.step==Training::Rival && t.Taken(cursor)) help="ALREADY SELECTED     CHOOSE ANOTHER FIGHTER";
        if (t.step==Training::Fighter && t.champions && !Training::Earned(t.fighter) && t.fighter!=t.prize)
            help="LOCKED     CHOOSE AN EARNED FORM OR PRESS S FOR FREE PLAY";
        if (t.step==Training::Arena && t.cpu && !Lan::Active() && !RemotePlay::Hosting() && Training::ChallengeOpen())
            text("S   SECRET GAUNTLET",0,135,15,212,true);
        char search[86];
        if (t.searching)
        {
            std::snprintf(search,sizeof(search),"FIND  %s_     ENTER  DONE    ESC  CLEAR",t.query);
            help=search;
        }
        text(help,0,190,14,566,false);
        CGameFont::SetHeight(oldHeight);
        CGameFont::SetRGBA(255,255,255,255);
        CSprite::PopRenderStates();
        return;
    }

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
            if (!m_aCharacterInfo[GetRealCursor(iPlayerNo)].m_bLocked)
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
#ifdef TARGET_PC
        const auto& selected=PortraitFrame::edition;
#else
        const auto& selected=PortraitFrame::full[id];
#endif
        const auto& art=full ? selected :
                        custom>=0 && !external ? PortraitFrame::fallback[custom] : PortraitFrame::roster[id];
        auto box=PortraitFrame::Fit(art,sx,sy,panel.scale);
#ifdef TARGET_PC
        if (full && Training::Current().Selecting()) box=PortraitFrame::TrainingFit(sx,sy);
#endif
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

        // A costume shares its fighter identity across local and network seats.
        if (m_aCharacterInfo[i+4*m_aPlayerInfo[iPlayerNo].m_iPage].m_bLocked)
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

    if (m_aCharacterInfo[GetRealCursor(iPlayerNo)].m_bLocked)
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
    
    if (Training::Current().Selecting())
    {
        if (!m_trainingMaps) m_trainingMaps=Training::ReadSheet("../assets/training/maps.png",3072,1944);
        if (!m_entitySheet) m_entitySheet=Training::Portraits();
        OUTPUT("[Training] preview sheet loaded=%d\n",int(m_trainingMaps!=nullptr));
        OUTPUT("[Training] roster sheet loaded=%d\n",int(m_entitySheet!=nullptr));
    }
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

    const int slot = GetRealCursor(iPlayerNo);
    if (slot < 0 || slot >= PLAYERID::ID_MAX || !m_aCharacterInfo[slot].m_bEnable ||
        m_aCharacterInfo[slot].m_bLocked)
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

    m_aCharacterInfo[slot].m_iLockPlayer = iPlayerNo;
    m_aCharacterInfo[slot].m_bLocked = true;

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
        bool bLocked = !bEnable || m_aCharacterInfo[iReal].m_bLocked;

        if (bEnable && !bLocked)
            break;
    } while (++i < 4);
};


bool CPlayerSelectWorkPool::Decide(void)
{
    bool taken[PLAYERID::ID_MAX]={};
    for (const auto& seat:m_aPlayerInfo)
        for (int j=0;j<seat.m_iCharacterNum;++j)
        {
            const int id=seat.m_aStackPlayerID[j];
            if (id<0 || id>=PLAYERID::ID_MAX || taken[id]) return false;
            taken[id]=true;
        }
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

    if (Lan::Active())
        for (unsigned i=0;i<Lan::Players();++i)
            if (!m_aPlayerInfo[i].m_iCharacterNum) return false;
    return (iTotalCharacterNum >= m_nChrMax);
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

    m_trainingCancelled = false;
    RemotePlay::AllowInput(!Training::Current().Selecting());
    m_pWorkPool = new CPlayerSelectWorkPool;
    m_pWorkPool->Attach();

#ifdef TMNT2_TRIAL
    CTimeoutProcess::Enable(this, true);
    CTimeoutProcess::Start(this);
#endif /* TMNT2_TRIAL */
    
    CGameData::Attribute().SetInteractive(true);
    
    UnlockAllControllers();
    if (Training::Current().Selecting()) CController::Lock(0);
    else if (Lan::Active())
        for(unsigned i=0; i<Lan::Players(); ++i) CController::Lock(i);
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
    RemotePlay::AllowInput(false);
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
            if (!Training::Current().Selecting()) m_pWorkPool->Move();
            
            if (!CScreenFade::IsFading())
                CGameSound::PlayBGM(SDCODE_BGM(12321));
        }
        break;
    
    case ANIMSTEP_DRAW:
        {
#ifdef TARGET_PC
            auto& t = Training::Current();
            if (t.Selecting())
            {
                auto tap = CPCPhysicalController::MenuTrigger;
                auto key = [](int mask) {
                    if (CController::GetDigitalTrigger(0,mask)) return true;
                    return !RemotePlay::Hosting() &&
                        CController::GetDigitalTrigger(CController::CONTROLLER_UNLOCKED_ON_VIRTUAL,mask);
                };
                const bool picking=t.step==Training::Fighter || t.step==Training::Rival;
                const bool catalog=picking && Training::Entry(t.Cursor());
                const bool local=!Lan::Active() && !RemotePlay::Hosting();
                if (TrainingQA::Gauntlet() && !Training::ChallengeOpen())
                    CGameData::Record().Area().SetAreaCleared(Training::GauntletGate,CAreaRecord::CLEAR_ROOT_A);
                const bool canPlay=!t.champions || Training::Earned(t.fighter) || t.fighter==t.prize;
                auto launch=[&](){
                    CGameData::Attribute().SetVirtualPad(CController::CONTROLLER_LOCKED_ON_VIRTUAL);
                    CGameSound::FadeOut(CGameSound::FADESPEED_SLOW);
                    BeginFadeOut();
                };
                if (t.reward)
                {
                    if (tap(DIK_LEFT)) t.rewardIndex=(t.rewardIndex+2)%3;
                    if (tap(DIK_RIGHT)) t.rewardIndex=(t.rewardIndex+1)%3;
                    if (tap(DIK_RETURN) || key(CController::DIGITAL_OK))
                    {
                        t.prize=t.RewardPick();
                        t.fighter=t.prize;
                        t.champions=true;
                        t.reward=false;
                        t.step=Training::Fighter;
                        t.group=0;
                        t.ClearSearch();
                    }
                }
                else if (t.formation)
                {
                    if (tap(DIK_ESCAPE) || key(CController::DIGITAL_CANCEL)) t.formation=false;
                    else if (tap(DIK_RETURN) || key(CController::DIGITAL_OK)) { t.StartChallenge();launch(); }
                }
                else if (t.searching && catalog)
                {
                    // Controller face buttons must never type letters into search.
                    if (tap(DIK_ESCAPE)) t.ClearSearch();
                    else if (tap(DIK_RETURN)) t.searching=false;
                    else if (tap(DIK_BACK)) t.Search(0);
                    else
                    {
                        const int letters[]={DIK_A,DIK_B,DIK_C,DIK_D,DIK_E,DIK_F,DIK_G,DIK_H,DIK_I,
                            DIK_J,DIK_K,DIK_L,DIK_M,DIK_N,DIK_O,DIK_P,DIK_Q,DIK_R,DIK_S,DIK_T,
                            DIK_U,DIK_V,DIK_W,DIK_X,DIK_Y,DIK_Z,DIK_SPACE};
                        for(int i=0;i<27;++i) if(CPCPhysicalController::IsKeyTrigger(letters[i])) t.Search(i==26?' ':char('A'+i));
                    }
                }
                else if (picking && t.seats==2 && tap(DIK_D)) t.ToggleCatalog();
                else if (catalog && tap(DIK_R))
                {
                    t.ClearSearch(); t.group=(t.group+1)%8;
                    if (!Training::Matches(t.Cursor(),t.group)) t.Browse(1);
                }
                else if (catalog && local && tap(DIK_SLASH))
                {
                    t.group=0;t.ClearSearch();t.searching=true;
                }
                else if (picking && t.seats==2 && tap(DIK_E)) {t.Preview();launch();}
                else if (local && t.step==Training::Fighter && tap(DIK_S)) t.champions=!t.champions;
                else if (local && t.step==Training::Arena && t.cpu && tap(DIK_S) && Training::ChallengeOpen() && canPlay)
                {
                    t.formation=true;
                }
                else if (tap(DIK_ESCAPE) || key(CController::DIGITAL_CANCEL))
                {
                    t.Back();
                    if (t.step==Training::Off) { m_trainingCancelled=true; BeginFadeOut(); }
                    CGameSound::PlaySE(SDCODE_SE(4097));
                }
                else if (tap(DIK_RETURN) || key(CController::DIGITAL_OK))
                {
                    CGameSound::PlaySE(SDCODE_SE(4098));
                    if (t.step==Training::Arena && CStageInfo::IsRideStage(Training::Map(t.arena).stage) &&
                        ((Lan::Active() && t.cpu) || t.fighter>=8 || (!t.cpu && t.rival>=8))) break;
                    if (t.step==Training::Fighter && !canPlay) break;
                    const bool start=t.Confirm();
                    if (t.seats>2 && t.step==Training::Arena)
                        while (!CStageInfo::IsRideStage(Training::Map(t.arena).stage)) t.Cycle(1);
                    if (start) launch();
                }
                else
                {
                    int delta = key(CController::DIGITAL_LLEFT) ? -1 : key(CController::DIGITAL_LRIGHT) ? 1 :
                                key(CController::DIGITAL_LUP) ? -4 : key(CController::DIGITAL_LDOWN) ? 4 : 0;
                    if (delta)
                    {
                        if (t.seats>2 && t.step==Training::Arena)
                        {
                            do { t.Cycle(delta>0?1:-1); } while (!CStageInfo::IsRideStage(Training::Map(t.arena).stage));
                        }
                        else t.Cycle(delta);
                        CGameSound::PlaySE(SDCODE_SE(4100));
                    }
                }
                break;
            }
#endif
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
            if (m_trainingCancelled || m_pWorkPool->IsReturnCheck())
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
