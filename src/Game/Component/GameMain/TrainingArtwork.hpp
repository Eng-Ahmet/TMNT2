#pragma once
#include "rtpng.h"
#include <cstdio>

namespace Training
{
    inline RwTexture* ReadSheet(const char* file,int width,int height)
    {
        FILE* f=std::fopen(file,"rb");
        if (!f) return nullptr;
        std::fclose(f);
        RwImage* image=RtPNGImageRead(file);
        if (!image) return nullptr;
        RwTexture* result=nullptr;
        if (RwImageGetWidth(image)==width && RwImageGetHeight(image)==height)
        {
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

    inline RwTexture* Portraits() { return ReadSheet("../assets/training/roster.png",3840,3584); }
}
