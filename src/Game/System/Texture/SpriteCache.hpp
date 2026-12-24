#pragma once
#include <cstdio>
#include <cstring>
namespace SpriteCache {
    inline unsigned Check(const unsigned char* bytes, size_t n, unsigned value=2166136261u)
    {
        while (n>=4)
        {
            unsigned word;
            std::memcpy(&word,bytes,4);
            value=(value ^ word)*16777619u;
            bytes+=4;
            n-=4;
        }
        while (n--) value=(value ^ *bytes++)*16777619u;
        return value;
    }
    inline bool Source(const char* path, unsigned& hash)
    {
        FILE* f=std::fopen(path,"rb");
        if (!f) return false;
        unsigned char buf[8192];
        hash=2166136261u;
        while (size_t n=std::fread(buf,1,sizeof buf,f)) hash=Check(buf,n,hash);
        bool ok=std::feof(f) && !std::ferror(f);
        std::fclose(f);
        return ok;
    }
    inline RwImage* Read(const char* path,int w,int h)
    {
        char file[512];
        const int length=std::snprintf(file,sizeof file,"%s.rgba",path);
        if (length<0 || length>=int(sizeof file)) return nullptr;
        FILE* f=std::fopen(file,"rb");
        if (!f) return nullptr;
        unsigned header[5],source;
        RwImage* result=nullptr;
        if (std::fread(header,sizeof header,1,f)==1 && header[0]==0x31414752 &&
            header[1]==unsigned(w) && header[2]==unsigned(h) &&
            Source(path,source) && source==header[3])
        {
            result=RwImageCreate(w,h,32);
            const size_t size=size_t(w)*h*4;
            if (result && (!RwImageAllocatePixels(result) || RwImageGetStride(result)!=4*w ||
                std::fread(RwImageGetPixels(result),1,size,f)!=size || std::fgetc(f)!=EOF ||
                Check(RwImageGetPixels(result),size)!=header[4]))
            {
                RwImageDestroy(result);
                result=nullptr;
            }
        }
        std::fclose(f);
        return result;
    }
}
