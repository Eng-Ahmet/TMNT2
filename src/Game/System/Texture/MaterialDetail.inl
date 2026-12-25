#include "rtpng.h"
#include <cstring>
#include "SurfacePalette.hpp"
#if defined(TARGET_PC) && !defined(TMNT_PREVIEW)
#include "System/PC/EditionArt.hpp"
#endif

namespace MaterialDetail
{
    // One entry per quadrant. The base texture still owns UV seams, hue and opacity.
    static const char* const files[] = {
        "../assets/materials/guard.png", "../assets/materials/turtles.png",
        "../assets/materials/allies.png", "../assets/materials/surfaces.png",
        "../assets/materials/nature.png"
    };
    static RwImage* pages[COUNT_OF(files)] = {};
    static bool tried[COUNT_OF(files)] = {};

    static void Release()
    {
        for (int i = 0; i < int(COUNT_OF(files)); ++i)
        {
            if (pages[i]) RwImageDestroy(pages[i]);
            pages[i] = nullptr;
            tried[i] = false;
        }
    }

    static RwImage* Page(int i)
    {
        if (!tried[i])
        {
            tried[i] = true;
            RwImage* image = nullptr;
#if defined(TARGET_PC) && !defined(TMNT_PREVIEW)
            image = EditionArt::Material(i);
#endif
            if (!image) image = RtPNGImageRead(files[i]);
            if (image && RwImageGetDepth(image) == 32 &&
                RwImageGetWidth(image) == 1254 && RwImageGetHeight(image) == 1254)
                pages[i] = image;
            else if (image)
                RwImageDestroy(image);
            OUTPUT("[DBG][Material] file=%s loaded=%d\n", files[i], int(pages[i] != nullptr));
        }
        return pages[i];
    }

    static int Portrait(const char* set, const char* name)
    {
        // scripts/remaster/audit.py verifies identical source pixels across variants.
        // Match the texture too, so accessories never inherit face details.
        if (!std::strcmp(name, "foot_elt"))
        {
            const char* guards[] = { "enemy076","enemy077","enemy078","enemy079",
                                     "enemy092","enemy093","enemy094","enemy095" };
            for (const char* guard : guards)
                if (!std::strcmp(set, guard)) return 0;
        }
        if (!std::strcmp(set, "enemy090") && !std::strcmp(name, "s_shr")) return 1;
        if ((!std::strcmp(set, "enemy082") || !std::strcmp(set, "enemy083")) &&
            !std::strcmp(name, "hun")) return 3;
        if (!std::strcmp(set, "enemy085") && !std::strcmp(name, "usagi_tx")) return 7;
        if (!std::strcmp(set, "enemy096") && !std::strcmp(name, "Splinter")) return 10;
        if (std::strcmp(set, "player")) return -1;
        const char* names[] = { "turtles_leo", "turtles_don", "turtles_mic", "turtles_rap",
                                "cas", "slush", "Splinter", "karai.2_tx" };
        const int slots[] = { 2,4,5,6,8,9,10,11 };
        for (int i = 0; i < 8; ++i)
            if (!std::strcmp(name, names[i])) return slots[i];
        return -1;
    }

    static int Light(RwRGBA p)
    {
        return (int(p.red) + 2*int(p.green) + int(p.blue)) / 4;
    }

    static int Sample(RwImage* page, int x, int y)
    {
        const RwUInt8* row = RwImageGetPixels(page) + y*RwImageGetStride(page);
        return Light(reinterpret_cast<const RwRGBA*>(row)[x]);
    }

    static RwUInt8 Shade(int channel, int change)
    {
        const int value = channel + change;
        return static_cast<RwUInt8>(value < 0 ? 0 : (value > 255 ? 255 : value));
    }

    // Include both edges even for non-square tiles and sub-512 outputs.
    static int Grid(int index, int length)
    {
        return (index * 511 + (length - 1)/2) / (length - 1);
    }

