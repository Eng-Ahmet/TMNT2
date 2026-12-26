#include "System/PC/PCLan.hpp"
#include <cstdlib>
#include "System/PC/PCOnline.hpp"
#include "PCPhysicalController.hpp"
#include "PCSpecific.hpp"
#include "System/Common/TrainingQA.hpp"
#include "System/Common/SceneQA.hpp"
#include "System/Common/ContinueQA.hpp"

#ifdef _DEBUG
#include "System/Common/Configure.hpp"
#endif /* _DEBUG */

#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <Xinput.h>
#include "PCPad.hpp"
#pragma comment(lib, "xinput9_1_0.lib")


struct JOYSTICKSTATE
{
    GUID                 m_guid;
    DWORD                m_xinput; // zero for DirectInput, otherwise user index + 1
    PCPad::Kind          m_kind;
    PCPad::Sample        m_sample;
    bool                 m_seen;
    IDirectInputDevice8* m_pDevice;
    DIDEVCAPS            m_deviceCaps;
    bool                 m_bVibrationFeature;
    int32                m_numAxes;
    IDirectInputEffect*  m_pVibrationEffect;
};


static JOYSTICKSTATE* s_pads[4]={};
static DWORD s_lastScan=0;
static bool s_rescan=true;
static unsigned s_xinputMask=0;
static unsigned s_localButtons=0, s_padTaps=0;
static bool s_soloStage=false;
static int s_activePad=-1;

static int FreePad()
{
    for (int i=0;i<4;++i)
        if (!s_pads[i]) return i;
    return -1;
}

static void ReleasePad(JOYSTICKSTATE* pad)
{
    if (pad->m_pVibrationEffect)
    {
        pad->m_pVibrationEffect->Stop();
        pad->m_pVibrationEffect->Release();
    }
    if (pad->m_pDevice)
    {
        pad->m_pDevice->Unacquire();
        pad->m_pDevice->Release();
    }
    delete pad;
}

static void Disconnect(int slot)
{
    OUTPUT("[Pad] disconnected slot=%d\n",slot+1);
    ReleasePad(s_pads[slot]);
    s_pads[slot]=nullptr;
    if (s_activePad==slot) s_activePad=-1;
}

static bool XInputMirror(IDirectInputDevice8* device)
{
    if (!s_xinputMask) return false;
    DIPROPGUIDANDPATH path={};
    path.diph.dwSize=sizeof(path);
    path.diph.dwHeaderSize=sizeof(path.diph);
    path.diph.dwHow=DIPH_DEVICE;
    return SUCCEEDED(device->GetProperty(DIPROP_GUIDANDPATH,&path.diph)) &&
        (wcsstr(path.wszPath,L"IG_") || wcsstr(path.wszPath,L"ig_"));
}

static IDirectInput8* s_pDirectInput8 = nullptr;
static class CPCKeyboardController* s_pPCKeyboardController = nullptr;


static inline CPCKeyboardController& KeyboardController(void)
{
    ASSERT(s_pPCKeyboardController);
    return *s_pPCKeyboardController;
};


static inline bool AcquireDevice(IDirectInputDevice8* pDevice)
{
    if (!pDevice) return false;
    // Retry on the next update when focus is lost. Never spin in the frame loop.
    const HRESULT hResult = pDevice->Acquire();

    return SUCCEEDED(hResult);
};


class CPCKeyboardController final : public IPhysicalController
{
private:
    struct DIGITALINFO
    {
        uint32 m_digital;
        int32  m_scancode;
        bool   m_bEnabled;
    };

    struct ANALOGINFO
    {
        CController::ANALOG m_analog;
        bool  m_bOneAxis;
        int32 m_scancodeX;
        int32 m_scancodeY;
        bool  m_bEnabled;
    };

    static const int32 KEYBUFFER_SIZE = 256;
    static const int32 FIXED_DIGITAL_MAX = CController::DIGITAL_NUM;

public:
    CPCKeyboardController(int32 iController);
    virtual ~CPCKeyboardController(void);
    virtual void Close(void) override;
    virtual void Update(void) override;
    virtual bool Start(void);
    void MapDigital(uint32 btn, int32 iDIKey);
    void MapDigitalFixed(uint32 btn, int32 iDIKey);
    void MapAnalog(CController::ANALOG analog, int32 iDIKeyX, int32 iDIKeyY);
    bool IsKeyDown(int32 iDIKey) const;
    bool IsKeyTrigger(int32 iDIKey) const;
    bool IsKeyNotFixed(int32 iDIKey) const;
    int32 GetDownKey(void) const;

private:
    DIGITALINFO          m_aDigitalFixedInfo[FIXED_DIGITAL_MAX];
    DIGITALINFO          m_aDigitalInfo[CController::DIGITAL_NUM];
    ANALOGINFO           m_aAnalogInfo[CController::ANALOG_NUM];
    uint8                m_keybufferCurr[KEYBUFFER_SIZE];
    uint8                m_keybufferPrev[KEYBUFFER_SIZE];
    int32                m_numUsedFixedDigital;
    IDirectInputDevice8* m_pDIDevice;
};


class CPCGamepadController final : public IPhysicalController
{
public:
    CPCGamepadController(int32 iController);
    virtual ~CPCGamepadController(void);
    virtual void Close(void) override;
    virtual void Update(void) override;
private:
    int32 m_iPort;
};


//
// *********************************************************************************
//


CPCKeyboardController::CPCKeyboardController(int32 iController)
: m_numUsedFixedDigital(0)
, m_pDIDevice(nullptr)
{
    std::memset(m_keybufferCurr,0,sizeof(m_keybufferCurr));
    std::memset(m_keybufferPrev,0,sizeof(m_keybufferPrev));
    std::memset(m_aDigitalInfo, 0x00, sizeof(m_aDigitalInfo));
    std::memset(m_aDigitalFixedInfo, 0x00, sizeof(m_aDigitalFixedInfo));
    std::memset(m_aAnalogInfo, 0x00, sizeof(m_aAnalogInfo));

    m_info.m_iPhysicalPort = iController;	
};


