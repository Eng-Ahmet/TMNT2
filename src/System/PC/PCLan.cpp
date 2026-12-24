#include "PCLan.hpp"
#include "Game/Component/GameMain/Training.hpp"
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
#include "PCSpecific.hpp"
#include "PCPhysicalControllerKey.hpp"
#include "PCPad.hpp"
#include "System/Common/Configure.hpp"
#include "System/Common/TrainingQA.hpp"
#include <cstdio>
#include <cstring>

namespace Lan
{
    namespace
    {
        HANDLE channel = INVALID_HANDLE_VALUE;
        bool active = false, guest = false, failed = false, show = false, lastTab = false;
        unsigned fps = 0, request = 0, frame = 0, pads[4] = {}, ping = 0, state = 0;
        unsigned Exchange(unsigned tag, unsigned value, void* record=nullptr)
        {
            if (failed) return 0;
            const DWORD message[] = {++request, tag, value, state};
            DWORD n = 0, response[5] = {};
            if (!WriteFile(channel,message,sizeof(message),&n,nullptr) || n != sizeof(message) ||
                (record && !guest && (!WriteFile(channel,record,0x464,&n,nullptr) || n!=0x464)) ||
                !ReadFile(channel,response,sizeof(response),&n,nullptr) || n != sizeof(response) ||
                (record && (!ReadFile(channel,record,0x464,&n,nullptr) || n!=0x464)))
            {
                OUTPUT("[LAN] Link closed at frame=%u request=%u tag=%u state=%08x\n",frame,request,tag,state);
                failed = true;
                return 0;
            }
            ping = response[4];
            if (tag==0) std::memcpy(pads,response,sizeof(pads));
            if (tag!=0 && tag!=3)
                for(unsigned i=1;i<Players();++i) response[0]&=response[i];
            return response[0];
        }
    }

    static bool lobby=false, loaded=false;
    static int exitCode=0;
    static LobbyView view={};
    bool Lobby() { return lobby; }
    void Loaded() { loaded=true; }
    const LobbyView& Rooms() { return view; }
    void Request(int code) { exitCode=code; }
    int ExitCode() { return exitCode ? exitCode : (failed && !lobby && frame ? 44 : 0); }

    // Window messages and input ticks run on the game thread. Do not mix
    // these menu presses with DirectInput, which would toggle Ready twice.
    static unsigned pendingTaps=0,lobbyHeld=0;
    void LobbyKey(unsigned key)
    {
        if (!loaded || !lobby) return;
        const unsigned codes[]={VK_UP,VK_DOWN,VK_RETURN,'F',VK_ESCAPE,'C','R',VK_SPACE};
        for (unsigned i=0;i<COUNT_OF(codes);++i)
            if (key==codes[i]) pendingTaps|=1u<<i;
    }

    static void LobbyTick(unsigned char* scan, unsigned length, unsigned pad)
    {
        static unsigned previousPad=0;
        if (!loaded || failed) { previousPad=pad; std::memset(scan,0,length); return; }
        static unsigned qaFrames=0, qaStable=0, qaState=~0u;
        static bool confirmed=false, joined=false, created=false, started=false;
        unsigned keys=pendingTaps;
        pendingTaps=0;
        std::memset(scan,0,length);
        if (TrainingQA::Enabled())
        {
            // Operate the same UI and discovery path as normal play.
            const bool join=CConfigure::CheckArg("guestqa");
            const unsigned target=CConfigure::CheckArg("fourqa")?4u:CConfigure::CheckArg("threeqa")?3u:2u;
            const unsigned v=view.phase*1000+view.players*100+view.ready*2+(view.count!=0);
            if (qaState!=v) {qaState=v;qaStable=0;}
            ++qaStable;
            // Exercise the same button edges as the lobby, including a held
            // confirm across the readiness transition. No window messages.
            keys=0;
            unsigned xbox=0;
            unsigned char sony[12]={};
            if (view.phase==0 && !join && !created && qaStable>=45) { xbox=0x4000;created=true; }
            if (view.phase==0 && join && view.count && !joined)
            {
                if (qaStable==9) pad=PCPad::Directions(0,-30000);
                if (qaStable==50) { sony[1]=0x80;joined=true; }
            }
            static unsigned hold=0;
            if (view.phase==3 && view.players==target && !confirmed && qaStable>=(join?40u:18u)) {hold=4;confirmed=true;}
            if (hold) { --hold; if (join) sony[1]=0x80; else xbox=0x1000; }
            if (view.phase==3 && !join && view.ready==(1u<<target)-1 && !started && qaStable>=50) { xbox=0x0010;started=true; }
            pad|=PCPad::XboxButtons(xbox,0,0)|PCPad::DirectButtons(sony,PCPad::Kind::PlayStation);
            if (++qaFrames>1400) {OUTPUT("[LAN] Lobby test timeout\n"); Request(1);}
        }
        const unsigned tap=keys|PCPad::LobbyTaps(pad,previousPad);
        unsigned cmd=0,id=0;
        if (tap & (16|128))
        {
            if (view.phase==0) Request(43);
            else cmd=6;
        }
        else if (view.phase==0)
        {
            if (tap&1) view.cursor=view.cursor?view.cursor-1:view.count;
            if (tap&2) view.cursor=(view.cursor+1)%(view.count+1);
            if (tap&32) cmd=1;
            else if (tap&64) cmd=5;
            else if (tap&(4|8))
            {
                cmd=view.cursor?2:1;
                if (view.cursor) id=view.entries[view.cursor-1].id;
            }
        }
        else if (view.phase==3)
        {
            if ((tap&4) && view.role==1 && view.ready==(1u<<view.players)-1) cmd=4;
            else if (tap&8) cmd=3;
            else if ((tap&4) && !(view.ready & (1u<<(view.role-1)))) cmd=3;
        }
        const unsigned selected=view.cursor ? view.entries[view.cursor-1].id : 0;
        DWORD input[]={cmd,id},count=0;
        static_assert(sizeof(LobbyView::Entry)==8,"Room data must match Rust");
        static_assert(offsetof(LobbyView,cursor)==128,"Check the wire layout");
        const unsigned old=view.phase, flags=view.ready, rooms=view.count;
        if (!WriteFile(channel,input,sizeof(input),&count,nullptr) || count!=sizeof(input) ||
            !ReadFile(channel,&view,128,&count,nullptr) || count!=128 || view.count>12 || view.phase>4 ||
            view.players>4 || (view.phase>=3 && (view.role<1 || view.role>view.players || view.players<2)))
        {
            failed=true;
            view={};
            return;
        }
        view.cursor=0;
        for (unsigned i=0;i<view.count;++i)
            if (view.entries[i].id==selected) view.cursor=i+1;
        if (old!=view.phase || flags!=view.ready || rooms!=view.count || cmd)
            OUTPUT("[LAN] lobby phase=%u role=%u ready=%u rooms=%u command=%u\n",view.phase,view.role,view.ready,view.count,cmd);
        if (view.phase==4)
        {
            guest=view.role>1;
            lobby=false;
            lobbyHeld=pad;
            SceneQA::Frame()=0;
            OUTPUT("[LAN] local renderer P%d pipe=1\n",int(view.role));
        }
    }