    struct Layer
    {
        RwImage* page;
        int slot;
        bool painted;
        bool world;
        int character = -1;
        SurfacePalette::Finish finish = SurfacePalette::Finish::None;

        // Recover the source-side colour of each quarter sample at a contour.
        // The signed correction follows the texel's own gradients. Keep flat
        // panels flat and bound both sides by the four-neighbour envelope.
        int Contour(int center,int left,int right,int up,int down,int sample) const
        {
            const int avg=(left+right+up+down+2)/4;
            int edge=(center-avg)/2;
            if (world)
            {
                const int amount=SurfacePalette::For(finish).contour;
                edge=(edge*(16-amount)+(center-sample)*amount)/16;
                const int loLR=left<right?left:right, loUD=up<down?up:down;
                const int hiLR=left>right?left:right, hiUD=up>down?up:down;
                const int low=loLR<loUD?loLR:loUD, high=hiLR>hiUD?hiLR:hiUD;
                const int floor=(low<center?low:center)-4-sample;
                const int ceiling=(high>center?high:center)+4-sample;
                edge=edge<floor?floor:edge>ceiling?ceiling:edge;
            }
            return edge<-14 ? -14 : edge>14 ? 14 : edge;
        }

        void Grade(RwRGBA& p,int x,int y) const
        {
            if (p.alpha<240 || (world && p.alpha!=255)) return;
            const int l=Light(p);
            if (character==0)
            {
                // Preserve the eye island and red trim. The warm hat panels
                // on foot_elt share neither the hand nor the belt UVs.
                if (x<76 && y>=54 && y<=84 && p.red>118 && p.red>3*p.green)
                {
                    p.red=Shade(p.red,112);
                    p.green=Shade(p.green,15);
                }
                else if (x<176 && y<158)
                {
                    // Charcoal face covering with subdued red reflected light.
                    p.red=Shade(l*3/5,8);
                    p.green=Shade(l*2/5,4);
                    p.blue=Shade(l*2/5,9);
                }
                else if (x>=176 && x<356 && y<158 && p.red>p.blue+8)
                {
                    p.red=Shade(l*2/5,8);
                    p.green=Shade(l*2/5,4);
                    p.blue=Shade(l*2/5,9);
                }
                else if (p.red>2*p.green && p.red>32)
                    p.red=Shade(p.red,p.red/3);
            }
            if (l<12 || l>242) return;
            const int saturation=world ? 7 : 6;
            const int lift=(l<64 ? l : (255-l)/3)/(world ? 7 : 5);
            p.red=Shade(p.red,lift+(int(p.red)-l)/saturation);
            p.green=Shade(p.green,lift+(int(p.green)-l)/saturation);
            p.blue=Shade(p.blue,lift+(int(p.blue)-l)/saturation);
        }

        // Only the registered square portraits have a corresponding illustration.
        // Filter canvas grain before blending. Weight by agreement with the
        // original shading so a displaced ink line won't double the eyebrows.
        void ApplySkin(RwRGBA& p,int x,int y,int grid) const
        {
            const int l=Light(p);
            if (!painted || !page || p.alpha!=255 || l<10 || l>244) return;
            const int u=(slot&1)*627+5+(x*616+(grid-1)/2)/(grid-1);
            const int v=(slot>>1)*627+5+(y*616+(grid-1)/2)/(grid-1);
            const int local=(Sample(page,u,v)*4 + Sample(page,u-1,v)+Sample(page,u+1,v)+
                Sample(page,u,v-1)+Sample(page,u,v+1)+4)/8;
            const int wide=(Sample(page,u-4,v)+Sample(page,u+4,v)+
                Sample(page,u,v-4)+Sample(page,u,v+4)+2)/4;
            const int distance=local>l ? local-l : l-local;
            if (distance>=72) return;
            int amount=((local-wide)*3+(local-l))*(72-distance)/288;
            const int limit=l<64 ? l/4 : 16;
            amount=amount < -limit ? -limit : (amount>limit ? limit : amount);
            p.red=Shade(p.red,amount);
            p.green=Shade(p.green,amount);
            p.blue=Shade(p.blue,amount);
        }