CPCKeyboardController::~CPCKeyboardController(void)
{
    if (m_pDIDevice)
    {
        m_pDIDevice->Unacquire();
        m_pDIDevice->Release();
        m_pDIDevice = nullptr;
    };
};


void CPCKeyboardController::Close(void)
{
    if (m_pDIDevice)
    {
        m_pDIDevice->Unacquire();
        m_pDIDevice->Release();
        m_pDIDevice = nullptr;
    };
};


void CPCKeyboardController::Update(void)
{
    Clear();

    bool acquired = AcquireDevice(m_pDIDevice);
    if (!acquired && !Lan::Active() && !TrainingQA::Entities())
    {
        m_info.m_eState = CController::STATE_UNCONNECT;
        IPhysicalController::Update();
        return;
    };

    m_info.m_eState = CController::STATE_CONNECT;

    std::memcpy(m_keybufferPrev, m_keybufferCurr, sizeof(m_keybufferCurr));
    std::memset(m_keybufferCurr, 0x00, sizeof(m_keybufferCurr));
    if (acquired && FAILED(m_pDIDevice->GetDeviceState(sizeof(m_keybufferCurr), m_keybufferCurr)) && !Lan::Active() && !TrainingQA::Entities())
    {
        IPhysicalController::Update();
        return;
    };

    if (TrainingQA::Enabled() && !Lan::Lobby())
    {
        // Use the ordinary menu and input mappings in an isolated runtime.
        std::memset(m_keybufferCurr,0,sizeof(m_keybufferCurr));
        const int scene=SceneQA::Scene(), f=SceneQA::Frame();
        const auto& run=TrainingQA::State();
        auto press=[&](int code,int first,int length=2){
            if (f>=first && f<first+length) m_keybufferCurr[code]=0x80;
        };
        bool local=CConfigure::CheckArg("localqa"), third=CConfigure::CheckArg("thirdqa");
        if (TrainingQA::Entities() && !TrainingQA::Strikes())
        {
            const int tick=TrainingQA::Replay();
            auto key=[&](int code,int first,int length=2) {
                if (tick>=first && tick<first+length) m_keybufferCurr[code]=0x80;
            };
            key(DIK_RIGHT,94,15); key(DIK_J,94,15);
            key(DIK_F,115); key(DIK_U,115);
            key(DIK_D,165); key(DIK_O,165);
            key(DIK_R,205); key(DIK_P,205);
            key(DIK_F5,243);
        }
        if (scene<=1 && run.menu<0 && f%55==30) press(DIK_RETURN,f);
        if (scene==1 && run.menu>=0)
        {
            const bool lanEntry=CConfigure::CheckArg("lanentryqa");
            if (!run.selected)
            {
                press(DIK_DOWN,run.menu+10);
                press(DIK_DOWN,run.menu+24);
                if (lanEntry) press(DIK_DOWN,run.menu+38);
            }
            else press(DIK_F,run.menu+(lanEntry?68:44));
        }
        if (TrainingQA::Catalog() && scene==2 && !TrainingQA::Visits())
        {
            if (!CConfigure::CheckArg("heroqa"))
            {
                press(DIK_D,103);
                press(DIK_RIGHT,122);
            }
            if (TrainingQA::Viewer()) press(DIK_E,158);
            else
            {
                press(DIK_F,155);press(DIK_F,205);
                press(DIK_D,226);press(DIK_F,245);
                press(DIK_R,281);press(DIK_F,303);press(TrainingQA::Gauntlet()?DIK_S:DIK_F,345);
                if (TrainingQA::Gauntlet()) press(DIK_F,391);
            }
        }
        else if (TrainingQA::Catalog() && scene==4)
        {
            press(DIK_RIGHT,137);press(DIK_RIGHT,166);
            press(DIK_NUMPAD6,152);press(DIK_NUMPAD2,171);press(DIK_NUMPAD4,185);
            press(DIK_F,193);press(DIK_F,211);
            if (!TrainingQA::Gauntlet()) press(DIK_ESCAPE,TrainingQA::Viewer()?250:432);
        }
        else if (TrainingQA::Catalog() && scene==2) {}
        else if (TrainingQA::Coop())
        {
            if (scene==2)
            {
                press(DIK_RETURN, 115);
                if (!Lan::Active() || Lan::Players()<4) press(DIK_F, 152);
                if (!Lan::Active() || Lan::Players()==2) press(DIK_F, 183);
                if (f >= 345 && f % 55 == 20) press(DIK_F, f, 1);
            }
            if (scene==4 && f < 120 && f % 30 == 10) press(DIK_F, f, 1);
        }
        else if (scene==2 && TrainingQA::RosterLan())
        {
            press(DIK_D,103);press(DIK_RIGHT,122);
            press(DIK_F,155);press(DIK_RIGHT,175);press(DIK_F,205);
            press(DIK_F,327);
        }
        else if (scene==2 && CConfigure::CheckArg("raceqa"))
        {
            press(DIK_F,125);
            if (Lan::Players()==2)
            {
                press(DIK_RIGHT,175);
                press(DIK_F,205);
                press(DIK_F,260);
                press(DIK_DOWN,295);
            }
            else
            {
                press(DIK_F,170);
                press(DIK_F,205);
                if (Lan::Players()==4) press(DIK_F,245);
                const char* course=std::getenv("TMNT_QA_COURSE");
                if (course && *course>='1' && *course<='5')
                    for (int i=1;i<*course-'0';++i) press(DIK_RIGHT,247+i*14);
            }
            press(DIK_F,327);
        }
        else if (scene==2 && TrainingQA::Jump() && !CConfigure::CheckArg("bossqa"))
        {
            if (CConfigure::CheckArg("ninjaqa")) { press(DIK_D,226); press(DIK_RIGHT,246); }
            press(DIK_F,155); press(DIK_F,205); press(DIK_F,278); press(DIK_F,327);
        }
        else if (scene==2)
        {
            if (!local) press(DIK_UP,105);
            if (third) {press(DIK_RIGHT,117); press(DIK_RIGHT,129);}
            press(DIK_F,155);
            if (local) press(DIK_RIGHT,175);
            press(DIK_F,205);
            if (!local) press(DIK_UP,225);
            if (!local && !third) {press(DIK_RIGHT,237); press(DIK_RIGHT,249);}
            press(DIK_F,278);
            if (local) press(DIK_RIGHT,295);
            if (third) {press(DIK_RIGHT,295); press(DIK_RIGHT,308);}
            press(DIK_F,327);
        }
        if (!TrainingQA::Entities() && !TrainingQA::Catalog() && scene==4 && !run.returned && !TrainingQA::MapSweep() && !TrainingQA::Coop())
        {
            if (TrainingQA::Jump())
            {
                if (!CConfigure::CheckArg("attackqa")) { press(DIK_F1,95); press(DIK_F1,114); }
                press(DIK_SPACE,186); press(DIK_SPACE,204);
                if (!CConfigure::CheckArg("crateqa")) press(DIK_SPACE,326);
                press(DIK_ESCAPE,460);
            }
            else
            {
                if (local && !RemotePlay::Hosting()) { press(DIK_J,115,22); press(DIK_U,145); press(DIK_H,330); }
                if (third) press(DIK_D,12,82);
                press(DIK_F,181); press(DIK_F,195); press(DIK_F,209);
                press(DIK_SPACE,266); press(DIK_F,278);
                press(DIK_F5,385);
                if (!CConfigure::CheckArg("raceqa")) press(DIK_ESCAPE,460);
            }
        }
    }
    else if (SceneQA::Enabled() && !Lan::Lobby())
    {
        // Keep desktop keystrokes out of the isolated replay. Normal play
        // and all other test modes retain the actual DirectInput buffer.
        if (ContinueQA::Enabled()) std::memset(m_keybufferCurr,0,sizeof(m_keybufferCurr));
        // Test the real mappings without sending system-wide input.
        const int scene=SceneQA::Scene(), f=SceneQA::Frame();
        auto press=[&](int code,int first,int length=4){ if (f>=first && f<first+length) m_keybufferCurr[code]=0x80; };
        if (scene==1 && ContinueQA::Enabled())
        {
            const auto& run=ContinueQA::State();
            if (run.menu<0)
            {
                if (f%55==30) m_keybufferCurr[DIK_RETURN]=0x80;
            }
            else if (!run.failed && !run.continued)
            {
                press(DIK_DOWN,run.menu+10,2);
                if (run.highlighted>=0) press(DIK_F,run.highlighted+50,2);
            }
        }
        else
        {
            if (scene<=1 && f%55==30) m_keybufferCurr[DIK_RETURN]=0x80;
            if (scene==1 && f%60==45) m_keybufferCurr[DIK_F]=0x80;
        }
        if (scene==2 && SceneQA::Roster()) {
            // Join P1 before the card sweep even if the title sequence left
            // the controller unassigned. Selection is gated by RosterStart.
            if (ContinueQA::Enabled())
            {
                auto& run=ContinueQA::State();
                if (!run.continued) run.failed=true;
                // Exercise ordinary cursor inputs before the full asset sweep.
                if (run.joined>=0)
                {
                    press(DIK_UP,154,2);
                    press(DIK_RIGHT,174,2);
                    press(DIK_RIGHT,194,2);
                    press(DIK_RIGHT,214,2);
                }
                if (!run.failed && run.joined<0)
                {
                    if (run.enter>=0 && CController::Max()>0 && CController::IsLocked(0))
                    {
                        run.joined=f;
                        OUTPUT("[QA] continue joined=%d player=1\n",f);
                    }
                    else if (f==132 || f==192)
                    {
                        run.enter=f;
                        press(DIK_RETURN,f,1);
                        OUTPUT("[QA] continue enter=%d player=1\n",f);
                    }
                    else if (f>220)
                    {
                        run.failed=true;
                        OUTPUT("[QA] continue failed join=%d\n",f);
                    }
                }
            }
            else
            {
                press(DIK_F,104,2);
                press(DIK_F,154,2);
            }
            const int elapsed=f-SceneQA::RosterStart();
            if(elapsed>0 && f<950 && elapsed%40==5) press(DIK_F,f,1);
            if(elapsed>175 && f<950 && f%75==10) press(DIK_RETURN,f,1);
        } else if (scene==2) {
            press(DIK_UP,76); press(DIK_RIGHT,122); press(DIK_RIGHT,170);
            if(f>220 && f<700 && f%40==25) m_keybufferCurr[DIK_F]=0x80;
            if(f>280 && f<700 && f%75==10) m_keybufferCurr[DIK_RETURN]=0x80;
        }
        if (scene==3 && f<580 && f%65==35) m_keybufferCurr[DIK_F]=0x80;
        if (scene==4 && SceneQA::Faces()) {
            // Advance the stage introduction before collecting the idle poses.
            press(DIK_F,201); press(DIK_F,212); press(DIK_F,223);
        } else if (scene==4 && SceneQA::Roster()){
            press(DIK_F,201);press(DIK_F,212);press(DIK_F,223);
            // From rest, with no camera or movement input. The open-arm cast
            // uses the C animation after the Tengu slash.
            press(DIK_F,368);press(DIK_F,380);press(DIK_F,394);
            press(DIK_F,558,40);
            press(DIK_F,701);press(DIK_F,711);press(DIK_F,721);
        } else if (scene==4){
            press(DIK_F,140); press(DIK_F,149); press(DIK_F,158);
            press(DIK_SPACE,290,9); press(DIK_F,300); press(DIK_R,350);
            press(DIK_D,460,7); press(DIK_D,510,94); press(DIK_S,616,40);
            press(DIK_NUMPAD4,660,54); press(DIK_F,687); press(DIK_F,704); press(DIK_E,775);
        }
    }
    if (Lan::Active())
    {
        unsigned pad=s_localButtons;
        if (TrainingQA::Enabled() && Lan::Guest())
        {
            std::memset(m_keybufferCurr,0,sizeof(m_keybufferCurr));
            int f=SceneQA::Frame();
            auto press=[&](int code,int first,int length=2) {
                if (f>=first && f<first+length) m_keybufferCurr[code]=0x80;
            };
            if (TrainingQA::RosterLan() && SceneQA::Scene()==2)
            {
                press(DIK_D,224);
                press(DIK_F,243); // already selected by P1
                press(DIK_RIGHT,269);
                press(DIK_F,293);
            }
            if (TrainingQA::Coop() && SceneQA::Scene()==2)
            {
                press(DIK_RETURN,210);
                if (Lan::Players()<4) press(DIK_RIGHT,226);
                if (Lan::Players()<4 && Lan::Seat()==2) press(DIK_RIGHT,237);
                press(DIK_F,250);
                press(DIK_F,280);
                if (f>310 && f%40==0) press(DIK_F,f,1);
            }
            if (SceneQA::Scene()==4)
            {
                if (f>=115 && f<137)
                    pad=Lan::Seat()==3?PCPad::Hat(0):Lan::Seat()==4?PCPad::Hat(18000):PCPad::Directions(-30000,0);
                if (f==145 || f==146) pad=PCPad::XboxButtons(0x1000,0,0);
                if (f==330 || f==331) pad=PCPad::XboxButtons(0x2000,0,0);
                if (f==75) pad=PCPad::XboxButtons(0x80,0,0);
                if (f==145) OUTPUT("[Pad] QA guest attack buttons=%x\n",pad);
            }
        }
        Lan::Controls(m_keybufferCurr,sizeof(m_keybufferCurr),pad);
    }
    uint32 digital = 0;
    
    for (int32 i = 0; i < m_numUsedFixedDigital; ++i)
    {
        if (m_aDigitalFixedInfo[i].m_bEnabled && IsKeyDown(m_aDigitalFixedInfo[i].m_scancode))
            digital |= m_aDigitalFixedInfo[i].m_digital;
    };

    for (int32 i = 0; i < COUNT_OF(m_aDigitalInfo); ++i)
    {
        if (m_aDigitalInfo[i].m_bEnabled && IsKeyDown(m_aDigitalInfo[i].m_scancode))
            digital |= m_aDigitalInfo[i].m_digital;
    };

    for (int32 i = 0; i < COUNT_OF(m_aAnalogInfo); ++i)
    {
        if (m_aAnalogInfo[i].m_bEnabled)
        {
            if (m_aAnalogInfo[i].m_bOneAxis)
            {
                if (IsKeyDown(m_aAnalogInfo[i].m_scancodeX))
                    m_info.m_aAnalog[i] = TYPEDEF::SINT16_MAX;
                else
                    m_info.m_aAnalog[i] = 0;
            }
            else
            {
                if (IsKeyDown(m_aAnalogInfo[i].m_scancodeY))
                    m_info.m_aAnalog[i] = TYPEDEF::SINT16_MAX;
                else if (IsKeyDown(m_aAnalogInfo[i].m_scancodeX))
                    m_info.m_aAnalog[i] = TYPEDEF::SINT16_MIN;
            };
        };
    };

    // A pad plugged in during a keyboard-led solo stage can take over P1.
    // Local co-op retains separate ports. LAN has already exchanged this frame.
    if (s_soloStage && !RemotePlay::Hosting() && CController::GetController(m_info.m_iPhysicalPort)==0)
        digital|=s_localButtons;
    if (RemotePlay::Hosting() && !Lan::Active()) digital|=s_localButtons;
    m_info.m_digital = digital;

    IPhysicalController::Update();
};


