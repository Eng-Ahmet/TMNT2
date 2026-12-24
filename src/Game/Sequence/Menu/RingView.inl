#include "System/PC/PCPhysicalController.hpp"
#include "System/PC/PCPhysicalControllerKey.hpp"
#include <cstdio>

namespace Ring
{
    inline void Update(Match& m)
    {
        auto down=CPCPhysicalController::IsKeyDown;
        auto tap=CPCPhysicalController::IsKeyTrigger;
        if (tap(DIK_ESCAPE))
        {
            if (m.phase==Fight) m.phase=Paused;
            else if (m.phase==Select) m.phase=Closed;
            else m.phase=Select;
            return;
        }
        if (m.phase==Select)
        {
            if (tap(DIK_UP) || tap(DIK_W)) m.mode=Mode((int(m.mode)+2)%3);
            if (tap(DIK_DOWN) || tap(DIK_S)) m.mode=Mode((int(m.mode)+1)%3);
            if (tap(DIK_RETURN)) m.Start();
            return;
        }
        if (m.phase==Paused || m.phase==Result)
        {
            if (tap(DIK_RETURN))
            {
                if (m.phase==Paused) m.phase=Fight;
                else m.Start();
            }
            return;
        }
        if (m.mode==Practice && tap(DIK_R)) { m.Start(); return; }
        m.Step(CScreen::TimerStride(),
            {down(DIK_D)-down(DIK_A),down(DIK_F),down(DIK_G),down(DIK_S)},
            {down(DIK_RIGHT)-down(DIK_LEFT),down(DIK_K),down(DIK_L),down(DIK_DOWN)});
    }

