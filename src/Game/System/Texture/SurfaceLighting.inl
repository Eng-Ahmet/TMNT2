// The PC toon pipeline samples these ramps with the animated mesh normals.
// Keep the original shadow, midtone and light values as the colour anchors.
// pat05 is the flat silhouette and must stay flat.
namespace SurfaceLighting
{
    static bool IsRamp(const char* set,const char* name,int w,int h)
    {
        return !std::strcmp(set,"toonPC") && w==16 && h==1 &&
            !std::strncmp(name,"pat0",4) && name[4]>='1' && name[4]<='4' && !name[5];
    }

    static RwRGBA Gradient(const RwRGBA* src,int x)
    {
        const float u=(x+.5f)/256.f;
        const auto smooth=[](float t) {
            t=t<0 ? 0 : t>1 ? 1 : t;
            return t*t*(3-2*t);
        };
        // One broad diffuse transition and a narrower shoulder into direct light.
        const float a=smooth((u-.04f)/.46f), b=smooth((u-.41f)/.49f);
        const auto channel=[&](int low,int mid,int high,float cool) {
            float value=low+(mid-low)*a+(high-mid)*b;
            value+=cool*(1-b) - 7.f*(1-a);
            return RwUInt8(value<0 ? 0 : value>255 ? 255 : value+.5f);
        };
        return {channel(src[0].red,src[6].red,src[15].red,-3.f),
                channel(src[0].green,src[6].green,src[15].green,0.f),
                channel(src[0].blue,src[6].blue,src[15].blue,5.f),255};
    }

    static RwRaster* Ramp(RwRaster* src)
    {
        RwImage* in=RwImageCreate(16,1,32);
        RwImage* out=RwImageCreate(256,1,32);
        RwRaster* dst=nullptr;
        if (in && out && RwImageAllocatePixels(in) && RwImageAllocatePixels(out) &&
            RwImageSetFromRaster(in,src))
        {
            const auto* samples=reinterpret_cast<const RwRGBA*>(RwImageGetPixels(in));
            auto* target=reinterpret_cast<RwRGBA*>(RwImageGetPixels(out));
            for (int x=0;x<256;++x) target[x]=Gradient(samples,x);
            dst=RwRasterCreate(256,1,32,rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            if (dst && !RwRasterSetFromImage(dst,out)) { RwRasterDestroy(dst); dst=nullptr; }
        }
        if (in) RwImageDestroy(in);
        if (out) RwImageDestroy(out);
        return dst;
    }

    // Work in texture space so highlights stay on the painted ridges as the
    // geometry moves. Limit changes at steep colour steps and cutout borders.
    static void Relief(RwImage* image,int scale,SkinTier tier,SurfacePalette::Finish finish)
    {
        using namespace MaterialDetail;
        using SurfacePalette::Finish;
        const bool armour=tier==SkinTier::Equipment || tier==SkinTier::Mechanical || finish==Finish::Metal;
        const bool stone=finish==Finish::Masonry || finish==Finish::Rock;
        const bool skin=tier!=SkinTier::None;
        const int radius=scale, w=RwImageGetWidth(image),h=RwImageGetHeight(image);
        if (w>2048 || scale>4 || (!skin && finish==Finish::None)) return;
        const int rows=2*radius+1;
        const int limit=armour ? 15 : stone ? 12 : skin ? 9 : 7;
        // A ring of original samples prevents directional feedback in the filter.
        RwRGBA original[9][2048];
        for (int y=0;y<h;++y)
        {
            std::memcpy(original[y%rows],SkinDetail::Line(image,y),w*sizeof(RwRGBA));
            if (y<2*radius) continue;
            const auto* p=original[(y-radius)%rows];
            const auto* top=original[(y-2*radius)%rows];
            const auto* bottom=original[y%rows];
            RwRGBA* dest=SkinDetail::Line(image,y-radius);
            for (int x=radius;x<w-radius;++x)
            {
                const auto& c=p[x];
                if ((c.alpha & p[x-radius].alpha & p[x+radius].alpha &
                     top[x].alpha & bottom[x].alpha)!=255) continue;
                const int m=Light(c),l=Light(p[x-radius]),r=Light(p[x+radius]);
                const int up=Light(top[x]),down=Light(bottom[x]);
                const int curvature=4*m-l-r-up-down;
                const int slope=r-l+down-up;
                const int strength=armour ? 4 : stone ? 3 : 2;
                const int contrast=curvature*(skin ? 4 : 3)/32;
                const int relief=SkinDetail::Limit(slope,72)*strength/32;
                const int range=m<128 ? m : 255-m;
                const int cap=range/3<limit ? range/3 : limit;
                const int k=SkinDetail::Limit(contrast+relief,cap);
                dest[x].red=Shade(c.red,k);
                dest[x].green=Shade(c.green,k);
                dest[x].blue=Shade(c.blue,k);
            }
        }
    }
}