bool CPCKeyboardController::Start(void)
{
    ASSERT(s_pDirectInput8);

    if (FAILED(s_pDirectInput8->CreateDevice(GUID_SysKeyboard, &m_pDIDevice, NULL)))
        return false;

    if (FAILED(m_pDIDevice->SetDataFormat(&c_dfDIKeyboard)))
        return false;

    if (FAILED(m_pDIDevice->SetCooperativeLevel(CPCSpecific::m_hWnd, DISCL_NONEXCLUSIVE | DISCL_FOREGROUND)))
        return false;

    //
    // NOTE: Uncomment this to return initialization failure if keyboard focus is not on window
    //
    
    /*
    if (!AcquireDevice(m_pDIDevice))
        return false;
    */
    
    for (int32 i = 0; i < COUNT_OF(m_aDigitalInfo); ++i)
    {
        m_aDigitalFixedInfo[i].m_bEnabled = false;
        m_aDigitalFixedInfo[i].m_digital = 0;
        m_aDigitalFixedInfo[i].m_scancode = -1;
    };

    m_numUsedFixedDigital=0;
    uint32 aDigital[] =
    {
        CController::DIGITAL_LUP,
        CController::DIGITAL_LDOWN,
        CController::DIGITAL_LLEFT,
        CController::DIGITAL_LRIGHT,
        CController::DIGITAL_RUP,
        CController::DIGITAL_RDOWN,
        CController::DIGITAL_RLEFT,
        CController::DIGITAL_RRIGHT,
        CController::DIGITAL_SELECT,
        CController::DIGITAL_START,
        CController::DIGITAL_L1,
        CController::DIGITAL_L2,
        CController::DIGITAL_L3,
        CController::DIGITAL_R1,
        CController::DIGITAL_R2,
        CController::DIGITAL_R3,
    };

    for (int32 i = 0; i < COUNT_OF(m_aDigitalInfo); ++i)
    {
        m_aDigitalInfo[i].m_bEnabled = false;
        m_aDigitalInfo[i].m_digital = i<COUNT_OF(aDigital)?aDigital[i]:0;
        m_aDigitalInfo[i].m_scancode = -1;
    };

    for (int32 i = 0; i < COUNT_OF(m_aAnalogInfo); ++i)
    {
        m_aAnalogInfo[i].m_bEnabled = false;
        m_aAnalogInfo[i].m_analog = CController::ANALOG(i);
        m_aAnalogInfo[i].m_bOneAxis = (i >= 0 && i <= 3 ? false : true);
        m_aAnalogInfo[i].m_scancodeX = -1;
        m_aAnalogInfo[i].m_scancodeY = -1;
    };
    
    return true;
};


