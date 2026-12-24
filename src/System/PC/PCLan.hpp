#pragma once
class CSaveLoadDataBase;

// Up to four local renderers. Only game actions, synchronization checks
// and the shared story record cross the network.
namespace Lan
{
    struct LobbyView
    {
        struct Entry { unsigned id, ms; };
        unsigned phase, id, role, ready, ms, players, notice, count;
        Entry entries[12];
        unsigned cursor;
    };
#if defined(TARGET_PC) && defined(TMNT2_RWDRV_D3D9)
    bool Lobby();
    void LobbyKey(unsigned key);
    void Loaded();
    const LobbyView& Rooms();
    void Request(int code);
    int ExitCode();
    bool Start();
    bool Active();
    bool Guest();
    bool Failed();
    void Stop();
    bool Together(unsigned tag, bool ready);
    void State(unsigned value);
    void Controls(unsigned char* scan, unsigned length, unsigned pad);
    unsigned Pad(unsigned port);
    unsigned Players();
    unsigned Seat();
    bool LoadStory(CSaveLoadDataBase* file=nullptr);
    bool SaveStory();
    int SaveStatus();
    unsigned Ping();
    unsigned Fps();
    unsigned Frame();
    bool Panel();
#else
    inline bool Lobby() { return false; }
    inline void LobbyKey(unsigned) {}
    inline void Loaded() {}
    inline const LobbyView& Rooms() { static const LobbyView empty={}; return empty; }
    inline void Request(int) {}
    inline int ExitCode() { return 0; }
    inline bool Start() { return false; }
    inline bool Active() { return false; }
    inline bool Guest() { return false; }
    inline bool Failed() { return false; }
    inline void Stop() {}
    inline bool Together(unsigned, bool ready) { return ready; }
    inline void State(unsigned) {}
    inline void Controls(unsigned char*, unsigned, unsigned) {}
    inline unsigned Pad(unsigned) { return 0; }
    inline unsigned Players() { return 1; }
    inline unsigned Seat() { return 1; }
    inline bool LoadStory(CSaveLoadDataBase* =nullptr) { return false; }
    inline bool SaveStory() { return false; }
    inline int SaveStatus() { return 0; }
    inline unsigned Fps() { return 0; }
    inline unsigned Ping() { return 0; }
    inline unsigned Frame() { return 0; }
    inline bool Panel() { return false; }
#endif
}
