#include "PCLan.hpp"
#include "Game/System/2d/GameFont.hpp"
#include "System/Common/Camera.hpp"
#include "System/Common/RenderState.hpp"
#include "System/Common/System2D.hpp"
#include "System/Common/Screen.hpp"

static void DrawLanPanel()
{
    if (!Lan::Panel() || !CGameFont::IsOpen() || !CSystem2D::BeginScene()) return;
    auto* camera = CCamera::CameraCurrent();
    const float w = float(CScreen::Width()), h = float(CScreen::Height());
    const float scale = Min(w/640.f,h/360.f);
    const float rhw = 1.f/RwCameraGetNearClipPlane(camera);
    RwIm2DVertex vertex[18];
    int n = 0;
    auto point = [&](float x,float y,RwRGBA color)
    {
        auto& v = vertex[n++];
        RwIm2DVertexSetScreenX(&v,w*.5f+x*scale);
        RwIm2DVertexSetScreenY(&v,h*.5f+y*scale);
        RwIm2DVertexSetScreenZ(&v,RwIm2DGetNearScreenZ());
        RwIm2DVertexSetRecipCameraZ(&v,rhw);
        RwIm2DVertexSetU(&v,0.f,rhw);
        RwIm2DVertexSetV(&v,0.f,rhw);
        RwIm2DVertexSetIntRGBA(&v,color.red,color.green,color.blue,color.alpha);
    };
    auto rect = [&](float y,float height,RwRGBA color)
    {
        point(-172,y,color); point(172,y,color); point(-172,y+height,color);
        point(-172,y+height,color); point(172,y,color); point(172,y+height,color);
    };
    rect(-95,190,{9,16,25,239});
    rect(-95,3,{169,242,86,255});
    rect(28,1,{80,100,103,255});
    CSystem2D::PushRenderState();
    RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
    RwIm2DRenderPrimitive(rwPRIMTYPETRILIST,vertex,n);
    RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
    CSystem2D::PopRenderState();

    float x0,y0,fw,fh;
    Rt2dDeviceGetMetric(&x0,&y0,&fw,&fh);
    const float old=CGameFont::GetHeight();
    const RwRGBA green={175,247,99,255}, white={248,250,255,255}, amber={255,210,90,255};
    auto line = [&](const char* text,float x,float y,float size,RwRGBA color,float limit)
    {
        float font = size*scale*fh/h;
        float len = CGameFont::GetStringWidth(text,font);
        float cap = limit*scale*fw/w;
        CGameFont::SetHeight(len > cap ? font * cap / len : font);
        CGameFont::SetRGBA(color);
        CGameFont::Show(text,x0+fw*.5f+x*scale*fw/w,y0+fh*.5f+y*scale*fh/h);
    };
    char value[64];
    line("LAN   ROOM",-156,-71,16,green,200);
    std::snprintf(value,sizeof(value),"%u / 4",Lan::Players());
    line(value,95,-71,16,white,60);
    for (unsigned i=1;i<=Lan::Players();++i)
    {
        std::snprintf(value,sizeof(value),"P%u  %s%s",i,i==1?"HOST":"GUEST",i==Lan::Seat()?"  (YOU)":"");
        line(value,-156,-67+21.f*i,11,white,175);
        line("CONNECTED",34,-67+21.f*i,11,green,122);
    }
    const int save=Lan::SaveStatus();
    line(save==0?"STORY   AUTO SAVE":save>0?"STORY   SAVED ON ALL PCS":"SAVE FAILED   CHECK ALL PCS",-156,45,10,save<0?amber:green,310);
    std::snprintf(value,sizeof(value),"PING  %u MS",Lan::Ping());
    line(value,-156,64,12,Lan::Ping() < 60 ? green : amber,144);
    std::snprintf(value,sizeof(value),"FRAME  %u",Lan::Frame());
    line(value,11,64,12,white,145);
    line("TAB   CLOSE     F10   LEAVE",-156,83,10,white,150);
    std::snprintf(value,sizeof(value),"%u FPS",Lan::Fps());
    line(value,11,83,10,white,115);
    CGameFont::SetHeight(old);
    CGameFont::SetRGBA(255,255,255,255);
    CSystem2D::EndScene();
}
