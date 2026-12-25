#pragma once
#ifdef TARGET_PC
#include "System/PC/EditionArt.hpp"
#endif

// Menu-local resources. An absent replacement leaves the original
// dictionary texture intact. The game and replay use the same paths.
namespace SelectionArt
{
#ifdef TARGET_PC
    // One embedded RGBA card per slot, including on older installations.
    constexpr const char* sheets[]={
        "00-leonardo.png",
        "01-raphael.png",
        "02-michelangelo.png",
        "03-donatello.png",
        "04-slashuur.png",
        "05-casey.png",
        "06-karai.png",
        "07-splinter.png",
        "08-shredder.png",
        "09-usagi.png",
        "10-elite-guard.png",
        "11-hun.png",
    };
    constexpr int SheetFor(int id) { return id; }
    static_assert(COUNT_OF(sheets)==COUNT_OF(PortraitFrame::full),"Check card order");
#else
    constexpr const char* sheets[]={
        "../assets/portraits/2686_db_ch_la_01.png",
        "../assets/portraits/2726_db_ch_rb_01.png",
        "../assets/portraits/2746_db_ch_ma_01.png",
        "../assets/portraits/2776_db_ch_da_01.png",
        "../assets/portraits/cards_slashuur_casey.png",
        "../assets/portraits/cards_karai_splinter.png",
        "../assets/portraits/cards_shredder_usagi.png",
        "../assets/portraits/cards_elite_guard_hun.png"
    };
    constexpr int SheetFor(int id) { return id<4 ? id : 4+(id-4)/2; }
    static_assert(SheetFor(COUNT_OF(PortraitFrame::full)-1)==COUNT_OF(sheets)-1,"Incorrect portrait mapping");

    static RwRGBA* Row(RwImage* image,int y)
    {
        return reinterpret_cast<RwRGBA*>(RwImageGetPixels(image)+y*RwImageGetStride(image));
    }

    // The coloured poses already exist in the database sheets. Key the
    // white drawing paper at upload time, preserving enclosed eye highlights.
    struct Cell { int x,y,eyeX,eyeY; };
    constexpr Cell cells[]={{36,191,94,216},{35,170,75,211},{34,186,86,212},{36,177,89,202}};
    static RwRGBA Sample(RwRGBA p,int x,int y,const Cell& cell)
    {
        const int hi=Max(int(p.red),Max(int(p.green),int(p.blue)));
        const int lo=Min(int(p.red),Min(int(p.green),int(p.blue)));
        if (x>=cell.eyeX-8 && x<=cell.eyeX+8 && y>=cell.eyeY-4 && y<=cell.eyeY+5)
        {
            if (lo>75 && hi-lo<60) return {248,251,255,255};
        }
        // The grey registration line under the feet is part of the sheet.
        if (lo>230 || (y>=369 && hi-lo<8 && lo>62)) return {0,0,0,0};
        const int white=Clamp((lo-30)*255/192,0,255);
        const auto channel=[white](int v) {
            const int c=Clamp((v-white)*255/Max(1,255-white),0,255);
            return RwUInt8(Min(255,c+(c*(255-c))/280));
        };
        return {channel(p.red),channel(p.green),channel(p.blue),RwUInt8(255-white)};
    }

    static RwImage* Allocate(int w,int h)
    {
        auto* img=RwImageCreate(w,h,32);
        if (img && !RwImageAllocatePixels(img)) { RwImageDestroy(img); return nullptr; }
        return img;
    }
    // Both assets depict the same pose. The selection dictionary has much
    // more detail than the model sheet around the eyes, mouth and bandana.
    // Map matching landmarks in authoring texels, independent of HD scaling.
    struct FaceUV { float x,y,w,h, u,v,du,dv; };
    constexpr FaceUV features[]={
        {82.3f,200.5f,27.f,27.5f, 42.6f,13.4f,68.5f,55.0f},
        {61.3f,194.0f,26.8f,33.f, 40.1f, 6.2f,58.4f,60.0f},
        {71.0f,196.0f,26.6f,32.f, 54.0f, 6.6f,64.0f,59.7f},
        {75.5f,186.5f,26.5f,32.f, 54.0f, 3.2f,59.6f,58.5f}
    };
    static void DetailFace(RwImage* pose,int id,RwTexture* stock)
    {
        RwRaster* raster=stock ? RwTextureGetRaster(stock) : nullptr;
        if (!raster) return;
        const int w=RwRasterGetWidth(raster),h=RwRasterGetHeight(raster);
        if (w<128 || h!=2*w || w>1024) return;
        RwImage* detail=Allocate(w,h);
        if (!detail) return;
        if (RwImageSetFromRaster(detail,raster))
        {
            const auto& rect=features[id];
            const auto& cell=cells[id];
            for (int y=0;y<RwImageGetHeight(pose);++y)
            {
                const float v=(cell.y+(y+.5f)*.25f-rect.y)/rect.h;
                if (v<=0.f || v>=1.f) continue;
                auto* out=Row(pose,y);
                const auto* src=Row(detail,int((rect.v+rect.dv*v)*h/256.f));
                for (int x=0;x<RwImageGetWidth(pose);++x)
                {
                    const float u=(cell.x+(x+.5f)*.25f-rect.x)/rect.w;
                    if (u<=0.f || u>=1.f) continue;
                    const auto& p=src[int((rect.u+rect.du*u)*w/128.f)];
                    const float edge=Min(Min(v,1.f-v),Min(u,1.f-u));
                    // The old cutouts have a thin white keyline. Keep their
                    // eyes and teeth, but leave the outer ink to the model sheet.
                    const bool rim=Min(int(p.red),Min(int(p.green),int(p.blue)))>86 &&
                        (v<.27f || (v<.58f && u>.77f) || u<.095f);
                    const int weight=rim ? 0 : int(Clamp((edge-.04f)*9.f,0.f,1.f)*p.alpha);
                    auto mix=[weight](int a,int b) {
                        const int c=Min(255,b+(b*(255-b))/280);
                        return RwUInt8((a*(255-weight)+c*weight+127)/255);
                    };
                    auto& q=out[x];
                    q={mix(q.red,p.red),mix(q.green,p.green),mix(q.blue,p.blue),
                       RwUInt8(Max(int(q.alpha),weight))};
                }
            }
            OUTPUT("[DBG][Card] detail id=%d raster=%dx%d\n",id,w,h);
        }
        RwImageDestroy(detail);
    }

