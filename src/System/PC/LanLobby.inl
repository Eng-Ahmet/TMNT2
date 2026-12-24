#include "PCPhysicalController.hpp"
// Render the room browser on the same camera and game font as the title.
// Coordinates are on a centred 640 by 360 canvas.
static void DrawLanLobby()
{
    if (!Lan::Lobby() || !CGameFont::IsOpen() || !CSystem2D::BeginScene()) return;
    const auto& r=Lan::Rooms();
    const float w=float(CScreen::Width()), h=float(CScreen::Height());
    const float scale=Min(w/640.f,h/360.f), dx=(w-scale*640)/2, dy=(h-scale*360)/2;
    const float z=RwIm2DGetNearScreenZ(), rhw=1.f/RwCameraGetNearClipPlane(CCamera::CameraCurrent());
    const RwRGBA ink={7,14,24,255}, lime={182,244,76,255}, yellow={255,210,61,255};
    const RwRGBA white={244,249,242,255}, dim={159,183,193,255}, blue={71,164,255,255}, red={255,93,76,255};
    RwIm2DVertex verts[1536];
    int n=0;
    auto vertex=[&](float x,float y,RwRGBA c)
    {
        auto& v=verts[n++];
        RwIm2DVertexSetScreenX(&v,dx+x*scale);
        RwIm2DVertexSetScreenY(&v,dy+y*scale);
        RwIm2DVertexSetScreenZ(&v,z);
        RwIm2DVertexSetRecipCameraZ(&v,rhw);
        RwIm2DVertexSetU(&v,0.f,rhw);
        RwIm2DVertexSetV(&v,0.f,rhw);
        RwIm2DVertexSetIntRGBA(&v,c.red,c.green,c.blue,c.alpha);
    };
    auto box=[&](float x,float y,float a,float b,RwRGBA c,float tilt=0.f,float slope=0.f)
    {
        if (n+6>int(COUNT_OF(verts))) return;
        vertex(x,y,c);vertex(x+a,y+slope,c);vertex(x+tilt,y+b,c);
        vertex(x+tilt,y+b,c);vertex(x+a,y+slope,c);vertex(x+a+tilt,y+b+slope,c);
    };
    auto bars=[&](float x,float y,RwRGBA color)
    {
        for(int i=0;i<4;++i) box(x+i*5.f,y-4.f-i*3.f,3,4.f+i*3.f,color);
    };
    auto seat=[&](float x,float y,RwRGBA color)
    {
        box(x,y,47,37,ink,-5);
        box(x+1,y+5,44,21,color,-3);
        box(x+6,y+9,13,5,white,2,4);
        box(x+25,y+13,13,5,white,-3,-4);
        box(x+14,y+30,13,2,dim,1);
    };
    // Layered city silhouettes and a slanted menu ribbon.
    box(-640,-360,1920,1080,{14,36,49,255});
    for(int i=0;i<18;++i) box(20.f+i*49.f,-4,10,368,{18,43,56,255},-144);
    for(int i=0;i<25;++i)
    {
        float x=i*27.f-6,y=110.f+(i*71)%116;
        box(x,y,26,360-y,{8,24,35,255});
        box(x+5,y-7,13,8,{8,24,35,255});
        box(x+6,y+7,4,6,{54,88,89,255});
        box(x+14,y+7,4,6,{54,88,89,255});
    }
    box(0,0,640,65,ink,0,-6);
    box(0,64,640,3,lime,0,-6);
    box(0,315,640,46,ink);
    box(0,314,640,2,{58,83,93,255});
    bars(580,38,lime);
    box(53,84,538,216,ink,-4);
    box(49,80,538,216,{17,30,44,255},-4);
    box(49,80,538,32,{32,53,64,255},-1);
    const bool browsing=r.phase==0;
    const bool paired=r.phase>=3;
    const unsigned first=r.cursor>4 ? r.cursor-4 : 0;
    if (browsing)
    {
        for (unsigned row=0;row<5 && row+first<=r.count;++row)
        {
            const unsigned k=row+first;
            const float y=119+row*30.f;
            const bool sel=k==r.cursor;
            if(sel) box(65,y,508,27,yellow,-5);
            box(sel?67.f:65.f,y+(sel?1.5f:0.f),sel?504.f:508.f,sel?24.f:27.f,
                sel?RwRGBA{67,58,27,255}:RwRGBA{31,48,61,255},-5);
            if (!k)
            {
                box(78,y+12,14,3,sel?yellow:lime);
                box(83.5f,y+6.5f,3,14,sel?yellow:lime);
            }
            else
            {
                unsigned ms=r.entries[k-1].ms&65535u;
                const auto color=ms<65?lime:ms<130?yellow:red;
                for (int b=0;b<4;++b)
                    box(75+b*5.f,y+16.f-b*3.f,3,4.f+b*3.f,b<(ms<35?4:ms<65?3:ms<130?2:1)?color:dim);
            }
        }
    }
    else
    {
        for(unsigned i=0;i<4;++i)
        {
            const float x=66+256.f*(i%2), y=119+58.f*(i/2);
            const bool ready=(r.ready&(1u<<i))!=0;
            const auto color=i==0?blue:i==1?red:i==2?yellow:lime;
            box(x,y,248,53,ready?RwRGBA{30,71,55,255}:RwRGBA{30,46,60,255},-4);
            box(x,y,4,53,i<r.players?color:dim,-4);
            seat(x+16,y+8,i<r.players?color:dim);
        }
        if (paired)
        {
            for (unsigned i=0;i<r.players && i<4;++i)
                box(193.f+i*(254.f/r.players),237,250.f/r.players-2,3,(r.ready&(1u<<i))?lime:dim);
        }
        if (paired && r.ready==(1u<<r.players)-1 && r.role==1)
        {
            box(189,252,267,30,yellow,-6);
            box(191,254,263,26,{67,58,27,255},-6);
        }
    }
    CSystem2D::PushRenderState();
    RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
    RwIm2DRenderPrimitive(rwPRIMTYPETRILIST,verts,n);
    RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
    CSystem2D::PopRenderState();

    float x0,y0,fw,fh;
    Rt2dDeviceGetMetric(&x0,&y0,&fw,&fh);
    float old=CGameFont::GetHeight();
    auto label=[&](const char* text,float x,float y,float size,float limit,RwRGBA color,bool centered=false)
    {
        float font=size*scale*fh/h;
        float len=CGameFont::GetStringWidth(text,font),cap=limit*scale*fw/w;
        if(len>cap){font*=cap/len;len=cap;}
        CGameFont::SetHeight(font);
        CGameFont::SetRGBA(color);
        CGameFont::Show(text,x0+(dx+x*scale)*fw/w-(centered?len*.5f:0),y0+(dy+y*scale)*fh/h);
    };
    auto name=[](unsigned id,char* buf)
    {
        static const char* names[]={"ROOFTOP","DOJO","NEXUS","SUBWAY","ARCADE","HIDEOUT"};
        std::snprintf(buf,64,"%s   %06u",names[id%6],id);
    };
    char text[64];
    label("MULTIPLAYER",48,36,26,251,white);
    const char* pad=CPCPhysicalController::PadLayout();
    const bool sony=pad && pad[0]=='P', usb=pad && pad[0]=='U';
    const char* confirm=sony?"CROSS":usb?"1":"A";
    const char* back=sony?"CIRCLE":usb?"3":"B";
    if (pad)
    {
        std::snprintf(text,sizeof(text),"%s PAD",pad);
        label(text,310,33,11,106,yellow);
    }
    label("LAN   /   WI-FI",428,33,12,136,lime);
    if(browsing)
    {
        label("OPEN ROOMS",69,97,14,225,white);
        label("PLAYERS",376,97,10,75,dim);
        label("PING",475,97,10,62,dim);
        std::snprintf(text,sizeof(text),"%u FOUND",r.count);
        label(text,243,97,10,75,lime);
        for(unsigned row=0;row<5 && row+first<=r.count;++row)
        {
            unsigned k=row+first;
            float y=133.5f+row*30.f;
            const bool sel=k==r.cursor;
            if(!k) label("CREATE ROOM",108,y,13,270,sel?yellow:lime);
            else
            {
                const auto& entry=r.entries[k-1];
                name(entry.id,text);label(text,108,y,13,250,sel?yellow:white);
                std::snprintf(text,sizeof(text),"%u / 4",entry.ms>>16);
                label(text,376,y,11,67,sel?white:dim);
                std::snprintf(text,sizeof(text),"%u MS",entry.ms & 65535u);
                label(text,475,y,11,80,(entry.ms&65535u)<65?lime:(entry.ms&65535u)<130?yellow:red);
            }
        }
        if(!r.count)
        {
            label(r.notice==1?"NO LOCAL NETWORK":"SEARCHING FOR ROOMS...",320,194,15,440,dim,true);
            label(r.notice==1?"CONNECT ALL PCS TO THE SAME NETWORK":"CREATE A ROOM OR WAIT FOR A HOST",320,218,10,465,dim,true);
        }
        const char* notice=r.notice==1?"CHECK ETHERNET OR WI-FI  -  REOPEN MULTIPLAYER":
            r.notice==2?"ROOM CLOSED OR CONNECTION LOST":
            r.notice==3?"GAME FILES DO NOT MATCH":
            r.notice==4?"ROOM PORT IN USE  -  CLOSE OTHER HOST":
            r.count>4?"UP / DOWN   MORE ROOMS":"ROOMS UPDATE AUTOMATICALLY";
        label(notice,320,286,10,488,r.notice?yellow:dim,true);
        label(pad?"D-PAD   SELECT":"UP / DOWN   SELECT",48,341,11,152,white);
        std::snprintf(text,sizeof(text),"%s   %s",pad?confirm:"ENTER",r.cursor?"JOIN":"CREATE");
        label(text,231,341,11,122,yellow);
        label(!pad?"R   REFRESH":sony?"TRIANGLE   REFRESH":usb?"4   REFRESH":"Y   REFRESH",376,341,11,120,white);
        std::snprintf(text,sizeof(text),"%s   BACK",pad?back:"ESC");
        label(text,515,341,11,90,white);
    }
    else
    {
        name(r.id,text);label(text,69,97,14,300,white);
        if(paired)
        {
            std::snprintf(text,sizeof(text),"PING  %u MS",r.ms);
            label(text,361,97,11,115,lime);
        }
        std::snprintf(text,sizeof(text),"%u / 4",r.players);
        label(text,508,97,13,62,white);
        for(unsigned i=0;i<4;++i)
        {
            const float x=66+256.f*(i%2), y=119+58.f*(i/2);
            const bool mine=i+1==r.role,ready=(r.ready&(1u<<i))!=0;
            std::snprintf(text,sizeof(text),"P%u   %s%s",i+1,i==0?"HOST":i<r.players?"GUEST":"OPEN",mine?"   (YOU)":"");
            label(text,x+74,y+18,12,164,i<r.players?white:dim);
            label(i>=r.players?"WAITING":ready?"READY":"NOT READY",x+74,y+36,10,160,ready?lime:dim);
        }
        const bool mine=r.role && (r.ready&(1u<<(r.role-1)));
        const char* startHint=!pad?"ENTER   START GAME":sony?"OPTIONS   START GAME":usb?"10   START GAME":"PRESS START TO PLAY";
        const char* hint=r.phase==1?"WAITING FOR PLAYERS...":r.phase==2?"JOINING ROOM...":
            r.ready==(1u<<r.players)-1?(r.role==1?startHint:"WAITING FOR HOST TO START"):
            mine?"WAITING FOR OTHER PLAYERS":pad?"CONFIRM WHEN READY":"PRESS F WHEN READY";
        label(hint,320,268,13,280,yellow,true);
        label(r.players>2?"STORY OR COIN RACE    /    STORY SAVES ON EVERY PC":"STORY SAVES ON EVERY PC    /    TWO UNIQUE FIGHTERS FOR TRAINING",320,291,10,483,dim,true);
        std::snprintf(text,sizeof(text),"%s   %s",pad?confirm:"F",mine?"CANCEL READY":"READY");
        if(paired) label(text,50,341,11,194,lime);
        std::snprintf(text,sizeof(text),"%s   LEAVE ROOM",pad?back:"ESC");
        label(text,436,341,11,161,white);
    }
    CGameFont::SetHeight(old);
    CGameFont::SetRGBA(255,255,255,255);
    CSystem2D::EndScene();
}