void CPCKeyboardController::MapDigital(uint32 btn, int32 iDIKey)
{
    for (int32 i = 0; i < COUNT_OF(m_aDigitalInfo); ++i)
    {
        if (m_aDigitalInfo[i].m_digital == btn)
        {
            m_aDigitalInfo[i].m_bEnabled = (iDIKey >= 0);
            m_aDigitalInfo[i].m_scancode = iDIKey;
            return;
        };
    };
};


void CPCKeyboardController::MapDigitalFixed(uint32 btn, int32 iDIKey)
{
    if (iDIKey<0 || iDIKey>=KEYBUFFER_SIZE) return;
    for (int32 i=0;i<m_numUsedFixedDigital;++i)
        if (m_aDigitalFixedInfo[i].m_scancode==iDIKey && m_aDigitalFixedInfo[i].m_digital==btn)
            return;
    if (m_numUsedFixedDigital>=FIXED_DIGITAL_MAX) return;
    
    m_aDigitalFixedInfo[m_numUsedFixedDigital].m_bEnabled = true;
    m_aDigitalFixedInfo[m_numUsedFixedDigital].m_digital = btn;
    m_aDigitalFixedInfo[m_numUsedFixedDigital].m_scancode = iDIKey;
    
    ++m_numUsedFixedDigital;
};