    bool Start()
    {
        char id[33] = {};
        if (GetEnvironmentVariableA("TMNT_LAN_PIPE",id,sizeof(id)) != 32 ||
            std::strspn(id,"0123456789abcdef") != 32) return false;
        SetEnvironmentVariableA("TMNT_LAN_PIPE",nullptr);
        char name[80];
        std::snprintf(name,sizeof(name),"\\\\.\\pipe\\tmnt-lan-%s",id);
        channel = CreateFileA(name,GENERIC_READ | GENERIC_WRITE,0,nullptr,OPEN_EXISTING,
                              SECURITY_SQOS_PRESENT | SECURITY_IDENTIFICATION,nullptr);
        active = true;
        lobby = true;
        failed = (channel == INVALID_HANDLE_VALUE);
        OUTPUT("[LAN] In-game rooms, pipe=%d\n",int(!failed));
        return true;
    }

    bool Active() { return active; }
    bool Guest() { return guest; }
    bool Failed() { return failed || exitCode!=0; }
    unsigned Players() { return active && !lobby ? view.players : 1; }
    unsigned Seat() { return active && !lobby ? view.role : 1; }
    unsigned Pad(unsigned port) { return port<Players() ? pads[port]&0x2eff : 0; }
    unsigned Ping() { return ping; }
    unsigned Fps() { return fps; }
    unsigned Frame() { return frame; }
    bool Panel() { return show; }
    void Stop()
    {
        if (channel != INVALID_HANDLE_VALUE) CloseHandle(channel);
        channel = INVALID_HANDLE_VALUE;
    }

    // Keep asynchronous loading from changing the number of simulation
    // ticks spent in a loading state. Neither side leaves the barrier early.
    bool Together(unsigned tag, bool ready)
    {
        if (!active || lobby) return ready;
        const unsigned other = Exchange(tag,ready ? 1u : 0u);
        return ready && other == 1;
    }

    void State(unsigned value) { state = value; }

    void Controls(unsigned char* scan, unsigned length, unsigned pad)
    {
        if (lobby) { LobbyTick(scan,length,pad); return; }
        lobbyHeld&=pad;
        pad&=~lobbyHeld;
        if (scan[DIK_F10] & 0x80) { Request(44); return; }
        // Only these in-game actions cross the wire. Tab stays local.
        const int codes[] = {DIK_UP,DIK_DOWN,DIK_LEFT,DIK_RIGHT,DIK_R,DIK_F,DIK_D,DIK_SPACE,
            DIK_ESCAPE,DIK_RETURN,DIK_E,DIK_LSHIFT,DIK_F1,DIK_S,DIK_F2,DIK_F5,
            DIK_NUMPAD8,DIK_NUMPAD2,DIK_NUMPAD4,DIK_NUMPAD6};
        const bool tab = scan[DIK_TAB] != 0 || (pad&CController::DIGITAL_R3);
        if (tab && !lastTab) show = !show;
        lastTab = tab;
        unsigned local = PCPad::Network(pad);
        for (unsigned i=0; i<COUNT_OF(codes); ++i)
            if (scan[codes[i]] & 0x80) local |= 1u << i;
        if (guest) local &= 0x2eff;
        Exchange(0,local);
        unsigned p1 = pads[0];
        // On a rival turn, the choosing guest can browse and confirm their own pick.
        // Both machines combine the same synchronized frame before mapping controls.
        const auto& t=Training::Current();
        if (t.step==Training::Rival && !t.cpu && t.choosing>=1 && t.choosing<4)
            p1 |= pads[t.choosing] & 0x067fu;
        std::memset(scan,0,length);
        for (unsigned i=0; i<COUNT_OF(codes); ++i)
            if ((p1 >> i) & 1) scan[codes[i]] = 0x80;
        static DWORD start=GetTickCount(), frames=0;
        const DWORD now=GetTickCount();
        ++frames;
        if (now-start>=1000)
        {
            fps=(frames*1000+(now-start)/2)/(now-start);
            start=now;
            frames=0;
        }
        if (++frame % 120 == 0)
            OUTPUT("[LAN] frame=%u ping=%u state=%08x P1=%x P2=%x P3=%x P4=%x\n",frame,ping,state,p1,pads[1],pads[2],pads[3]);
    }
}
#include "LanStory.inl"
#endif
