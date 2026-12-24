// Character work is baked once at dictionary load, in the unwrapped texture.
// The original raster, UVs and vertex alpha are never modified.
#include <cmath>

namespace SkinDetail
{
    using MaterialDetail::Light;
    using MaterialDetail::Shade;

    static int Limit(int x,int n) { return x < -n ? -n : (x > n ? n : x); }

    static RwRGBA* Line(RwImage* im,int y)
    {
        return reinterpret_cast<RwRGBA*>(RwImageGetPixels(im)+y*RwImageGetStride(im));
    }

    // Measure both one-texel ink and broader modelling in the original atlas.
    // Write to a separate image to avoid a directional bias on mirrored faces.
    static RwImage* Model(RwImage* src,SkinTier tier)
    {
        const int w=RwImageGetWidth(src), h=RwImageGetHeight(src);
        RwImage* dst=RwImageCreate(w,h,32);
        if (!dst || !RwImageAllocatePixels(dst))
        {
            if (dst) RwImageDestroy(dst);
            return src;
        }
        const bool metal=tier==SkinTier::Mechanical || tier==SkinTier::Equipment;
        const bool organic=tier==SkinTier::Creature || tier==SkinTier::NPC;
        const int radius=w>=256 ? 4 : 2;
        for (int y=0;y<h;++y)
        {
            const auto* r=Line(src,y);
            auto* d=Line(dst,y);
            for (int x=0;x<w;++x)
            {
                auto& p=d[x];
                p=r[x];
                if (p.alpha!=255 || x==0 || x+1==w || y==0 || y+1==h) continue;
                const int l=Light(p);
                if (l<5 || l>250) continue;
                const auto& a=r[x-1];
                const auto& b=r[x+1];
                const auto& c=Line(src,y-1)[x];
                const auto& e=Line(src,y+1)[x];
                if ((a.alpha&b.alpha&c.alpha&e.alpha)!=255) continue;
                const int fine=l-(Light(a)+Light(b)+Light(c)+Light(e)+2)/4;
                int volume=0;
                if (x>=radius && x+radius<w && y>=radius && y+radius<h)
                {
                    // Soft clipping avoids halos from adjacent UV islands.
                    const auto tap=[l](RwRGBA q){ return q.alpha==255 ? Limit(l-Light(q),32) : 0; };
                    volume=(tap(r[x-radius])+tap(r[x+radius])+tap(Line(src,y-radius)[x])+
                            tap(Line(src,y+radius)[x]))/4;
                }
                const int relief=Limit(fine*(metal?6:4)/8,organic?10:14)+volume*(metal?5:3)/8;
                // Lift midtone detail while reserving the black toon outlines.
                const int light=l<64 ? l : (255-l)/3;
                int value=relief+light/(metal?4:6);
                if (metal && l>130) value+=light/3;
                const int sat=organic?12:9;
                p.red=Shade(p.red,value+(int(p.red)-l)/sat);
                p.green=Shade(p.green,value+(int(p.green)-l)/sat);
                p.blue=Shade(p.blue,value+(int(p.blue)-l)/sat);
            }
        }
        RwImageDestroy(src);
        return dst;
    }

    struct Point { float x,y; };
    struct Ink { int r,g,b; float opacity; };
    struct Canvas
    {
        RwImage* image;
        int scale;
        float offset=0;

        // Quadratic eyelids with subpixel coverage. Coordinates are measured
        // on the source UV islands, not the output resolution or screen.
        void Stroke(Point a,Point b,Point c,float width,Ink ink,bool taper=true) const
        {
            const int w=RwImageGetWidth(image),h=RwImageGetHeight(image);
            const float radius=0.5f*width;
            const auto lo=[](float x,float y,float z){ return x<y ? (x<z?x:z) : (y<z?y:z); };
            const int x0=int((lo(a.x,b.x,c.x)-radius-1)*scale);
            const int x1=int((-lo(-a.x,-b.x,-c.x)+radius+1)*scale);
            const int y0=int((offset+lo(a.y,b.y,c.y)-radius-1)*scale);
            const int y1=int((offset-lo(-a.y,-b.y,-c.y)+radius+1)*scale);
            const float inv=1.0f/scale;
            constexpr int steps=12;
            Point curve[steps+1];
            for (int j=0;j<=steps;++j)
            {
                const float t=float(j)/steps,s=1-t;
                curve[j]={s*s*a.x+2*t*s*b.x+t*t*c.x,s*s*a.y+2*t*s*b.y+t*t*c.y+offset};
            }
            for (int y=y0<0?0:y0;y<y1 && y<h;++y)
            {
                auto* row=Line(image,y);
                for (int x=x0<0?0:x0;x<x1 && x<w;++x)
                {
                    auto& p=row[x];
                    if (p.alpha!=255) continue;
                    float nearest=1.e6f,path=0;
                    for (int j=0;j<steps;++j)
                    {
                        const float dx=curve[j+1].x-curve[j].x,dy=curve[j+1].y-curve[j].y;
                        const float u=(x+.5f)*inv-curve[j].x,v=(y+.5f)*inv-curve[j].y;
                        float t=(u*dx+v*dy)/(dx*dx+dy*dy+1.e-7f);
                        t=t<0?0:(t>1?1:t);
                        const float d=(u-dx*t)*(u-dx*t)+(v-dy*t)*(v-dy*t);
                        if (d<nearest) { nearest=d; path=(j+t)/steps; }
                    }
                    const float r=taper?radius*(.18f+3.28f*path*(1-path)):radius;
                    float f=.5f+(r-std::sqrt(nearest))*scale;
                    if (f<=0) continue;
                    f=(f>1?1:f)*ink.opacity;
                    p.red=RwUInt8(p.red+f*(ink.r-p.red)+.5f);
                    p.green=RwUInt8(p.green+f*(ink.g-p.green)+.5f);
                    p.blue=RwUInt8(p.blue+f*(ink.b-p.blue)+.5f);
                }
            }
        }