void CPCKeyboardController::MapAnalog(CController::ANALOG analog, int32 iDIKeyX, int32 iDIKeyY)
{
    ASSERT(iDIKeyX >= 0);
    ASSERT(iDIKeyX < KEYBUFFER_SIZE);

    ASSERT(iDIKeyY >= 0);
    ASSERT(iDIKeyY < KEYBUFFER_SIZE);

    ASSERT(analog >= 0);
    ASSERT(analog < CController::ANALOG_NUM);

    for (int32 i = 0; i < COUNT_OF(m_aAnalogInfo); ++i)
    {
        if (m_aAnalogInfo[i].m_analog == analog)
        {
            m_aAnalogInfo[i].m_bEnabled = (iDIKeyX >= 0 && iDIKeyY >= 0);
            m_aAnalogInfo[i].m_scancodeX = iDIKeyX;
            m_aAnalogInfo[i].m_scancodeY = iDIKeyY;
        };
    };
};


bool CPCKeyboardController::IsKeyDown(int32 iDIKey) const
{
    ASSERT(iDIKey >= 0);
    ASSERT(iDIKey < KEYBUFFER_SIZE);

    return ((m_keybufferCurr[iDIKey] & 0x80) != 0);
};


bool CPCKeyboardController::IsKeyTrigger(int32 iDIKey) const
{
    ASSERT(iDIKey >= 0);
    ASSERT(iDIKey < KEYBUFFER_SIZE);

    return ((m_keybufferPrev[iDIKey] & 0x80) == 0) &&
           ((m_keybufferCurr[iDIKey] & 0x80) != 0);
};


bool CPCKeyboardController::IsKeyNotFixed(int32 iDIKey) const
{
    for (int32 i = 0; i < m_numUsedFixedDigital; ++i)
    {
        if (m_aDigitalFixedInfo[i].m_scancode == iDIKey)
            return false;
    };

    return true;
};


int32 CPCKeyboardController::GetDownKey(void) const
{
    for (int32 i = 0; i < KEYBUFFER_SIZE; ++i)
    {
        if (IsKeyDown(i))
            return i;
    };

    return -1;
};


//
// *********************************************************************************
//


CPCGamepadController::CPCGamepadController(int32 iController)
: m_iPort(iController)
{
    m_info.m_iPhysicalPort=iController;
}

CPCGamepadController::~CPCGamepadController(void)
{
    ;
};


void CPCGamepadController::Close(void)
{
    delete this;
};


void CPCGamepadController::Update(void)
{
    Clear();

    JOYSTICKSTATE* pJoystickState=s_pads[m_iPort];
    if (!pJoystickState)
    {
        m_info.m_eState=CController::STATE_UNCONNECT;
        m_info.m_bVibrate=false;
        m_info.m_iVibFrame=0;
        IPhysicalController::Update();
        return;
    }
    m_info.m_eState=CController::STATE_CONNECT;
    const auto& sample=pJoystickState->m_sample;
    const uint32 digital=sample.buttons; // Native stick precision during gameplay, digital conversion in menus.
    m_info.m_aAnalog[CController::ANALOG_LSTICK_X]=int16(sample.leftX);
    m_info.m_aAnalog[CController::ANALOG_LSTICK_Y]=int16(sample.leftY);
    m_info.m_aAnalog[CController::ANALOG_RSTICK_X]=int16(sample.rightX);
    m_info.m_aAnalog[CController::ANALOG_RSTICK_Y]=int16(sample.rightY);
    m_info.m_aAnalog[CController::ANALOG_RUP] 		= (digital & CController::DIGITAL_RUP 	? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_RDOWN] 	= (digital & CController::DIGITAL_RDOWN ? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_RLEFT] 	= (digital & CController::DIGITAL_RLEFT ? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_RRIGHT] 	= (digital & CController::DIGITAL_RRIGHT? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_L1] 		= (digital & CController::DIGITAL_L1 	? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_L2] 		= (digital & CController::DIGITAL_L2 	? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_L3] 		= (digital & CController::DIGITAL_L3 	? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_R1] 		= (digital & CController::DIGITAL_R1 	? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_R2] 		= (digital & CController::DIGITAL_R2 	? TYPEDEF::SINT16_MAX : 0);
    m_info.m_aAnalog[CController::ANALOG_R3] 		= (digital & CController::DIGITAL_R3 	? TYPEDEF::SINT16_MAX : 0);

    if (m_info.m_bVibEnable && pJoystickState->m_pVibrationEffect)
    {
        if (!m_info.m_bVibrate && (m_info.m_iVibFrame > 0))
        {
            if (pJoystickState->m_bVibrationFeature && pJoystickState->m_pVibrationEffect)
            {
                DICONSTANTFORCE constantForce = {};
                constantForce.lMagnitude = static_cast<LONG>(m_info.m_uVibMax);

                LONG direction[2] = { static_cast<LONG>(m_info.m_uVibMax),
                                      static_cast<LONG>(m_info.m_uVibMax) };

                DIEFFECT effect = {};
                effect.dwSize = sizeof(effect);
                effect.dwFlags = DIEFF_CARTESIAN | DIEFF_OBJECTOFFSETS;
                effect.lpEnvelope = nullptr;
                effect.dwStartDelay = 0;
                effect.cbTypeSpecificParams = sizeof(constantForce);
                effect.lpvTypeSpecificParams = &constantForce;
                effect.cAxes = pJoystickState->m_numAxes;
                effect.rglDirection = direction;

                DWORD flags = DIEP_START
                            | DIEP_DIRECTION
                            | DIEP_TYPESPECIFICPARAMS;

                pJoystickState->m_pVibrationEffect->SetParameters(&effect, flags);

                m_info.m_bVibrate = true;
            };
        }
        else if (m_info.m_bVibrate && m_info.m_iVibFrame>0)
        {
            if (!--m_info.m_iVibFrame)
            {
                if (pJoystickState->m_bVibrationFeature && pJoystickState->m_pVibrationEffect)
                    pJoystickState->m_pVibrationEffect->Stop();

                m_info.m_bVibrate = false;
                m_info.m_iVibFrame = 0;
                m_info.m_uVibMax = 0;
            };
        };
    };

    m_info.m_digital = digital;

    IPhysicalController::Update();
};


