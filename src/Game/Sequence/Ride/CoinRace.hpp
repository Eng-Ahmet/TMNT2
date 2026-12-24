#pragma once

// A race counts collected medals, not combat damage or team prize points.
// The story's normal trick/shot evaluation remains separate.
namespace CoinRace
{
    struct Board
    {
        int count=0;
        int coins[4]={};
        int frames=0, finish=0;
        int Best() const
        {
            int best=0;
            for (int i=1;i<count;++i) if (coins[i]>coins[best]) best=i;
            return best;
        }
        bool Tie() const
        {
            const int best=Best();
            for (int i=0;i<count;++i)
                if (i!=best && coins[i]==coins[best]) return true;
            return false;
        }
    };
    inline Board& Current(){ static Board board; return board; }
}
