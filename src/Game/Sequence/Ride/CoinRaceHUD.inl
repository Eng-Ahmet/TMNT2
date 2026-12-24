#include "CoinRace.hpp"
#include "Game/System/2d/GameFont.hpp"
#include "System/Common/System2D.hpp"
#include "System/Common/Screen.hpp"
#include "System/Common/Camera.hpp"
#include <cstdio>

namespace CoinRace
{
    static void Draw()
    {
        const auto& board=Current();
        if (!board.count || !CGameFont::IsOpen() || !CCamera::CameraCurrent() || !CSystem2D::BeginScene()) return;
        float l,t,w,h;
        Rt2dDeviceGetMetric(&l,&t,&w,&h);
        const float old=CGameFont::GetHeight();
        const float scale=Min(w/640.f,h/360.f);
        auto line=[&](const char* str,float x,float y,float size,RwRGBA color)
        {
            float font=size*scale;
            const float dx=l+w*.5f+x*scale-CGameFont::GetStringWidth(str,font)*.5f;
            const float dy=t+h*.5f+y*scale;
            CGameFont::SetHeight(font);
            CGameFont::SetRGBA(5,9,16,255);
            for (int i=-1;i<=1;i+=2)
                for(int j=-1;j<=1;j+=2) CGameFont::Show(str,dx+i*scale,dy+j*scale);
            CGameFont::SetRGBA(color);
            CGameFont::Show(str,dx,dy);
        };
        char buf[64]={};
        const RwRGBA yellow={255,220,69,255},white={255,255,255,255};
        if (board.finish)
        {
            const int best=board.Best(), score=board.coins[best];
            const char* unit=score==1?"COIN":"COINS";
            if (board.count==1) std::snprintf(buf,sizeof(buf),"%d %s",score,unit);
            else if (board.Tie()) std::snprintf(buf,sizeof(buf),"TIED   /   %d %s",score,unit);
            else std::snprintf(buf,sizeof(buf),"P%d WINS   /   %d %s",best+1,score,unit);
            line(buf,0,-12,22,yellow);
        }
        else line("COIN RACE",0,-148,13,yellow);
        for (int i=0;i<board.count;++i)
        {
            std::snprintf(buf,sizeof(buf),"P%d   %03d",i+1,board.coins[i]);
            line(buf,(i-(board.count-1)*.5f)*110.f,board.finish?18.f:-127.f,13,
                 board.coins[i]==board.coins[board.Best()] && board.coins[i]>0?yellow:white);
        }
        CGameFont::SetHeight(old);
        CGameFont::SetRGBA(255,255,255,255);
        CSystem2D::EndScene();
    }
}
