#pragma once
#include "EntityCatalog.hpp"
#include "rtpng.h"
#include <cstdio>
#include <vector>

namespace Training
{
    // The distributed roster is a grid of captures on opaque black. Clear
    // only the matte reachable from each tile's edges. Internal ink, dark
    // costumes and the separately loaded map sheet keep their original alpha.
    inline void ClearRosterMatte(RwImage* image)
    {
        if (RwImageGetDepth(image)!=32) return;
        const int w=384,h=448,stride=RwImageGetStride(image);
        std::vector<int> queue;
        queue.reserve(w*h);
        static_assert(EntityCount<=80,"Check the portrait grid dimensions");
        for (int tile=0;tile<EntityCount;++tile)
        {
            auto* start=RwImageGetPixels(image)+(tile/10)*h*stride+(tile%10)*w*sizeof(RwRGBA);
            queue.clear();
            auto visit=[&](int x,int y)
            {
                auto& p=reinterpret_cast<RwRGBA*>(start+y*stride)[x];
                // Shadow variants use RGB values as low as 1 in the armour.
                if (!p.alpha || p.red || p.green || p.blue) return;
                p.alpha=0;
                queue.push_back(y*w+x);
            };
            for (int x=0;x<w;++x) {visit(x,0);visit(x,h-1);}
            for (int y=0;y<h;++y) {visit(0,y);visit(w-1,y);}
            for (size_t j=0;j<queue.size();++j)
            {
                const int x=queue[j]%w,y=queue[j]/w;
                if (x>0) visit(x-1,y);
                if (x+1<w) visit(x+1,y);
                if (y>0) visit(x,y-1);
                if (y+1<h) visit(x,y+1);
            }
        }
    }

    inline RwTexture* ReadSheet(const char* file,int width,int height,bool roster=false)
    {
        FILE* f=std::fopen(file,"rb");
        if (!f) return nullptr;
        std::fclose(f);
        RwImage* image=RtPNGImageRead(file);
        if (!image) return nullptr;
        RwTexture* result=nullptr;
        if (RwImageGetWidth(image)==width && RwImageGetHeight(image)==height)
        {
            if (roster && width==3840 && height==3584) ClearRosterMatte(image);
            auto* raster=RwRasterCreate(width,height,32,rwRASTERTYPETEXTURE | rwRASTERFORMAT8888);
            if (raster && RwRasterSetFromImage(raster,image))
                result=RwTextureCreate(raster);
            if (result)
            {
                RwTextureSetFilterMode(result,rwFILTERLINEAR);
                RwTextureSetAddressing(result,rwTEXTUREADDRESSCLAMP);
            }
            else if (raster) RwRasterDestroy(raster);
        }
        RwImageDestroy(image);
        return result;
    }

    inline RwTexture* Portraits() { return ReadSheet("../assets/training/roster.png",3840,3584,true); }
}