        void Glint(float x,float y,float size) const
        {
            Stroke({x,y},{x,y},{x,y},size,{255,251,237,.91f},false);
        }
    };

    static const char* Features(RwImage* image,int scale,const char* name,int slot)
    {
        if (RwImageGetWidth(image)!=256*scale) return "contour";
        Canvas pen{image,scale};
        const Ink black{9,7,15,.90f}, white{255,255,255,.92f}, umber{55,25,16,.78f};
        const Ink scarlet{255,23,26,.98f}, gold{255,242,65,.93f};
        const auto is=[name](const char* s){return !std::strcmp(name,s);};
        if (is("foot_s") || is("l_foot"))
        {
            const float x=is("foot_s")?230.f:4.f, y=is("foot_s")?23.f:38.5f;
            const float end=is("foot_s")?246.f:24.f;
            pen.Stroke({x-1,y},{x+8,y-2},{end+1,y-8},1.6f,black);
            pen.Stroke({x,y},{end-6,y+12},{end,y-7},1.25f,black);
            pen.Stroke({x+1,y+.2f},{end-5,y+4},{end-1,y-6},5.6f,{255,225,129,.89f});
            return "visor";
        }
        if (is("foot_tech"))
        {
            pen.Stroke({5,74},{8,68},{24,65},1.6f,black);
            pen.Stroke({7,75},{10,70},{23,67},2.1f,{255,166,63,.95f});
            pen.Glint(21,68,1.8f);
            return "lens";
        }
        if (RwImageGetHeight(image)!=256*scale) return "contour";
        if (is("utrom_HD") || is("gdB") || is("guardman_c"))
        {
            const bool big=is("utrom_HD");
            const float x=big?226.f:(is("gdB")?110.5f:110.4f);
            const float y=big?140.5f:(is("gdB")?149.4f:133.6f);
            const float r=big?4.1f:3.f;
            pen.Stroke({x,y},{x,y},{x,y},r*2.35f,{63,1,16,.91f},false);
            pen.Stroke({x,y},{x,y},{x,y},r*1.72f,{232,13,28,.88f},false);
            pen.Glint(x-r*.32f,y-r*.39f,r*.78f);
            pen.Stroke({x-2*r,y+r},{x,y+3*r},{x+2*r,y+r},1.1f,{137,250,255,.68f});
            return "lens";
        }
        if (is("gdA") || is("pdg") || is("foot_t"))
        {
            if (is("gdA"))
            {
                pen.Stroke({164,56},{170,53},{180,54},1.1f,umber);
                pen.Glint(172,55,1.15f);
            }
            else if (is("pdg"))
            {
                pen.Stroke({115,119},{123,128},{143,114},1.5f,black);
                pen.Stroke({120,124},{131,134},{139,121},1.3f,black);
                pen.Glint(128,122,1.7f);
            }
            else
            {
                pen.Stroke({108,32},{115,31},{123,28},1.1f,black);
                pen.Stroke({111,32},{116,32},{120,30},1.38f,{255,223,148,.94f});
            }
            return "iris";
        }
        if (is("dorako") || is("razorfist") || is("stonebiter"))
        {
            if (is("dorako"))
            {
                pen.Glint(39.6f,70.2f,1.55f);
            }
            else if (is("razorfist"))
            {
                pen.Stroke({160,56},{166,54},{170,51},1.1f,black);
                pen.Glint(166.4f,54.7f,1.3f);
            }
            else
                pen.Stroke({121,40},{129,40},{134,34},2.45f,scarlet);
            return "iris";
        }
        if (!std::strncmp(name,"turtle",6))
        {
            const bool leo=std::strstr(name,"leo")!=nullptr,don=std::strstr(name,"don")!=nullptr;
            const bool mike=std::strstr(name,"mic")!=nullptr;
            if (std::strstr(name,"exa")) pen.offset=leo||don?-8.f:-9.f;
            if (std::strstr(name,"exb")) pen.offset=-7;
            if (leo || std::strstr(name,"rap"))
            {
                pen.Stroke({12,29},{26,29},{leo?43.f:47.f,21},1.6f,black);
                pen.Stroke({19,28.5f},{31,leo?18.f:20.f},{44,leo?25.f:21.5f},1.55f,black);
                pen.Stroke({18,28.7f},{30,leo?34.f:33.f},{44,leo?25.f:21.5f},1.45f,black);
                pen.Stroke({20,28.2f},{30,leo?25.f:27.f},{42,leo?24.7f:22.3f},leo?5.4f:4.2f,white);
                pen.Stroke({29,32},{38,34},{49,26},.9f,black);
            }
            else if (don || mike)
            {
                const float x=don?30.25f:32.f,y=don?26.55f:27.f;
                pen.Stroke({x,y},{x,y},{x,y},17.2f,black,false);
                pen.Stroke({x,y},{x,y},{x,y},14.6f,{239,241,245,.87f},false);
                pen.Stroke({x-6,y+2},{x,y+8},{x+6,y},3.f,white);
                pen.Stroke({x-16,y-2},{x-1,y-14},{x+17,y-3},1.3f,black);
            }
            return "mask";
        }
        if (slot==0 || slot==1 || is("shr_k") || is("feu_shr"))
        {
            const float x=slot==0?13.f:(slot==1?128.5f:5.f);
            const float y=slot==0?39.f:(is("shr_k")?18.f:20.f);
            const float len=slot==0?14.f:(is("feu_shr")?14.f:9.f);
            pen.Stroke({x-1,y},{x+len*.6f,y-1},{x+len,y-5},5.f,{220,7,7,.35f});
            pen.Stroke({x,y},{x+len*.63f,y},{x+len,y-4},2.9f,scarlet);
            pen.Stroke({x+1,y},{x+len*.6f,y-1},{x+len,y-4},1.05f,{255,157,94,.95f});
            if (slot==1)
                pen.Stroke({124,25},{131,29},{143,21},.85f,{206,213,225,.74f});
            return "visor";
        }
        if (slot==3)
        {
            pen.Stroke({80,118},{89,123},{101,123.5f},1.6f,umber);
            pen.Stroke({84,121},{89,127},{96,125},1.1f,black);
            pen.Stroke({82,119},{88,120},{98,122},1.15f,{255,222,161,.83f});
            pen.Glint(88.8f,123.2f,.96f);
            pen.Stroke({86,150},{98,147.5f},{107,150},1.f,umber);
            pen.Stroke({90,152},{98,150},{104,152},1.1f,{252,212,159,.8f});
            return "brow";
        }
        if (slot==8)
        {
            pen.Stroke({17,45},{25,32},{37,42},1.65f,black);
            pen.Stroke({16,45},{25,49},{34,41},1.32f,umber);
            pen.Stroke({13,39},{27,22},{40,32},1.65f,black);
            pen.Glint(24.2f,40,1.7f);
            return "iris";
        }
        if (slot==11 || is("karai_tx"))
        {
            pen.Stroke({44,92},{66,85},{88,106},2.2f,{53,17,14,.91f});
            pen.Stroke({49,98},{65,111},{80,104},1.22f,umber);
            pen.Stroke({41,92},{48,95},{58,89},1.9f,{138,19,17,.87f});
            pen.Glint(63.3f,98.8f,2.1f);
            return "iris";
        }
        if (slot==7 || slot==10)
        {
            if (slot==7)
            {
                pen.Stroke({11,74},{19,62},{38,60},1.65f,black);
                pen.Stroke({12,74},{22,79},{33,72},1.12f,black);
                pen.Glint(23,66,1.45f);
            }
            else
            {
                pen.Stroke({208,235},{216,220},{229,230},1.45f,black);
                pen.Glint(215.8f,231.7f,1.75f);
            }
            return "iris";
        }
        if (slot==9 || is("slush"))
        {
            pen.Stroke({8,21},{21,20},{32,17},4.6f,gold);
            pen.Stroke({8,20},{22,18},{31,17},1.3f,white);
            return "visor";
        }
        return "contour";
    }
}