static BOOL FAR PASCAL EnumAxisCallback(LPCDIDEVICEOBJECTINSTANCE lpObject, LPVOID lpParameter)
{
    JOYSTICKSTATE* pJoystickState = static_cast<JOYSTICKSTATE*>(lpParameter);
    ASSERT(pJoystickState);

    DIPROPRANGE range = {};
    range.lMin = TYPEDEF::SINT16_MIN;
    range.lMax = TYPEDEF::SINT16_MAX;
    range.diph.dwObj = lpObject->dwType;
    range.diph.dwHow = DIPH_BYID;
    range.diph.dwSize = sizeof(range);
    range.diph.dwHeaderSize = sizeof(range.diph);
    
    pJoystickState->m_pDevice->SetProperty(DIPROP_RANGE,&range.diph);
    return DIENUM_CONTINUE;
};


static BOOL FAR PASCAL EnumFeedbackCallback(LPCDIDEVICEOBJECTINSTANCE lpObject, LPVOID lpParameter)
{
    JOYSTICKSTATE* pJoystickState = static_cast<JOYSTICKSTATE*>(lpParameter);
    ASSERT(pJoystickState);

    pJoystickState->m_bVibrationFeature = true;
    if ((lpObject->dwType & DIDFT_FFACTUATOR) != 0)
        ++pJoystickState->m_numAxes;

    return TRUE;
};


static BOOL FAR PASCAL EnumDeviceCallback(LPCDIDEVICEINSTANCE lpDevice, LPVOID)
{
    const DWORD type=GET_DIDEVICE_TYPE(lpDevice->dwDevType);
    if (type!=DI8DEVTYPE_GAMEPAD && type!=DI8DEVTYPE_JOYSTICK &&
        !(lpDevice->wUsagePage==1 && (lpDevice->wUsage==4 || lpDevice->wUsage==5)))
        return DIENUM_CONTINUE;

    for (auto* existing : s_pads)
    {
        if (existing && !existing->m_xinput && IsEqualGUID(existing->m_guid,lpDevice->guidInstance))
        {
            existing->m_seen=!XInputMirror(existing->m_pDevice);
            return DIENUM_CONTINUE;
        }
    }

    int slot=FreePad();
    if (slot<0) return DIENUM_CONTINUE;
    auto* pad=new JOYSTICKSTATE{};
    pad->m_guid=lpDevice->guidInstance;
    pad->m_kind=LOWORD(lpDevice->guidProduct.Data1)==0x054c ?
        PCPad::Kind::PlayStation : PCPad::Kind::Generic;
    pad->m_seen=true;
    if (FAILED(s_pDirectInput8->CreateDevice(pad->m_guid,&pad->m_pDevice,nullptr)))
    {
        ReleasePad(pad);
        return DIENUM_CONTINUE;
    }
    auto* device=pad->m_pDevice;
    pad->m_deviceCaps.dwSize=sizeof(pad->m_deviceCaps);
    if (XInputMirror(device) || FAILED(device->SetDataFormat(&c_dfDIJoystick2)) ||
        FAILED(device->GetCapabilities(&pad->m_deviceCaps)) ||
        FAILED(device->SetCooperativeLevel(CPCSpecific::m_hWnd,DISCL_NONEXCLUSIVE|DISCL_FOREGROUND)))
    {
        ReleasePad(pad);
        return DIENUM_CONTINUE;
    }
    device->EnumObjects(EnumAxisCallback,pad,DIDFT_AXIS);
    // Force feedback is optional. Many USB pads advertise it but reject effects.
    if (pad->m_deviceCaps.dwFlags&DIDC_FORCEFEEDBACK)
    {
        device->EnumObjects(EnumFeedbackCallback,pad,DIDFT_FFACTUATOR|DIDFT_AXIS);
        if (pad->m_numAxes>0 && SUCCEEDED(device->SetCooperativeLevel(CPCSpecific::m_hWnd,DISCL_EXCLUSIVE|DISCL_FOREGROUND)))
        {
            if (pad->m_numAxes>2) pad->m_numAxes=2;
            LONG direction[2]={0,0};
            DWORD axes[2]={DIJOFS_X,DIJOFS_Y};
            DICONSTANTFORCE force={10000};
            DIEFFECT effect={};
            effect.dwSize=sizeof(effect);
            effect.dwFlags=DIEFF_CARTESIAN|DIEFF_OBJECTOFFSETS;
            effect.dwGain=10000;
            effect.dwDuration=INFINITE;
            effect.dwTriggerButton=DIEB_NOTRIGGER;
            effect.cAxes=pad->m_numAxes;
            effect.rgdwAxes=axes;
            effect.rglDirection=direction;
            effect.cbTypeSpecificParams=sizeof(force);
            effect.lpvTypeSpecificParams=&force;
            if (FAILED(device->CreateEffect(GUID_ConstantForce,&effect,&pad->m_pVibrationEffect,nullptr)))
                device->SetCooperativeLevel(CPCSpecific::m_hWnd,DISCL_NONEXCLUSIVE|DISCL_FOREGROUND);
        }
    }
    s_pads[slot]=pad;
    OUTPUT("[Pad] connected slot=%d driver=DirectInput layout=%s buttons=%u axes=%u\n",slot+1,
        pad->m_kind==PCPad::Kind::PlayStation?"PlayStation":"USB",
        unsigned(pad->m_deviceCaps.dwButtons),unsigned(pad->m_deviceCaps.dwAxes));
    return DIENUM_CONTINUE;
}

