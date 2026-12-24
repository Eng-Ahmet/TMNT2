#include "DetailFilter.hpp"
#include "SpriteCache.hpp"
#include "TextureScale.hpp"
#include "MaterialDetail.inl"
#include "SkinDetail.inl"
#include "Presentation.inl"
#include "SurfaceLighting.inl"
#ifndef TMNT_PREVIEW
#include "System/Common/Configure.hpp"
#include "System/Common/SceneQA.hpp"
#endif

namespace TextureDetail
{
    static RwRaster* enhanced[8192];
    static int count = 0;
    static int pixels = 0;
    // Budget for replacement RGBA rasters in the 32-bit process. Leave
    // headroom for fighters, effects and HUD when large maps load first.
    static constexpr int maxPixels=56*1024*1024;
    static constexpr int worldPixels=42*1024*1024;
    static bool OriginalSkins()
    {
#ifdef TMNT_PREVIEW
        return false;
#else
        return CConfigure::CheckArg("originalskins");
#endif
    }

    static int Index(const RwRaster* raster)
    {
        for (int i = count - 1; i >= 0; --i)
            if (enhanced[i] == raster) return i;
        return -1;
    }

    static RwTexture* Forget(RwTexture* texture, void*)
    {
        RwRaster* raster = RwTextureGetRaster(texture);
        int i = Index(raster);
        if (i >= 0)
        {
            pixels -= RwRasterGetWidth(raster) * RwRasterGetHeight(raster);
            enhanced[i] = enhanced[--count];
        }
        return texture;
    }

    static void RefineParticle(RwRGBA& p,RwRGBA source,SurfacePalette::Effect effect)
    {
        // Keep the interpolated coverage, including additive falloffs. Rebuild
        // colour from the nearest source sample without whitening saturated fire
        // or turning black parts of additive textures into a visible grey halo.
        using SurfacePalette::Effect;
        if (effect==Effect::Soft || source.alpha<16 || p.alpha<16) return;
        const int weight=effect==Effect::Ink ? 12 : effect==Effect::Arc ? 9 : 6;
        const int coverage=p.alpha<source.alpha?p.alpha:source.alpha;
        const int amount=weight*(coverage<128?coverage:128);
        const auto channel=[amount](int base,int target) {
            const int delta=(target-base)*amount/2048;
            return MaterialDetail::Shade(base,delta<-18?-18:delta>18?18:delta);
        };
        p.red=channel(p.red,source.red);
        p.green=channel(p.green,source.green);
        p.blue=channel(p.blue,source.blue);
    }

    // The three brush symbols and the small figure have a soft ink edge
    // even in the external sprite set. Fit the transition inside the local
    // colour range. Never apply this to recovery glows, the fill or an atlas.
    static void ResolveMeterInk(RwImage* card, const HD::Sprite& entry)
    {
        if (std::strcmp(entry.set,"gg_guage") || entry.width!=256 || entry.height!=256)
            return;
        if (std::strcmp(entry.name,"gg_guage_type_katsu") &&
            std::strcmp(entry.name,"gg_guage_type_ki") &&
            std::strcmp(entry.name,"gg_guage_type_chu") &&
            std::strcmp(entry.name,"gg_deku"))
            return;
        const auto row=[card](int y) {
            return reinterpret_cast<RwRGBA*>(RwImageGetPixels(card)+RwImageGetStride(card)*y);
        };
        // Ring buffer of unmodified rows. Transparent pixels carry arbitrary
        // colours, so only restore colour in fully covered neighbourhoods.
        RwRGBA source[5][256];
        for (int y=0;y<256;++y)
        {
            std::memcpy(source[y%5],row(y),sizeof(source[0]));
            if (y<4) continue;
            const auto* mid=source[(y-2)%5];
            auto* out=row(y-2);
            for (int x=2;x<254;++x)
            {
                const RwRGBA p=mid[x], l=mid[x-2], r=mid[x+2], a=source[(y-4)%5][x], b=source[y%5][x];
                if (!p.alpha) continue;
                auto ink=[](int v,int i,int j,int k,int m,int strength)->RwUInt8 {
                    int lo=v,hi=v;
                    for (int sample:{i,j,k,m}) { if(sample<lo)lo=sample; if(sample>hi)hi=sample; }
                    if (hi-lo<24) return RwUInt8(v);
                    const int value=v+(4*v-i-j-k-m)*strength/16;
                    return RwUInt8(value<lo?lo:value>hi?hi:value);
                };
                out[x].alpha=ink(p.alpha,l.alpha,r.alpha,a.alpha,b.alpha,5);
                if (p.alpha<232 || l.alpha<192 || r.alpha<192 || a.alpha<192 || b.alpha<192) continue;
                out[x].red=ink(p.red,l.red,r.red,a.red,b.red,7);
                out[x].green=ink(p.green,l.green,r.green,a.green,b.green,7);
                out[x].blue=ink(p.blue,l.blue,r.blue,a.blue,b.blue,7);
            }
        }
    }

