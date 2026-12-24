#include "System/PC/PCTypedefs.hpp"
#include "System/PC/resources.hpp"
#include <cstring>

namespace Edition
{
    // Keep the mark in the executable so v1.0.0 clients need no new data files.
    inline RwTexture* LoadMark()
    {
        const int edge=128;
        HMODULE app=GetModuleHandle(nullptr);
        HRSRC res=FindResource(app,MAKEINTRESOURCE(IDR_EDITION_MARK),RT_RCDATA);
        OUTPUT("[Edition] Title mark resource bytes=%u\n",res?SizeofResource(app,res):0);
        if (!res || SizeofResource(app,res)!=edge*edge*4) return nullptr;
        const void* pixels=LockResource(LoadResource(app,res));
        if (!pixels) return nullptr;
        RwImage* image=RwImageCreate(edge,edge,32);
        if (!image) return nullptr;
        RwTexture* texture=nullptr;
        if (RwImageAllocatePixels(image))
        {
            for (int row=0; row<edge; ++row)
                std::memcpy(RwImageGetPixels(image)+row*RwImageGetStride(image),
                            static_cast<const unsigned char*>(pixels)+row*edge*4,edge*4);
            RwRaster* raster=RwRasterCreate(edge,edge,32,rwRASTERTYPETEXTURE|rwRASTERFORMAT8888);
            if (raster && RwRasterSetFromImage(raster,image)) texture=RwTextureCreate(raster);
            if (raster && !texture) RwRasterDestroy(raster);
        }
        RwImageDestroy(image);
        OUTPUT("[Edition] Title mark loaded=%d\n",texture?1:0);
        return texture;
    }

    inline void Draw(RwTexture* mark)
    {
        float left,top,width,height;
        Rt2dDeviceGetMetric(&left,&top,&width,&height);
        auto* camera=CCamera::CameraCurrent();
        if (!camera || !CGameFont::IsOpen() || width<=0 || height<=0) return;
        const float W=float(CScreen::Width()), H=float(CScreen::Height());
        if (!W || !H) return;
        Ring::Canvas c(W,H,camera);
        c.ox=c.oy=0;
        const float right=W/c.unit;
        c.Bar(0,0,right,30,0x081525);
        c.Bar(0,30,right,1,0x233d55);
        c.Panel(0,29,181,2,0xa7fb31,0x8bdb27,-2);
        c.Panel(right-44,29,46,2,0xff4630,0xe33420,-2);
        CSystem2D::PushRenderState();
        RENDERSTATE_PUSH(rwRENDERSTATETEXTURERASTER,0);
        c.Flush();
        if (mark)
        {
            c.Bar(7,2,26,26,0xffffff);
            for (int i=0;i<c.n;++i)
            {
                auto& v=c.vertices[i];
                RwIm2DVertexSetU(&v,(i==1 || i==4 || i==5)?1.f:0.f,c.rhw);
                RwIm2DVertexSetV(&v,(i==2 || i==3 || i==5)?1.f:0.f,c.rhw);
            }
            RwRenderStateSet(rwRENDERSTATETEXTURERASTER,RwTextureGetRaster(mark));
            RENDERSTATE_PUSH(rwRENDERSTATEVERTEXALPHAENABLE,true);
            RENDERSTATE_PUSH(rwRENDERSTATEZTESTENABLE,false);
            RENDERSTATE_PUSH(rwRENDERSTATETEXTUREFILTER,rwFILTERLINEAR);
            c.Flush();
            RENDERSTATE_POP(rwRENDERSTATETEXTUREFILTER);
            RENDERSTATE_POP(rwRENDERSTATEZTESTENABLE);
            RENDERSTATE_POP(rwRENDERSTATEVERTEXALPHAENABLE);
        }
        RENDERSTATE_POP(rwRENDERSTATETEXTURERASTER);
        CSystem2D::PopRenderState();

        const float old=CGameFont::GetHeight();
        auto caption=[&](const char* text,float x,float y,float size,float cap,unsigned color,bool alignRight)
        {
            float h=size*c.unit*height/H;
            float w=CGameFont::GetStringWidth(text,h);
            const float limit=cap*c.unit*width/W;
            if (w>limit) { h*=limit/w; w=limit; }
            CGameFont::SetHeight(h);
            CGameFont::SetRGBA((color>>16)&255,(color>>8)&255,color&255,255);
            CGameFont::Show(text,left+x*c.unit*width/W-(alignRight?w:0),top+y*c.unit*height/H);
        };
        caption("EXPANDED EDITION   /   FAN MOD",38,9,10,250,0xb2ff46,false);
        caption("Mod by Ahmet Asaad Hammoud  -  Eng-Ahmet",38,21,9,275,0xf2f9ff,false);
        caption("github.com/Eng-Ahmet/TMNT2",right-11,9,10,270,0xb9edff,true);
        caption("Original game and TMNT rights belong to their owners",right-11,21,8,296,0xd3dfeb,true);
        CGameFont::SetHeight(old);
        CGameFont::SetRGBA(255,255,255,255);
    }
}
