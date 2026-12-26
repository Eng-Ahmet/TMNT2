#pragma once
#include "EntityCatalog.hpp"

// A session is owned by the title -> character select -> normal stage route.
// No training data is serialized with the player's campaign.
namespace Training
{
    constexpr int ArenaCount = 68;
    constexpr int Lineup[]={1,11,51,62,70,74,75,82,80,84,89,90};
    constexpr float CourtHeight=.96f, CourtRadius=17.f;
    constexpr int MaxHP = 1000;
    enum Step { Off, Fighter, Control, Rival, Arena, Playing, Racing };

    // Use the ordinary jump button. The controller still owns windup,
    // takeoff, air steering, second-jump eligibility and collision.
    struct Pursuit
    {
        float nextJump=0.f;
        bool ascending=false;
        static bool Mobile(int mode) { return mode==0 || mode==2 || mode==4 || mode==5; }
        static bool CanJump(const Entity* e)
        {
            return !e || (!e->rooted && (e->flying || *e->jump));
        }
        bool TakeOff(float now,float distance2,float rise,bool obstacle)
        {
            if (now<nextJump || (!obstacle && (distance2>3.7f*3.7f || rise<.62f))) return false;
            nextJump=now+1.05f;
            ascending=true;
            return true;
        }
        bool JumpAgain(float rise,float speedY,bool enabled)
        {
            if (!ascending || !enabled || rise<.55f || speedY>1.3f || speedY< -1.6f) return false;
            ascending=false;
            return true;
        }
    };

    struct Session
    {
        Step step = Off;
        int fighter = 0, rival = 1, arena = 0;
        bool cpu = true;
        int seats=2, choosing=1;
        int riders[4]={0,1,2,3};
        int group=0, behavior=0, lastBrowse=FighterCount;
        int lastDamage[2]={},combo[2]={},chain[2]={};
        float sinceHit[2]={},finishTime=0;
        bool tools=false,unlimitedHP=false,unlimitedEnergy=false,showTiming=false,showBounds=false;
        bool gauntlet=false,advance=false,champions=false,preview=false,searching=false;
        float zoom=1.f;
        int view=0, motion=0, motionCount=0, savedPick=0, savedArena=0, prize=-1;
        char query[25]={};
        char playingClip[64]={};
        int Filtered(int id) const
        {
            return Matches(id,group) && std::strstr(Entry(id)->name,query);
        }
        bool Search(char letter)
        {
            const int n=int(std::strlen(query));
            if (!letter) {if(n) query[n-1]=0;}
            else if(n<24) query[n]=letter;
            for (int i=FighterCount;i<Total;++i)
                if (Filtered(i)) {lastBrowse=Cursor()=i;return true;}
            query[n]=0;
            return false;
        }
        void ClearSearch() { searching=false;query[0]=0; }
        void Preview()
        {
            view=step==Fighter?0:1;
            int& other=view?fighter:rival;
            savedPick=other;
            if (Family(fighter)==Family(rival)) other=(Family(Cursor())+1)%4;
            savedArena=arena;
            preview=true;
            playingClip[0]=0;
            motion=-1;
            motionCount=0;
            zoom=1.f;
            arena=0;
            ResetRound();
            step=Playing;
        }
        bool NextWave()
        {
            while (++wave<=int(sizeof(Lineup)/sizeof(*Lineup)))
            {
                const int next=FindEnemy(Lineup[wave-1]);
                if (next>=0 && Family(next)!=Family(fighter))
                {
                    rival=next;
                    ResetRound();
                    advance=false;
                    return true;
                }
            }
            return false;
        }
        void StartChallenge()
        {
            originalOpponent=rival;
            originalArena=arena;
            formation=false;
            gauntlet=true;
            arena=ArenaCount-1;
            wave=0;
            NextWave();
            step=Playing;
        }
        void ReturnToMenu()
        {
            if (preview)
            {
                (view?fighter:rival)=savedPick;
                arena=savedArena;
                step=view?Rival:Fighter;
            }
            else
            {
                if (gauntlet) { rival=originalOpponent;arena=originalArena; }
                step=Arena;
            }
            advance=gauntlet=preview=false;
            ResetRound();
        }
        int wave=0,originalOpponent=1,originalArena=0;
        bool formation=false,reward=false;
        int rewardIndex=0;
        int RewardPick() const { return FindEnemy(rewardIndex==0?75:rewardIndex==1?80:90); }
        unsigned round=0;
        int technique[2]={};
        struct Volume {float x,y,z,r;bool attack;};
        Volume volumes[64]={};
        int count=0;
        void Record(float x,float y,float z,float radius,bool attack)
        {
            if (showBounds && Active() && !preview && count<64)
                volumes[count++]={x,y,z,radius,attack};
        }
        int Pick(int p) const { return p?rival:fighter; }
        // Keep retail save/score arrays at 12 IDs. Borrow unused expansion
        // slots only for this match. The model and control come from the registry.
        int Slot(int p) const
        {
            if (!Entry(Pick(p))) return Pick(p);
            if (p==0) return rival==8?9:8;
            return fighter==9?8:9;
        }
        int EntitySlot(int slot) const
        {
            if (step==Playing)
                for(int p=0;p<2;++p)
                    if (Slot(p)==slot && Entry(Pick(p))) return Pick(p);
            return -1;
        }
        bool Unique() const
        {
            if (fighter<0 || fighter>=Total || rival<0 || rival>=Total ||
                Family(fighter)==Family(rival) || seats<2 || seats>4) return false;
            if (seats>2)
                for (int i=0;i<seats;++i)
                {
                    if (riders[i]<0 || riders[i]>=8) return false;
                    for (int j=0;j<i;++j) if (riders[j]==riders[i]) return false;
                }
            return true;
        }
        int& Cursor(){ return step==Fighter?fighter:rival; }
        void Browse(int delta)
        {
            int& id=Cursor();
            if (!Entry(id)) id=lastBrowse;
            const int direction=delta<0?-1:1;
            int n=delta<0?-delta:delta;
            while(n--)
            {
                do { id=FighterCount+(id-FighterCount+direction+EntityCount)%EntityCount; }
                while (!Filtered(id));
            }
            lastBrowse=id;
        }
        void ToggleCatalog()
        {
            if (seats>2 || (step!=Fighter && step!=Rival)) return;
            ClearSearch();
            int& id=Cursor();
            if (Entry(id)) {lastBrowse=id;id=step==Fighter?0:1;}
            else { id=lastBrowse; if (!Matches(id,group)) Browse(1); }
        }
        bool Taken(int id) const
        {
            if (Family(id)==Family(fighter)) return true;
            for (int i=1;i<choosing;++i) if (Family(riders[i])==Family(id)) return true;
            return false;
        }
        int hp[2] = {MaxHP, MaxHP};
        int hits[2] = {};
        float elapsed = 0.f;
        float attackDelay = 0.f;
        Pursuit pursuit;
        bool Finished() const { return hp[0] == 0 || hp[1] == 0; }
        void ResetRound()
        {
            ++round;
            technique[0]=technique[1]=0;
            count=0;
            finishTime=0;
            for (int i=0;i<2;++i) {combo[i]=lastDamage[i]=chain[i]=0;sinceHit[i]=0;}
            hp[0] = hp[1] = MaxHP;
            hits[0] = hits[1] = 0;
            elapsed = attackDelay = 0.f;
            pursuit = Pursuit{};
        }
        bool Active() const { return step == Playing; }
        bool Selecting() const { return step >= Fighter && step <= Arena; }