        void Apply(RwRGBA& p, int x, int y, int grid=512) const
        {
            const int base = Light(p);
            if (!page || p.alpha < 240 || (world && p.alpha!=255) || base < 10 || base > 244) return;
            // Keep the 2x sample grid within the selected quadrant, including all taps.
            const int u = (slot & 1)*627 + 5 + ((x*616 + (grid-1)/2)/(grid-1));
            const int v = (slot >> 1)*627 + 5 + ((y*616 + (grid-1)/2)/(grid-1));
            const int l = Sample(page,u,v);
            const int mean = (Sample(page,u-3,v)+Sample(page,u+3,v)+
                              Sample(page,u,v-3)+Sample(page,u,v+3)+2)/4;
            int change = l - mean;
            if (painted)
            {
                // Reject mismatched highlights and borders rather than projecting
                // displaced eyes or tattoos onto the mesh.
                const int delta = mean - base;
                if (delta < -65 || delta > 65) return;
                // Pull in the painted contours while keeping UV-mismatched shapes out.
                change = change*6/5 + delta/2;
            }
            else
            {
                // Fade the added detail at tile boundaries so repeated map UVs join.
                int border = x < 511-x ? x : 511-x;
                if (y < border) border = y;
                if (511-y < border) border = 511-y;
                change = change * (border < 12 ? border : 12) / (world ? 21 : 32);
                if (world) change=change*SurfacePalette::For(finish).grain/16;
            }
            const int limit = painted ? (base<64 ? base/2 : 32) : (base < 64 ? base/3 : 21);
            change = change < -limit ? -limit : (change > limit ? limit : change);
            p.red = Shade(p.red,change);
            p.green = Shade(p.green,change);
            p.blue = Shade(p.blue,change);
        }
    };

    static Layer Select(const char* set, const char* name, int w, int h)
    {
        const int portrait = Portrait(set,name);
        if (portrait >= 0 && w == 256 && h == 256)
        {
            RwImage* page = Page(portrait/4);
            OUTPUT("[DBG][Portrait] set=%s texture=%s slot=%d loaded=%d\n",set,name,portrait,int(page!=nullptr));
            return {page,portrait%4,true,false,portrait};
        }
        const bool enemy = !std::strncmp(set,"enemy",5);
        const bool player = !std::strcmp(set,"player");
        if (w<32 || h<32) return {nullptr,0,false,false};
        if (!enemy && !player)
        {
            using SurfacePalette::Finish;
            const auto finish=SurfacePalette::Classify(set,name);
            switch (finish)
            {
            case Finish::Metal:   return {Page(3),0,false,true,-1,finish};
            case Finish::Masonry: return {Page(3),1,false,true,-1,finish};
            case Finish::Cloth:   return {Page(3),2,false,true,-1,finish};
            case Finish::Wood:    return {Page(4),0,false,true,-1,finish};
            case Finish::Rock:    return {Page(4),1,false,true,-1,finish};
            case Finish::Leaf:    return {Page(4),2,false,true,-1,finish};
            case Finish::Frost:   return {Page(4),3,false,true,-1,finish};
            default:              return {nullptr,0,false,false};
            }
        }
        const auto has = [name](const char* fragment) { return std::strstr(name, fragment) != nullptr; };
        if (has("water") || has("sky") || has("glass") || has("light") ||
            has("suimen") || has("falls") || has("shadow") || has("mist") || has("moon") ||
            has("enkei") || has("nami") || has("cloud") || has("flare"))
            return {nullptr,0,false,false};
        return {Page(3),enemy?2:3,false,false};
    }
}