static void DiscoverPads()
{
    s_xinputMask=0;
    for (DWORD i=0;i<4;++i)
    {
        XINPUT_STATE state={};
        if (XInputGetState(i,&state)!=ERROR_SUCCESS) continue;
        s_xinputMask|=1u<<i;
        bool present=false;
        for (auto* pad:s_pads) if (pad && pad->m_xinput==i+1) present=true;
        const int slot=FreePad();
        if (present || slot<0) continue;
        auto* pad=new JOYSTICKSTATE{};
        pad->m_xinput=i+1;
        pad->m_kind=PCPad::Kind::Xbox;
        s_pads[slot]=pad;
        OUTPUT("[Pad] connected slot=%d driver=XInput index=%u\n",slot+1,unsigned(i));
    }

    for (auto* pad:s_pads) if (pad) pad->m_seen=false;
    if (SUCCEEDED(s_pDirectInput8->EnumDevices(DI8DEVCLASS_GAMECTRL,EnumDeviceCallback,nullptr,DIEDFL_ATTACHEDONLY)))
    {
        for (int i=0;i<4;++i)
            if (s_pads[i] && !s_pads[i]->m_xinput && !s_pads[i]->m_seen)
                Disconnect(i);
    }
}

static int Stick(LONG value)
{
    return value<-32768 ? -32768 : value>32767 ? 32767 :
        (value>-8192 && value<8192) ? 0 : int(value);
}

static bool ReadPad(JOYSTICKSTATE& pad)
{
    auto& out=pad.m_sample;
    if (pad.m_xinput)
    {
        XINPUT_STATE state={};
        if (XInputGetState(pad.m_xinput-1,&state)!=ERROR_SUCCESS) return false;
        const auto& g=state.Gamepad;
        out.buttons=PCPad::XboxButtons(g.wButtons,g.bLeftTrigger,g.bRightTrigger);
        out.leftX=Stick(g.sThumbLX);
        out.leftY=Stick(g.sThumbLY);
        out.rightX=Stick(g.sThumbRX);
        out.rightY=Stick(g.sThumbRY);
        return true;
    }
    auto* device=pad.m_pDevice;
    DIJOYSTATE2 state={};
    state.rgdwPOV[0]=0xffffffffu;
    // Poll can return DI_NOEFFECT on an unacquired, event-driven HID.
    // Retry once on either failure, including after focus changes.
    if (FAILED(device->Poll()) || FAILED(device->GetDeviceState(sizeof(state),&state)))
    {
        if (!AcquireDevice(device)) return false;
        device->Poll();
        if (FAILED(device->GetDeviceState(sizeof(state),&state))) return false;
    }
    out.buttons=PCPad::DirectButtons(state.rgbButtons,pad.m_kind);
    if (pad.m_deviceCaps.dwPOVs) out.buttons|=PCPad::Hat(state.rgdwPOV[0]);
    out.leftX=Stick(state.lX);
    out.leftY=Stick(-1-state.lY);
    out.rightX=Stick(pad.m_kind==PCPad::Kind::PlayStation?state.lZ:state.lRz);
    out.rightY=Stick(-1-(pad.m_kind==PCPad::Kind::PlayStation?state.lRz:state.rglSlider[0]));
    return true;
}

void CPCPhysicalController::DevicesChanged()
{
    s_rescan=true;
}

void CPCPhysicalController::PollPads()
{
    const DWORD now=GetTickCount();
    if (TrainingQA::Enabled()) { s_padTaps=s_localButtons=0; return; }
    if (s_rescan || now-s_lastScan>=3000)
    {
        s_rescan=false;
        s_lastScan=now;
        DiscoverPads();
    }
    const unsigned previous=s_localButtons;
    const bool focused=GetForegroundWindow()==CPCSpecific::m_hWnd;
    s_localButtons=0;
    for (int i=0;i<4;++i)
    {
        auto* pad=s_pads[i];
        if (!pad) continue;
        pad->m_sample={};
        if (!focused) continue;
        if (!ReadPad(*pad))
        {
            if (pad->m_xinput) Disconnect(i);
            continue;
        }
        const unsigned buttons=PCPad::Local(pad->m_sample);
        if (buttons || s_activePad<0) s_activePad=i;
        s_localButtons|=buttons;
    }
    s_padTaps=s_localButtons&~previous;
}

void CPCPhysicalController::SoloStage(bool enabled)
{
    s_soloStage=enabled;
}