        bool ApplyDamage(int victim, int damage)
        {
            if (!Active() || preview || Finished() || victim < 0 || victim > 1 || damage <= 0) return false;
            const int source=1-victim;
            if (sinceHit[source]>.85f) combo[source]=0;
            ++combo[source];
            sinceHit[source]=0.f;
            if (gauntlet && victim==0) damage+=damage*wave/12;
            lastDamage[source]=damage;
            if ((!unlimitedHP && !(victim==1 && cpu && behavior==6)) || gauntlet) hp[victim] = damage < hp[victim] ? hp[victim] - damage : 0;
            ++hits[1 - victim];
            return true;
        }

        void Back()
        {
            if (step==Arena) { step=Rival; rival=riders[choosing]; }
            else if (step==Rival && choosing>1) rival=riders[--choosing];
            else if (step==Rival && seats>2) step=Fighter;
            else if (Selecting()) step = Step(int(step) - 1);
        }

        void Cycle(int delta)
        {
            if (!Selecting() || !delta) return;
            if (step == Control) cpu = !cpu;
            else if (step == Arena) arena = (arena + ArenaCount + (delta == 4 ? 8 : delta == -4 ? -8 : delta)) % ArenaCount;
            else
            {
                int& pick = step == Fighter ? fighter : rival;
                if (Entry(pick)) { Browse(delta);return; }
                const int available=seats>2 ? 8 : FighterCount;
                pick = (pick + delta + available) % available;
            }
        }

        bool Confirm()
        {
            if (step == Fighter)
            {
                if (Family(rival)==Family(fighter)) rival = (Family(fighter)+1)%(seats>2 ? 8 : FighterCount);
                riders[0]=fighter;
                ClearSearch();
                group=0;
                step = seats>2 ? Rival : Control;
            }
            else if (step == Control) step = Rival;
            else if (step == Rival && !Taken(rival))
            {
                ClearSearch();
                riders[choosing]=rival;
                if (choosing+1<seats)
                {
                    ++choosing;
                    while (Taken(rival)) rival=(rival+1)%8;
                }
                else step=Arena;
            }
            else if (step == Arena && Unique()) { ResetRound();step = Playing; return true; }
            return false;
        }
    };

    inline Session& Current() { static Session session; return session; }
    inline bool Active() { return Current().Active(); }

    inline const char* Name(int id)
    {
        static const char* names[] = {
            "LEONARDO", "RAPHAEL", "MICHELANGELO", "DONATELLO",
            "SLASHUUR", "CASEY", "KARAI", "SPLINTER",
            "SHREDDER", "USAGI", "ELITE GUARD", "HUN"
        };
        static_assert(sizeof(names) / sizeof(*names) == FighterCount, "Update the training names");
        if (const auto* e=Entry(id)) return e->name;
        return id>=0 && id<FighterCount?names[id]:"UNKNOWN";
    }
}