    // One opaque vector layer. Fit the ring uniformly, extend the backdrop into overscan.
    struct Canvas
    {
        RwIm2DVertex vertices[1536];
        int n=0;
        float unit,ox,oy,rhw,z;
        Canvas(float width,float height,RwCamera* camera)
        {
            unit=Min(width/640.f,height/360.f);
            ox=(width-640*unit)/2;
            oy=(height-360*unit)/2;
            rhw=1.f/RwCameraGetNearClipPlane(camera);
            z=RwIm2DGetNearScreenZ();
        }
        void Flush()
        {
            if (n) RwIm2DRenderPrimitive(rwPRIMTYPETRILIST,vertices,n);
            n=0;
        }
        void V(float x,float y,unsigned c)
        {
            if (n==COUNT_OF(vertices)) Flush();
            auto& v=vertices[n++];
            RwIm2DVertexSetScreenX(&v,ox+unit*x);
            RwIm2DVertexSetScreenY(&v,oy+unit*y);
            RwIm2DVertexSetScreenZ(&v,z);
            RwIm2DVertexSetRecipCameraZ(&v,rhw);
            RwIm2DVertexSetU(&v,0.f,rhw);
            RwIm2DVertexSetV(&v,0.f,rhw);
            RwIm2DVertexSetIntRGBA(&v,(c>>16)&255,(c>>8)&255,c&255,255);
        }
        void Panel(float x,float y,float w,float h,unsigned a,unsigned b,float lean=0)
        {
            V(x,y,a); V(x+w,y,a); V(x+lean,y+h,b);
            V(x+lean,y+h,b); V(x+w,y,a); V(x+w+lean,y+h,b);
        }
        void Bar(float x,float y,float w,float h,unsigned c){Panel(x,y,w,h,c,c);}
        void Arm(float x,float y,float u,float v,float size,unsigned c)
        {
            float dx=u-x,dy=v-y;
            float k=size/std::sqrt(dx*dx+dy*dy+.001f);
            float a=dy*k,b=-dx*k;
            V(x+a,y+b,c); V(u+a,v+b,c); V(x-a,y-b,c);
            V(x-a,y-b,c); V(u+a,v+b,c); V(u-a,v-b,c);
        }
        void Plate(float x,float y,float w,float h,unsigned c,unsigned shade)
        {
            float d=Min(w,h)*.22f;
            Panel(x-w/2+d,y-h/2,w-2*d,h,c,shade);
            Panel(x-w/2+d,y-h/2,d,h/2,c,c,-d);
            Panel(x-w/2,y,d,h/2,c,shade,d);
            Panel(x+w/2-2*d,y-h/2,d,h/2,c,c,d);
            Panel(x+w/2-d,y,d,h/2,c,shade,-d);
        }
        void Robot(const Fighter& p,int side,float t,unsigned enamel)
        {
            const unsigned ink=0x081323, steel=0x526581, light=0xe6fcff;
            const float s=side? -1.f:1.f;
            const float lift=42.f*std::sin(p.lift*6.545f);
            const float x=p.x,y=272-lift;
            const float gait=std::sin(p.travel)*6;
            const float reach=p.wait>0 && !p.impact && p.wait>(p.throwing?.36f:.16f)?1.f:0.f;
            const float body=x+s*(p.stun?-10.f:reach*7);
            const float shoulder=y-79+2*std::sin(4*t+side)+(p.guarding?7.f:0);
            Plate(x,274,85-lift*.45f,8,0x0a192a,ink);
            for (float j : {-1.f,1.f})
            {
                float foot=x+j*(21+gait),knee=foot+s*6;
                Arm(x,y-48,knee,y-28,10,ink);
                Arm(knee,y-28,foot,y-6,9,steel);
                Plate(knee,y-27,19,17,enamel,ink);
                Plate(foot+s*3,y-5,30,12,steel,ink);
            }
            Arm(x,y-42,body,shoulder,15,ink);
            Plate(x,y-44,35,13,steel,ink);
            Plate(body,shoulder+10,47,37,enamel,ink);
            Panel(body-12,shoulder,26,6,light,steel,3*s);
            const float head=body+s*4;
            Plate(head,shoulder-19,32,28,enamel,steel);
            Plate(head+s*4,shoulder-19,28,12,ink,ink);
            Bar(head+s*6-8,shoulder-21,16,3,p.stun?0xff5264:light);
            for (float j : {1.f,-1.f})
            {
                const float start=body+s*j*20;
                const float hand=body+s*(j>0?32+reach*31:6+reach*(p.throwing?41:0));
                const float high=shoulder+(p.guarding?-17.f:reach?(p.throwing?10.f:-4.f):j>0?-3.f:20.f);
                const float elbow=(start+hand)*.5f-s*4;
                Arm(start,shoulder,elbow,shoulder+21,8,ink);
                Arm(elbow,shoulder+21,hand,high,7,steel);
                Plate(start,shoulder,22,22,enamel,ink);
                Plate(hand,high,23,22,p.guarding?light:enamel,ink);
                Bar(hand-6,high-6,12,2,light);
            }
            if (p.stun>.12f)
                for(int j=-2;j<=2;++j) Arm(body+s*17,shoulder,body+s*33,shoulder+12*j,1.3f,0xffde68);
        }
    };

