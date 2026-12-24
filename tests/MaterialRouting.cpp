// Standalone x86 test. Include the SDK header directory, no game or GPU required.
#include <cassert>
#include <cstring>
#define RTPNG_H
#define COUNT_OF(a) (sizeof(a)/sizeof((a)[0]))
#define OUTPUT(...) ((void)0)
using RwUInt8 = unsigned char;
struct RwRGBA { RwUInt8 red,green,blue,alpha; };
struct RwImage { RwRGBA pixels[1254*1254]; };
static RwImage data;
static RwImage* RtPNGImageRead(const char*) { return &data; }
static void RwImageDestroy(RwImage*) {}
static int RwImageGetDepth(RwImage*) { return 32; }
static int RwImageGetWidth(RwImage*) { return 1254; }
static int RwImageGetHeight(RwImage*) { return 1254; }
static int RwImageGetStride(RwImage*) { return 1254*4; }
static RwUInt8* RwImageGetPixels(RwImage* p) { return reinterpret_cast<RwUInt8*>(p->pixels); }
#include "../src/Game/System/Texture/MaterialDetail.inl"
#include "../src/Game/System/Texture/TextureScale.hpp"
#include "../src/Game/System/Texture/DetailFilter.hpp"

int main()
{
    using namespace MaterialDetail;
    assert(COUNT_OF(HD::sprites)==38);
    for (const auto& s:HD::sprites)
    {
        assert(HD::IsSpriteSet(s.set));
        assert(HD::Find(s.set,s.name,s.w,s.h)==&s);
        assert(!HD::Find(s.set,s.name,s.w+1,s.h));
        assert(s.w*s.height==s.h*s.width);
    }
    assert(!HD::Find("player","shuriken",64,64));
    assert(!HD::IsSpriteSet("MainFont") && !HD::IsSpriteSet("charselect"));
    assert(IsWorldTextureSet("switch") && IsWorldTextureSet("drum"));
    for (int size=16; size<=2048; ++size)
    {
        assert(Grid(0,size)==0 && Grid(size-1,size)==511);
        for (int x=1; x<size; ++x)
            assert(Grid(x,size)>=Grid(x-1,size) && Grid(x,size)<=511);
    }
    const RwRGBA black={0,0,0,0}, white={255,255,255,0}, ink={50,90,150,255};
    auto a=DetailFilter::Quarter(ink,black,black,black);
    auto b=DetailFilter::Quarter(ink,white,black,white);
    assert(a.alpha==b.alpha && a.red==50 && b.blue==150);
    assert(!Select("maptex","m43n_streetlamp",128,128).page);
    assert(!Select("maptex","m50nb_rain1",128,128).page);
    assert(Select("maptex","train",128,128).page);
    assert(Select("maptex","m43n_tree1",128,128).page==pages[4]);
    const char* names[] = {"foot_elt","s_shr","turtles_leo","hun","turtles_don","turtles_mic",
                           "turtles_rap","usagi_tx","cas","slush","Splinter","karai.2_tx"};
    const char* sets[] = {"enemy076","enemy090","player","enemy083","player","player","player",
                          "enemy085","player","player","player","player"};
    for (int i = 0; i < 12; ++i)
    {
        assert(IsWorldTextureSet(sets[i]));
        assert(Portrait(sets[i],names[i]) == i);
        const auto layer = Select(sets[i],names[i],256,256);
        assert(layer.painted && layer.slot == i%4);
    }
    const char* guards[] = {"enemy076","enemy077","enemy078","enemy079",
                            "enemy092","enemy093","enemy094","enemy095"};
    for (const char* set : guards)
    {
        assert(IsWorldTextureSet(set));
        assert(Portrait(set,"foot_elt")==0);
        assert(Portrait(set,"weapon")==-1);
        assert(!Select(set,"foot_elt",128,128).painted);
    }
    assert(Portrait("enemy082","hun")==3);
    auto guard=Select("enemy076","foot_elt",256,256);
    RwRGBA eye={150,10,12,255}, hat={160,128,100,255}, cut={112,80,40,100};
    guard.Grade(eye,40,64);
    guard.Grade(hat,204,62);
    guard.Grade(cut,204,62);
    assert(eye.red>180 && hat.red<90 && hat.blue>hat.green);
    assert(cut.red==112 && cut.alpha==100);
    assert(Portrait("enemy096","Splinter")==10);
    assert(Portrait("enemy087","slush")==-1);
    assert(Portrait("enemy088","shr_k")==-1);
    assert(Portrait("enemy090","weapon")==-1);
    assert(Portrait("enemy084","karai_tx")==-1);
    assert(Portrait("Title","foot_elt")==-1);
    assert(!IsWorldTextureSet("Title") && !IsWorldTextureSet("MainFont"));
    assert(!IsWorldTextureSet("charselect") && !IsWorldTextureSet("gg_guage"));
    assert(!Select("maptex","m60x_falls3",128,128).page);
    assert(!Select("maptex","shadow",128,128).page);
    assert(!Select("maptex","snow",16,16).page);
    assert(Select("maptex","m37n_wood1",128,128).slot==0);
    assert(Select("maptex","m14n_rock6",128,128).slot==1);
    assert(Select("maptex","m37n_grass2",128,128).slot==2);
    assert(Select("maptex","m14n_snow0",128,128).slot==3);
    assert(tried[4]);
    auto layer = Select("maptex","pipe",128,128);
    RwRGBA p = {64,87,77,43};
    layer.Apply(p,0,0);
    assert(p.red==64 && p.alpha==43);
    for (int slot=0;slot<4;++slot)
    {
        layer.slot=slot;
        for(int y=0;y<512;++y) for(int x=0;x<512;++x)
        {
            RwRGBA c={96,85,110,255};
            layer.Apply(c,x,y);
            assert(c.alpha==255 && c.red==96);
        }
    }
    Release();
    assert(!tried[4]);
}