bool CPCPhysicalController::MenuTrigger(int32 key)
{
    if (IsKeyTrigger(key)) return true;
    // In a LAN game, only synchronized input may affect menu state.
    if (Lan::Active()) return false;
    switch (key)
    {
    case DIK_RETURN: return (s_padTaps&CController::DIGITAL_START)!=0;
    case DIK_ESCAPE: return (s_padTaps&(CController::DIGITAL_SELECT|CController::DIGITAL_RRIGHT))!=0;
    case DIK_UP:     return (s_padTaps&CController::DIGITAL_LUP)!=0;
    case DIK_DOWN:   return (s_padTaps&CController::DIGITAL_LDOWN)!=0;
    case DIK_LEFT:   return (s_padTaps&CController::DIGITAL_LLEFT)!=0;
    case DIK_RIGHT:  return (s_padTaps&CController::DIGITAL_LRIGHT)!=0;
    case DIK_F:      return (s_padTaps&CController::DIGITAL_RDOWN)!=0;
    case DIK_D:      return (s_padTaps&CController::DIGITAL_RLEFT)!=0;
    case DIK_R:      return (s_padTaps&CController::DIGITAL_RUP)!=0;
    case DIK_E:      return (s_padTaps&CController::DIGITAL_L1)!=0;
    case DIK_S:      return (s_padTaps&CController::DIGITAL_R1)!=0;
    default:         return false;
    }
}

const char* CPCPhysicalController::PadLayout()
{
    const auto* pad=s_activePad<0?nullptr:s_pads[s_activePad];
    if (!pad) return nullptr;
    if (pad->m_kind==PCPad::Kind::Xbox) return "XBOX";
    if (pad->m_kind==PCPad::Kind::PlayStation) return "PS";
    return "USB";
}

// A remote guest is an in-game physical port. No operating-system key
// events are sent. The host keyboard stays on port zero while hosting.
class CRemoteController final : public IPhysicalController
{
public:
    explicit CRemoteController(int port) { m_info.m_iPhysicalPort = port; }
    void Close() override { delete this; }
    void Update() override
    {
        Clear();
        m_info.m_eState = CController::STATE_CONNECT;
        m_info.m_digital = RemotePlay::ReadPad(m_info.m_iPhysicalPort);
        IPhysicalController::Update();
    }
};

/*static*/ int32 CPCPhysicalController::PHYSICALCONTROLLER_MAX = 3;


/*static*/ bool CPCPhysicalController::Initialize(void)
{
    HRESULT hr = DirectInput8Create(GetModuleHandle(NULL),
                                    DIRECTINPUT_VERSION,
                                    IID_IDirectInput8,
                                    reinterpret_cast<LPVOID*>(&s_pDirectInput8), NULL);
    if (SUCCEEDED(hr))
    {
        RemotePlay::Start();
        // Keep physical slots stable across device changes. In a network game
        // physical pads feed this PC's seat, never the remote players' ports.
        const bool remote=RemotePlay::Hosting();
        const int keyboardPort=remote?0:COUNT_OF(s_pads);
        PHYSICALCONTROLLER_MAX=Lan::Active()?4:remote?2:keyboardPort+1;
        s_rescan=true;
        OUTPUT("[Pad] XInput + DirectInput hotplug enabled, keyboard=%d LAN=%d\n",keyboardPort,int(Lan::Active()));
        s_pPCKeyboardController=new CPCKeyboardController(keyboardPort);
        if (s_pPCKeyboardController->Start()) return true;
    };

    if (s_pPCKeyboardController)
    {
        delete s_pPCKeyboardController;
        s_pPCKeyboardController = nullptr;
    };

    if (s_pDirectInput8) s_pDirectInput8->Release();
    s_pDirectInput8 = nullptr;

    return false;
};


/*static*/ void CPCPhysicalController::Terminate(void)
{
    for (int i=0;i<4;++i)
        if (s_pads[i]) Disconnect(i);
    s_localButtons=s_padTaps=0;
    s_soloStage=false;

    if (s_pPCKeyboardController)
    {
        delete s_pPCKeyboardController;
        s_pPCKeyboardController = nullptr;
    };

    if (s_pDirectInput8)
    {
        s_pDirectInput8->Release();
        s_pDirectInput8 = nullptr;
    };
};


/*static*/ IPhysicalController* CPCPhysicalController::Open(int32 iController)
{
    IPhysicalController* pPhysicalController = s_pPCKeyboardController;

    if (KeyboardController().Info().m_iPhysicalPort != iController)
    {
        ASSERT(iController < PHYSICALCONTROLLER_MAX);
        if (RemotePlay::Hosting()) return new CRemoteController(iController);
        pPhysicalController = new CPCGamepadController(iController);
    };

    return pPhysicalController;
};


/*static*/ void CPCPhysicalController::MapDigital(uint32 btn, int32 iDIKey)
{
    if (s_pPCKeyboardController)
        KeyboardController().MapDigital(btn, iDIKey);
};


/*static*/ void CPCPhysicalController::MapDigitalFixed(uint32 btn, int32 iDIKey)
{
    if (s_pPCKeyboardController)
        KeyboardController().MapDigitalFixed(btn, iDIKey);
};


/*static*/ void CPCPhysicalController::MapAnalog(CController::ANALOG analog, int32 iDIKeyX, int32 iDIKeyY)
{
    if (s_pPCKeyboardController)
        KeyboardController().MapAnalog(analog, iDIKeyX, iDIKeyY);
};


/*static*/ bool CPCPhysicalController::IsKeyDown(int32 iDIKey)
{
    if (s_pPCKeyboardController)
        return KeyboardController().IsKeyDown(iDIKey);
    
    return false;
};


/*static*/ bool CPCPhysicalController::IsKeyTrigger(int32 iDIKey)
{
    if (s_pPCKeyboardController)
        return KeyboardController().IsKeyTrigger(iDIKey);

    return false;
};


/*static*/ bool CPCPhysicalController::IsKeyNotFixed(int32 iDIKey)
{
    if (s_pPCKeyboardController)
        return KeyboardController().IsKeyNotFixed(iDIKey);
    
    return false;
};


/*static*/ int32 CPCPhysicalController::GetDownKey(void)
{
    if (s_pPCKeyboardController)
        return KeyboardController().GetDownKey();
    
    return -1;
};


/*static*/ int32 CPCPhysicalController::GetPort(void)
{
    if (s_pPCKeyboardController)
        return KeyboardController().Info().m_iPhysicalPort;
    
    return CController::Max();
};