    inline void Draw(const Match& m,float left,float top,float width,float height)
    {
        auto* camera=CCamera::CameraCurrent();
        if (!camera) return;
        const float W=float(CScreen::Width()),H=float(CScreen::Height());
        Canvas c(W,H,camera);
        const unsigned mint=0x61ffbf, amber=0xffac47, ink=0x081120;
        CSystem2D::PushRenderState();
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
        RENDERSTATE_PUSH(rwRENDERSTATESHADEMODE,rwSHADEMODEGOURAUD);
        c.Panel(-c.ox/c.unit,-c.oy/c.unit,W/c.unit,H/c.unit,ink,0x25445e);
        for (int i=0;i<15;++i)
        {
            float x=i*45.f,h=40.f+(i*79)%109;
            c.Panel(x,229-h,41,h,0x14223c,ink);
            for (int k=0;k<6;++k) c.Bar(x+5+k%3*10,240-h+10*(k/3),5,3,k==i%6?amber:0x34506b);
        }
        c.Panel(0,218,640,87,0x243b53,0x425472);
        for(int i=-5;i<=5;++i) c.Arm(320+i*49.f,218,320+i*74.f,305,.55f,0x233349);
        for (int i=0;i<3;++i) c.Bar(22,144+i*29.f,596,3,i==0?0xc55961:0x7087a1);
        for (int i=0;i<2;++i)
        {
            float x=i?611.f:13.f;
            c.Panel(x,125,16,177,0x4a6681,ink);
            c.Bar(x,125,16,5,i?amber:mint);
        }
        c.Bar(0,304,640,56,ink);
        c.Bar(0,304,640,2,0x6982a1);
        if (m.phase!=Select)
        {
            for(int i=0;i<2;++i)
            {
                const auto& p=m.f[i];
                unsigned col=i?amber:mint;
                c.Robot(p,i,m.time,col);
                float x=i?359.f:25.f,fill=p.hp*2.56f;
                c.Bar(x-3,36,262,19,ink);
                c.Bar(x,39,256,13,0x3c3345);
                c.Panel(i?x+256-fill:x,39,fill,13,p.hp<=25?0xff5757:col,0x366076);
                for (int j=1;j<10;++j) c.Bar(x+25.6f*j,39,1,13,ink);
            }
        }
        if (m.phase==Select)
        {
            c.Panel(162,44,316,230,ink,0x11283a,-9);
            c.Bar(162,44,316,3,mint);
            c.Panel(194,115+int(m.mode)*39.f,262,32,0x16695a,0x103538,-7);
            c.Bar(190,115+int(m.mode)*39.f,4,32,mint);
        }
        else if (m.phase!=Fight) c.Panel(165,97,320,78,ink,0x163748,-10);
        c.Flush();
        RENDERSTATE_POP(rwRENDERSTATESHADEMODE);
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        CSystem2D::PopRenderState();
        const float old=CGameFont::GetHeight();
        auto label=[&](const char* str,float x,float y,float size,float limit,unsigned col=0xeaffff)
        {
            float h=size*c.unit*height/H;
            float w=CGameFont::GetStringWidth(str,h);
            const float cap=limit*c.unit*width/W;
            if (w>cap) { h*=cap/w; w=cap; }
            CGameFont::SetHeight(h);
            CGameFont::SetRGBA((col>>16)&255,(col>>8)&255,col&255,255);
            CGameFont::Show(str,left+(c.ox+x*c.unit)*width/W-w/2,top+(c.oy+y*c.unit)*height/H);
        };
        if (m.phase==Select)
        {
            label("STEEL RING",320,78,26,275,mint);
            const char* names[]={"VS COMPUTER","TWO PLAYERS","TRAINING"};
            for(int i=0;i<3;++i) label(names[i],320,131+39.f*i,16,235,i==int(m.mode)?mint:0xd9e6fa);
            label("UP / DOWN    SELECT      ENTER    START      ESC    BACK",320,330,13,594);
        }
        else
        {
            char line[96];
            std::snprintf(line,sizeof(line),"P1    %d",m.f[0].hp);
            label(line,78,23,16,110,mint);
            std::snprintf(line,sizeof(line),"%s    %d",m.mode==Cpu?"CPU":m.mode==Local?"P2":"BOT",m.f[1].hp);
            label(line,555,23,16,126,amber);
            label("VS",320,41,20,50);
            if (m.mode==Practice)
            {
                std::snprintf(line,sizeof(line),"HITS  %d     DAMAGE  %d     R  RESET",m.hits,m.damage);
                label(line,320,80,14,380,mint);
            }
            if (m.phase!=Fight)
            {
                const char* winner=m.f[0].hp?"P1 WINS":!m.f[1].hp?"DRAW":m.mode==Cpu?"CPU WINS":"P2 WINS";
                label(m.phase==Paused?"PAUSED":winner,320,119,21,286,mint);
                label(m.phase==Paused?"ENTER  RESUME     ESC  MENU":"ENTER  REMATCH     ESC  MENU",320,151,12,284);
            }
            label("P1   A D   MOVE     F   STRIKE     G   THROW     S   GUARD",320,320,12,590,mint);
            label(m.mode==Local?"P2   ARROWS   MOVE     K   STRIKE     L   THROW     DOWN   GUARD":
                "ESC   PAUSE      THROW BREAKS GUARD AT CLOSE RANGE",320,343,12,590,amber);
        }
        CGameFont::SetHeight(old);
        CGameFont::SetRGBA(255,255,255,255);
    }
}
