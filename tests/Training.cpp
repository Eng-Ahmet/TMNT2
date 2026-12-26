#include "../src/Game/Component/GameMain/Training.hpp"
#include <cassert>
#include <initializer_list>
#include "../src/Game/Sequence/Ride/CoinRace.hpp"

int main()
{
    using namespace Training;
    for (int mode=0;mode<7;++mode)
        assert(Pursuit::Mobile(mode)==(mode==0 || mode==2 || mode==4 || mode==5));
    assert(Pursuit::CanJump(nullptr));
    for (const auto& rig:Catalog)
        assert(Pursuit::CanJump(&rig)==(!rig.rooted && (rig.flying || rig.jump[0]!=0)));
    Session chase;
    auto& pursuit=chase.pursuit;
    assert(!pursuit.TakeOff(1.f,1.f,.15f,false));
    assert(!pursuit.TakeOff(1.f,25.f,1.2f,false));
    assert(pursuit.TakeOff(1.f,9.f,.9f,false));
    assert(!pursuit.TakeOff(1.05f,9.f,.9f,false));
    assert(!pursuit.JumpAgain(.9f,4.f,true));
    assert(!pursuit.JumpAgain(.9f,.3f,false));
    assert(!pursuit.JumpAgain(.15f,.3f,true));
    assert(pursuit.JumpAgain(.9f,.3f,true));
    assert(!pursuit.JumpAgain(.9f,.3f,true));
    assert(pursuit.TakeOff(2.2f,4.f,0.f,true));
    assert(pursuit.TakeOff(3.5f,36.f,0.f,true));
    chase.ResetRound();
    assert(!pursuit.ascending && pursuit.nextJump==0.f);
    static_assert(Total==87,"Check roster slots");
    for (int a=0;a<Total;++a)
        for (int b=0;b<Total;++b)
        {
            Session pair;
            pair.step=Rival;
            pair.fighter=a;
            pair.rival=b;
            assert(pair.Taken(b)==(Family(a)==Family(b)));
            pair.Confirm();
            if (Family(a)==Family(b))
            {
                assert(pair.step==Rival && !pair.Unique());
                continue;
            }
            assert(pair.Confirm() && pair.Unique());
            assert(pair.Slot(0)!=pair.Slot(1));
            for(int i=0;i<2;++i)
            {
                int slot=pair.Slot(i);
                assert(slot>=0 && slot<FighterCount);
                assert(pair.EntitySlot(slot)==(Entry(pair.Pick(i))?pair.Pick(i):-1));
            }
        }
    for (int a=FighterCount;a<Total;++a)
    {
        const auto* e=Entry(a);
        assert(e && FindEnemy(e->enemy)==a && Has(e->motions,e->idle));
        assert(e->enemy==98 || (Has(e->motions,e->light) && Has(e->motions,e->heavy) && (Has(e->motions,e->special) || Has(e->attacks,e->special))));
        assert(ClipCount(e->attacks)==ClipCount(e->sequences));
        for (int i=0;i<ClipCount(e->attacks);++i)
        {
            char seq[64];
            Clip(e->sequences,i,seq);
            char* start=seq;
            while (start)
            {
                char* next=std::strchr(start,'+');
                if (next) *next++=0;
                assert(*start && Has(e->motions,start));
                start=next;
            }
        }
        for(int i=0;i<ClipCount(e->motions);++i)
        {
            char clip[64];
            Clip(e->motions,i,clip);
            assert(Has(e->motions,clip));
        }
    }
    assert(Family(FindEnemy(89))==Family(FindEnemy(88)));
    assert(Family(FindEnemy(83))==Family(11));
    assert(Family(FindEnemy(93))==Family(FindEnemy(77)));
    Session filter;
    filter.step=Fighter;
    filter.ToggleCatalog();
    for(char c:"BAT") if(c) assert(filter.Search(c));
    for(int i=0;i<10;++i)
    {
        assert(std::strstr(Name(filter.fighter),"BAT"));
        filter.Browse(-4);
    }
    const int original=filter.fighter;
    filter.Preview();
    assert(filter.Unique() && !filter.ApplyDamage(0,100));
    filter.ReturnToMenu();
    assert(filter.fighter==original && filter.step==Fighter);
    filter.ClearSearch();
    for(filter.group=0;filter.group<8;++filter.group)
    {
        filter.Browse(1);
        assert(filter.Filtered(filter.fighter));
    }
    Session challenge;
    challenge.StartChallenge();
    int waves=0;
    do
    {
        assert(challenge.Unique() && challenge.Active());
        assert(challenge.ApplyDamage(1,MaxHP) && challenge.Finished());
        ++waves;
    } while(challenge.NextWave());
    assert(waves==12);
    challenge.ReturnToMenu();
    assert(!challenge.gauntlet && challenge.step==Arena && challenge.rival==1);
    CoinRace::Board board;
    board.count=4;
    assert(board.Tie());
    board.coins[2]=7;
    board.coins[3]=6;
    assert(!board.Tie() && board.Best()==2);
    board.coins[1]=7;
    assert(board.Tie());
    board.count=2;
    assert(!board.Tie() && board.Best()==1);
    for (int players : {3,4})
    {
        Session race;
        race.seats=players;
        race.step=Fighter;
        race.fighter=race.rival=7;
        race.cpu=false;
        assert(!race.Confirm() && race.step==Rival && race.rival==0);
        for (int pick=1;pick<players;++pick)
        {
            assert(!race.Taken(race.rival));
            assert(!race.Confirm());
        }
        assert(race.step==Arena);
        race.Back();
        assert(race.step==Rival && race.choosing==players-1);
        assert(!race.Confirm() && race.Confirm());
        race.step=Racing;
        assert(!race.Active() && !race.Selecting());
    }
    Session t;
    assert(!t.Selecting() && !t.Active() && !t.ApplyDamage(1, 10));
    t.step = Fighter;
    t.Back();
    assert(t.step == Off);
    t.step = Fighter;
    t.Cycle(-4);
    assert(t.fighter == 8);
    t.Cycle(4);
    t.Cycle(1);
    assert(!t.Confirm() && t.step == Control && t.rival != t.fighter);
    t.Cycle(1);
    assert(!t.cpu && !t.Confirm() && t.step == Rival);
    t.Cycle(-1);
    assert(t.rival == t.fighter && !t.Confirm() && t.step == Rival);
    t.Cycle(1);
    assert(!t.Confirm() && t.step == Arena);
    t.Back();
    assert(t.step == Rival && !t.Confirm());
    t.Cycle(-4);
    assert(t.arena == ArenaCount - 8);
    t.Cycle(4);
    t.Cycle(-1);
    assert(t.arena == ArenaCount - 1);
    t.Cycle(1);
    assert(t.arena == 0 && t.Confirm() && t.Active());
    assert(!t.ApplyDamage(-1, 1) && !t.ApplyDamage(2, 1));
    assert(t.ApplyDamage(0, 3) && t.hp[0] == 997 && t.hits[1] == 1);
    assert(t.ApplyDamage(1, 1005) && t.hp[1] == 0 && t.Finished());
    assert(!t.ApplyDamage(0, 99) && t.hp[0] == 997);
    t.ResetRound();
    assert(t.Active() && !t.cpu && t.fighter == 1 && t.rival == 2);
    assert(!t.Finished() && t.hp[0] == 1000 && t.hp[1] == 1000);
    assert(t.hits[0] == 0 && t.hits[1] == 0);
}