    // Give translucent edge samples the same ink backing as the original
    // character art, including the thin ties and the gaps between fingers.
    static void Ink(RwImage* image)
    {
        const int w=RwImageGetWidth(image),h=RwImageGetHeight(image);
        std::vector<RwUInt8> alpha(w*h);
        for (int y=0;y<h;++y)
            for (int x=0;x<w;++x) alpha[y*w+x]=Row(image,y)[x].alpha;
        for (int y=2;y<h-2;++y)
        {
            auto* row=Row(image,y);
            for (int x=2;x<w-2;++x)
            {
                auto& p=row[x];
                if (p.alpha==255) continue;
                int idx=y*w+x;
                int coverage=0;
                for (int j=-2;j<=2;++j)
                    for (int i=-2;i<=2;++i)
                        if (i*i+j*j<=4) coverage=Max(coverage,int(alpha[idx+j*w+i]));
                if (coverage<=p.alpha) continue;
                auto ink=[&](int c) { return RwUInt8((c*p.alpha+6*(coverage-p.alpha))/coverage); };
                p={ink(p.red),ink(p.green),ink(p.blue),RwUInt8(coverage)};
            }
        }
    }
    static RwImage* Figure(RwImage* source,int id,RwTexture* stock)
    {
        const auto& cell=cells[id];
        const auto& art=PortraitFrame::full[id];
        int w=art.width/4,h=art.height/4;
        RwImage* input=Allocate(w,h);
        if (!input) return nullptr;
        for (int y=0;y<h;++y)
        {
            auto* in=Row(source,y+cell.y)+cell.x;
            auto* out=Row(input,y);
            for (int x=0;x<w;++x) out[x]=Sample(in[x],x+cell.x,y+cell.y,cell);
        }
        // Use the same premultiplied contour sampler as the HUD. Only the
        // selected rectangle is resident, never four 2048-square sheets.
        for (int pass=0;pass<2;++pass)
        {
            RwImage* output=Allocate(w*2,h*2);
            if (!output) { RwImageDestroy(input); return nullptr; }
            for (int y=0;y<h*2;++y)
            {
                auto* out=Row(output,y);
                const auto* row=Row(input,y/2);
                const auto* nearRow=Row(input,Clamp(y/2+((y&1)?1:-1),0,h-1));
                for (int x=0;x<w*2;++x)
                {
                    int i=x/2,j=Clamp(i+((x&1)?1:-1),0,w-1);
                    out[x]=DetailFilter::Quarter(row[i],row[j],nearRow[i],nearRow[j]);
                }
            }
            RwImageDestroy(input);
            input=output;
            w*=2; h*=2;
        }
        DetailFace(input,id,stock);
        Ink(input);
        return input;
    }

    static RwImage* ReadLegacy(int index,RwTexture* stock)
    {
        auto* file=std::fopen(sheets[index],"rb");
        if (!file) return nullptr;
        std::fclose(file);
        RwImage* image=RtPNGImageRead(sheets[index]);
        if (!image) return nullptr;
        const int size=index<4 ? 512 : 1254;
        if (RwImageGetWidth(image)!=size || RwImageGetHeight(image)!=size || RwImageGetDepth(image)!=32)
        {
            RwImageDestroy(image);
            return nullptr;
        }
        if (index<4)
        {
            RwImage* pose=Figure(image,index,stock);
            RwImageDestroy(image);
            image=pose;
            if (!image) return nullptr;
        }
        return image;
    }
#endif

    static RwTexture* Read(int index,RwTexture* stock)
    {
#ifdef TARGET_PC
        RwImage* image=EditionArt::Portrait(index);
#else
        RwImage* image=ReadLegacy(index,stock);
#endif
        if (!image) return nullptr;
        auto* raster=RwRasterCreate(RwImageGetWidth(image),RwImageGetHeight(image),32,
                                    rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
        RwTexture* texture=nullptr;
        if (raster && RwRasterSetFromImage(raster,image)) texture=RwTextureCreate(raster);
        RwImageDestroy(image);
        if (!texture && raster) RwRasterDestroy(raster);
        if (texture)
        {
            RwTextureSetFilterMode(texture,rwFILTERLINEAR);
            RwTextureSetAddressing(texture,rwTEXTUREADDRESSCLAMP);
        }
        return texture;
    }
}