    static void Enhance(RwTexture* texture, const char* set)
    {
        RwRaster* src = RwTextureGetRaster(texture);
        if (!src || count == 8192 || RwRasterGetNumLevels(src) > 1) return;
        const int w = RwRasterGetWidth(src), h = RwRasterGetHeight(src);
        const auto kind=DetailFor(set);
        if (kind==DetailKind::Original)
        {
            if (Index(src)>=0 || pixels+256>maxPixels ||
                !SurfaceLighting::IsRamp(set,RwTextureGetName(texture),w,h)) return;
            RwRaster* ramp=SurfaceLighting::Ramp(src);
            if (ramp && RwTextureSetRaster(texture,ramp))
            {
                enhanced[count++]=ramp;
                pixels+=256;
                RwRasterDestroy(src);
                OUTPUT("[DBG][Lighting] %s light ramp 16 -> 256\n",RwTextureGetName(texture));
            }
            else if (ramp) RwRasterDestroy(ramp);
            return;
        }
        if (kind==DetailKind::Fixed)
        {
            if (Index(src)>=0 || w<=0 || h<=0 || w>1024 || h>1024 || pixels+w*h>maxPixels) return;
            RwImage* card=RwImageCreate(w,h,32);
            if (card && RwImageAllocatePixels(card) && RwImageSetFromRaster(card,src))
            {
                Presentation::Fixed(card,Presentation::Interface(set,RwTextureGetName(texture)));
                auto* dst=RwRasterCreate(w,h,32,rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
                if (dst && RwRasterSetFromImage(dst,card) && RwTextureSetRaster(texture,dst))
                {
                    enhanced[count++]=dst;
                    pixels+=w*h;
                    RwRasterDestroy(src);
                }
                else if (dst) RwRasterDestroy(dst);
            }
            if (card) RwImageDestroy(card);
            return;
        }
        if (kind==DetailKind::Sprite)
        {
            const auto* entry=HD::Find(set,RwTextureGetName(texture),w,h);
            if (!entry || Index(src)>=0 || pixels+entry->width*entry->height>maxPixels) return;
            RwImage* card=SpriteCache::Read(entry->path,entry->width,entry->height);
            if (card) { OUTPUT("[DBG][SpriteCache] %s\n",entry->path); }
            else card=RtPNGImageRead(entry->path);
            RwRaster* dst=nullptr;
            if (card && RwImageGetDepth(card)==32 && RwImageGetWidth(card)==entry->width &&
                RwImageGetHeight(card)==entry->height)
            {
                ResolveMeterInk(card,*entry);
                if (!std::strcmp(set,"gg_status") || !std::strcmp(set,"item"))
                    Presentation::Fixed(card,Presentation::Interface(set,entry->name));
                else if (std::strstr(entry->name,"waku"))
                    Presentation::Fixed(card,Presentation::Style::Alloy);
                dst=RwRasterCreate(entry->width,entry->height,32,rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            }
            if (dst && RwRasterSetFromImage(dst,card) && RwTextureSetRaster(texture,dst))
            {
                enhanced[count++]=dst;
                pixels+=entry->width*entry->height;
                RwRasterDestroy(src);
                OUTPUT("[DBG][HD] %s %dx%d -> %dx%d\n",entry->path,w,h,entry->width,entry->height);
            }
            else
            {
                if (dst) RwRasterDestroy(dst);
                OUTPUT("[DBG][HD] retained original for %s\n",entry->path);
            }
            if (card) RwImageDestroy(card);
            return;
        }
        // Keep small ramps, masks, and oversized resources intact.
        if (w < 8 || h < 8 || w > 1024 || h > 1024 ||
            pixels + 4*w*h > maxPixels || Index(src) >= 0) return;
        const char* label=RwTextureGetName(texture);
        const bool effect=kind==DetailKind::Effect;
        const bool world=kind==DetailKind::Surface && std::strcmp(set,"player") &&
            std::strncmp(set,"enemy",5);
        if ((world || effect) && SurfacePalette::Data(label)) return;
        const auto particle=effect?SurfacePalette::Particle(label):SurfacePalette::Effect::Soft;
        RwImage* in = RwImageCreate(w,h,32);
        RwImage* out = RwImageCreate(w*2,h*2,32);
        if (in && out && RwImageAllocatePixels(in) && RwImageAllocatePixels(out) &&
            RwImageSetFromRaster(in,src))
        {
#ifndef TMNT_PREVIEW
            // Fingerprint the original before SkinDetail can replace it.
            // Exclude row-alignment bytes, include the alpha channel.
            unsigned int fingerprint=2166136261u;
            if (SceneQA::Enabled())
            {
                for (int y=0;y<h;++y)
                {
                    const auto* rgba=RwImageGetPixels(in)+y*RwImageGetStride(in);
                    for (int i=0;i<4*w;++i)
                        fingerprint=(fingerprint^rgba[i])*16777619u;
                }
            }
#endif
            const auto tier=kind==DetailKind::Surface && !OriginalSkins() ?
                SkinTierFor(set,label,w,h) : SkinTier::None;
            const bool skin=tier!=SkinTier::None;
            const auto layer = kind==DetailKind::Surface &&
                (!skin || MaterialDetail::Portrait(set,label)>=0) ?
                MaterialDetail::Select(set,label,w,h) : MaterialDetail::Layer{nullptr,0,false,false};
            if (skin) in=SkinDetail::Model(in,tier);
            using Presentation::Style;
            using SurfacePalette::Finish;
            const auto style=kind==DetailKind::Interface ? Presentation::Interface(set,label) :
                tier==SkinTier::Mechanical || tier==SkinTier::Equipment || layer.finish==Finish::Metal ? Style::Alloy :
                tier==SkinTier::Costume || layer.finish==Finish::Cloth ? Style::Cloth :
                skin ? Style::Art :
                layer.finish==Finish::Rock || layer.finish==Finish::Masonry ? Style::Stone : Style::None;
            const bool glyph=!std::strncmp(label,"chsel_name_",11) ||
                !std::strncmp(label,"chsel_turn_",11) || std::strstr(label,"_text_");
            const bool selection=!std::strcmp(set,"charselect") && !OriginalSkins();
            const bool portrait=selection && !std::strncmp(label,"chsel_chara_",12);
            const bool trim=selection && (!std::strcmp(label,"chsel_waku") ||
                !std::strncmp(label,"chsel_icon_",11) || !std::strncmp(label,"chsel_ya_",9));
            const bool menuArt=!std::strcmp(set,"Title") || !std::strcmp(set,"charselect") ||
                !std::strncmp(set,"area_",5) || !std::strcmp(set,"Options") || !std::strncmp(set,"result",6);
            const auto row = [in](int y) {
                return reinterpret_cast<const RwRGBA*>(RwImageGetPixels(in) + y*RwImageGetStride(in));
            };
            for (int y = 0; y < 2*h; ++y)
            {
                const int iy = y/2;
                const int ny = (y&1) ? (iy+1<h ? iy+1 : iy) : (iy>0 ? iy-1 : iy);
                const RwRGBA* r = row(iy);
                const RwRGBA* n = row(ny);
                RwRGBA* dest = reinterpret_cast<RwRGBA*>(RwImageGetPixels(out) + y*RwImageGetStride(out));
                for (int x = 0; x < w; ++x)
                {
                    const int left = x ? x-1 : x;
                    const int right = x+1<w ? x+1 : x;
                    dest[2*x] = DetailFilter::Quarter(r[x], r[left], n[x], n[left]);
                    dest[2*x+1] = DetailFilter::Quarter(r[x], r[right], n[x], n[right]);
                    if (kind==DetailKind::Interface || kind==DetailKind::Effect)
                    {
                        // Preserve the palette of menu art and the alpha ramp of additive effects.
                        for (int j=0;j<2;++j)
                        {
                            auto& p=dest[2*x+j];
                            if (effect)
                            {
                                RefineParticle(p,r[x],particle);
                                continue;
                            }
                            // Recover coverage on hard glyph edges only. Preserve ramps on particles.
                            if (glyph && (r[x].alpha==0 || r[x].alpha==255))
                                p.alpha=RwUInt8((3*int(p.alpha)+r[x].alpha+2)/4);
                            if (p.alpha<16 || r[x].alpha<16) continue;
                            const int delta=MaterialDetail::Light(r[x])-MaterialDetail::Light(p);
                            int edge=glyph ? delta : (portrait ? delta/3 : (menuArt ? (3*delta)/4 : delta/2));
                            edge=edge<-12 ? -12 : (edge>12 ? 12 : edge);
                            p.red=MaterialDetail::Shade(p.red,edge);
                            p.green=MaterialDetail::Shade(p.green,edge);
                            p.blue=MaterialDetail::Shade(p.blue,edge);
                        }
                    }
                }
            }
            if (style!=Style::None) Presentation::Fixed(out,style);
            int scale=2;
            const bool solid=world && !skin && layer.finish!=Finish::None && layer.world;
            const bool fineWorld=solid && w<=256 && h<=256 && pixels+16*w*h<=worldPixels;
            if ((fineWorld || skin || portrait || trim || (layer.painted && layer.page && w==256 && h==256) ||
                ((glyph || style==Style::Ink || style==Style::Panel) && w<=256 && h<=256)) && w<=512 && h<=512 && pixels+16*w*h<=maxPixels)
            {
                RwImage* fine=RwImageCreate(4*w,4*h,32);
                if (fine && RwImageAllocatePixels(fine))
                {
                    const auto mid=[out](int y) {
                        return reinterpret_cast<const RwRGBA*>(RwImageGetPixels(out)+y*RwImageGetStride(out));
                    };
                    for (int y=0;y<4*h;++y)
                    {
                        const int cy=y/2;
                        const auto* a=mid(cy);
                        const auto* b=mid((y&1) ? (cy+1<2*h ? cy+1 : cy) : (cy ? cy-1 : cy));
                        const auto* prev=mid(cy ? cy-1 : cy);
                        const auto* next=mid(cy+1<2*h ? cy+1 : cy);
                        auto* d=reinterpret_cast<RwRGBA*>(RwImageGetPixels(fine)+y*RwImageGetStride(fine));
                        for (int x=0;x<2*w;++x)
                        {
                            const int l=x ? x-1 : x, r=x+1<2*w ? x+1 : x;
                            d[x*2]=DetailFilter::Quarter(a[x],a[l],b[x],b[l]);
                            d[x*2+1]=DetailFilter::Quarter(a[x],a[r],b[x],b[r]);
                            if (portrait && (a[x].alpha&a[l].alpha&a[r].alpha&
                                prev[x].alpha&next[x].alpha)==255)
                            {
                                // Recover fine lines on eyes and hair. Bound contrast
                                // to avoid strengthening the white exterior stroke.
                                using namespace MaterialDetail;
                                const int avg=(Light(a[l])+Light(a[r])+Light(prev[x])+Light(next[x])+2)/4;
                                const int k=SkinDetail::Limit((Light(a[x])-avg)/3,9);
                                for (int j=0;j<2;++j)
                                {
                                    auto& p=d[2*x+j];
                                    p.red=Shade(p.red,k);
                                    p.green=Shade(p.green,k);
                                    p.blue=Shade(p.blue,k);
                                }
                            }
                        }
                    }
                    RwImageDestroy(out);
                    out=fine;
                    scale=4;
                }
                else if (fine) RwImageDestroy(fine);
            }
            if (layer.page || (skin && layer.character==0))
            {
                int columns[2048];
                for (int x = 0; x < scale*w; ++x)
                    columns[x] = MaterialDetail::Grid(x,scale*w);
                for (int y = 0; y < scale*h; ++y)
                {
                    const int v = MaterialDetail::Grid(y,scale*h);
                    RwRGBA* dest = reinterpret_cast<RwRGBA*>(RwImageGetPixels(out) + y*RwImageGetStride(out));
                    for (int x = 0; x < scale*w; ++x)
                    {
                        if (skin)
                        {
                            if (layer.character==0) layer.Grade(dest[x],columns[x],v);
                            if (layer.page) layer.ApplySkin(dest[x],x,y,scale*w);
                            continue;
                        }
                        // Recover real contour contrast from the source, independently
                        // of the painted layer. Exclude cutouts and the tile perimeter.
                        const int u=x/scale, t=y/scale;
                        if (u>0 && u+1<w && t>0 && t+1<h && dest[x].alpha==255)
                        {
                            const RwRGBA* r=row(t);
                            const RwRGBA a=r[u-1], b=r[u+1], c=row(t-1)[u], d=row(t+1)[u];
                            if ((a.alpha & b.alpha & c.alpha & d.alpha)==255 && (!layer.world || r[u].alpha==255))
                            {
                                using namespace MaterialDetail;
                                const int k=layer.Contour(Light(r[u]),Light(a),Light(b),Light(c),Light(d),Light(dest[x]));
                                dest[x].red=Shade(dest[x].red,k);
                                dest[x].green=Shade(dest[x].green,k);
                                dest[x].blue=Shade(dest[x].blue,k);
                            }
                        }
                        layer.Grade(dest[x],columns[x],v);
                        if (scale==4 && layer.painted) layer.Apply(dest[x],x,y,1024);
                        else layer.Apply(dest[x], columns[x], v);
                    }
                }
            }
            if (skin || solid) SurfaceLighting::Relief(out,scale,tier,layer.finish);
            // The archive mixes tiles and atlases. Do not wrap distinct islands into
            // each other. Preserve source perimeter samples and ease in the new detail.
            if (!std::strcmp(set,"maptex"))
            {
                const int width=scale*w,height=scale*h,fade=2*scale;
                for (int y=0;y<height;++y)
                {
                    const int dy=y<height-1-y ? y : height-1-y;
                    auto* d=SkinDetail::Line(out,y);
                    for (int x=0;x<width;++x)
                    {
                        if (dy>=fade && x==fade) x=width-fade;
                        const int dx=x<width-1-x ? x : width-1-x;
                        const int edge=dx<dy ? dx : dy;
                        if (!edge) d[x]=row(y/scale)[x/scale];
                        else if (d[x].alpha==255 && row(y/scale)[x/scale].alpha==255)
                        {
                            const auto& a=row(y/scale)[x/scale];
                            auto mix=[edge,fade](int p,int q){return RwUInt8((p*(fade-edge)+q*edge+fade/2)/fade);};
                            d[x].red=mix(a.red,d[x].red);
                            d[x].green=mix(a.green,d[x].green);
                            d[x].blue=mix(a.blue,d[x].blue);
                        }
                    }
                }
            }
            const char* feature=skin ? SkinDetail::Features(out,scale,label,layer.character) : nullptr;
            RwRaster* dst = RwRasterCreate(scale*w,scale*h,32,rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            if (dst && RwRasterSetFromImage(dst,out) && RwTextureSetRaster(texture,dst))
            {
                enhanced[count++] = dst;
                pixels += w*h*scale*scale;
#ifndef TMNT_PREVIEW
                // Many LPACs reuse a set and texture name. Identify source
                // pixels only during capture, excluding row-alignment bytes.
                if (SceneQA::Enabled())
                {
                    OUTPUT("[DBG][RasterQA] %s %s source=%dx%d rgba=%08X output=%dx%d\n",
                           set,label,w,h,fingerprint,RwRasterGetWidth(dst),RwRasterGetHeight(dst));
                }
#endif
                if (skin || layer.painted) { OUTPUT("[DBG][Skin] %s %s %dx%d\n",set,label,scale*w,scale*h); }
                if (skin) { OUTPUT("[DBG][Surface] %s %s tier=%d detail=%s scale=%d\n",set,label,int(tier),feature,scale); }
                if ((world && !skin) || effect) { OUTPUT("[DBG][QHD] %s %s finish=%d page=%d fx=%d scale=%d\n",
                    set,label,int(layer.finish),int(layer.page!=nullptr),effect?int(particle):-1,scale); }
                RwRasterDestroy(src);
            }
            else if (dst)
                RwRasterDestroy(dst);
        }
        if (out) RwImageDestroy(out);
        if (in) RwImageDestroy(in);
    }
}
