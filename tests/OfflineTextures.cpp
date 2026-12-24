#include <windows.h>
#include <gdiplus.h>
#include <vector>
#include <cstdio>
#include <cassert>
#include <string>
#define RTPNG_H
#define COUNT_OF(a) (sizeof(a)/sizeof((a)[0]))
#define OUTPUT(...) ((void)0)
using RwUInt8=unsigned char;
struct RwRGBA{ RwUInt8 red,green,blue,alpha; };
struct RwImage{int w,h;std::vector<RwRGBA> p;RwImage(int x,int y):w(x),h(y),p(x*y){}};
using RwRaster=RwImage;
struct RwTexture{RwRaster* raster;const char* name;};
#define RwImageGetDepth(i) 32
#define RwImageGetWidth(i) ((i)->w)
#define RwImageGetHeight(i) ((i)->h)
#define RwImageGetStride(i) ((i)->w*4)
#define RwImageGetPixels(i) ((RwUInt8*)(i)->p.data())
#define RwRasterGetWidth RwImageGetWidth
#define RwRasterGetHeight RwImageGetHeight
#define RwImageDestroy(i) delete (i)
#define RwRasterDestroy RwImageDestroy
#define RwTextureGetRaster(t) ((t)->raster)
#define RwTextureGetName(t) ((t)->name)
#define RwRasterGetNumLevels(i) 1
#define RwImageCreate(w,h,d) new RwImage(w,h)
#define RwRasterCreate(w,h,d,f) new RwImage(w,h)
#define RwImageAllocatePixels(i) true
#define RwImageSetFromRaster(i,r) (((i)->p=(r)->p),true)
#define RwRasterSetFromImage RwImageSetFromRaster
#define RwTextureSetRaster(t,r) ((t)->raster=(r))
RwImage* RtPNGImageRead(const char* path){
 std::string file(path);
 if(file.rfind("../assets/",0)==0)file="../"+file;
 std::wstring name(file.begin(),file.end());
 Gdiplus::Bitmap b(name.c_str());
 assert(b.GetLastStatus()==Gdiplus::Ok);
 auto i=new RwImage(b.GetWidth(),b.GetHeight());
 Gdiplus::BitmapData d={};Gdiplus::Rect rc(0,0,i->w,i->h);
 assert(b.LockBits(&rc,Gdiplus::ImageLockModeRead,PixelFormat32bppARGB,&d)==Gdiplus::Ok);
 for(int y=0;y<i->h;y++)memcpy(&i->p[y*i->w],(char*)d.Scan0+d.Stride*y,i->w*4);
 for(auto& c:i->p)std::swap(c.red,c.blue);
 b.UnlockBits(&d);return i;
}
#define TMNT_PREVIEW
#include "TextureDetail.inl"
// Read the actual North American 8-bit player sheets by inventory offset.
// No files are extracted and no game data is written.
static void TestRoster()
{
    FILE* archive=nullptr;
    assert(fopen_s(&archive,"../../game/TMNT.DAT","rb")==0);
    char set[64],name[64]; long offset=0;
    unsigned covered=0;
    while (scanf_s("%63s %63s %ld",set,64,name,64,&offset)==3)
    {
        const int slot=MaterialDetail::Portrait(set,name);
        assert(slot>=0 && slot<12);
        assert(IsCharacterSkin(set,name,256,256));
        assert(fseek(archive,offset,SEEK_SET)==0);
        unsigned header[10];
        assert(fread(header,sizeof(header),1,archive)==1);
        assert(header[6]==256 && header[7]==256 && header[8]==8 && header[9]==256);
        unsigned char indices[65536];
        RwRGBA colors[256];
        assert(fread(indices,sizeof(indices),1,archive)==1);
        assert(fread(colors,sizeof(colors),1,archive)==1);
        RwTexture t={new RwImage(256,256),name};
        for (int i=0;i<65536;i++) t.raster->p[i]=colors[indices[i]];
        TextureDetail::Enhance(&t,set);
        assert(TextureDetail::count==1 && t.raster->w==1024 && t.raster->h==1024);
        assert(MaterialDetail::pages[slot/4]);
        TextureDetail::Forget(&t,nullptr);
        delete t.raster;
        assert(!TextureDetail::count && !TextureDetail::pixels);
        covered|=1u<<slot;
        printf("PASS %s %s 1024x1024\n",set,name);
    }
    fclose(archive);
    assert(covered==4095);
}

static void TestLighting()
{
    assert(SurfaceLighting::IsRamp("toonPC","pat01",16,1));
    assert(!SurfaceLighting::IsRamp("toonPC","pat05",16,1));
    assert(!SurfaceLighting::IsRamp("toon","pat01",16,1));
    RwTexture t={new RwImage(16,1),"pat01"};
    for (int i=0;i<16;++i) {
        RwUInt8 value=i<4?140:i<10?210:255;
        t.raster->p[i]={value,value,value,255};
    }
    TextureDetail::Enhance(&t,"toonPC");
    assert(t.raster->w==256 && t.raster->h==1);
    for (int x=1;x<256;++x) {
        assert(t.raster->p[x].alpha==255);
        assert(t.raster->p[x].green>=t.raster->p[x-1].green);
    }
    TextureDetail::Forget(&t,nullptr); delete t.raster;
    for (int scale:{2,4}) {
        TextureDetail::pixels=scale==2?TextureDetail::worldPixels:0;
        RwTexture tile={new RwImage(128,64),"brick"};
        for (int i=0;i<128*64;++i) tile.raster->p[i]={RwUInt8(i%201),100,80,255};
        TextureDetail::Enhance(&tile,"maptex");
        int w=128*scale,h=64*scale;
        assert(tile.raster->w==w && tile.raster->h==h);
        for (int y=0;y<h;++y) for (int x=0;x<w;++x) {
            const auto c=tile.raster->p[y*w+x];
            assert(c.alpha==255);
            if (!x || x==w-1 || !y || y==h-1)
                assert(c.red==((y/scale)*128+x/scale)%201 && c.green==100 && c.blue==80);
        }
        TextureDetail::Forget(&tile,nullptr); delete tile.raster;
        assert(TextureDetail::pixels==(scale==2?TextureDetail::worldPixels:0));
        TextureDetail::pixels=0;
    }
    RwImage cutout(32,32);
    for (auto& pixel:cutout.p) pixel={85,95,100,255};
    cutout.p[500]={0,0,0,0};
    auto copy=cutout.p;
    SurfaceLighting::Relief(&cutout,4,SkinTier::Body,SurfacePalette::Finish::None);
    assert(!memcmp(copy.data(),cutout.p.data(),copy.size()*sizeof(RwRGBA)));
    printf("PASS PC lighting, alpha, tile edges, budget fallback\n");
}

int main(int argc,char** argv){
 ULONG_PTR token;Gdiplus::GdiplusStartupInput input;
 Gdiplus::GdiplusStartup(&token,&input,nullptr);

 TestLighting();
 if(argc==2 && !strcmp(argv[1],"--roster")) TestRoster();
 for(const auto& e:HD::sprites){
   RwTexture t={new RwImage(e.w,e.h),e.name};
   TextureDetail::Enhance(&t,e.set);
   assert(t.raster->w==e.width && t.raster->h==e.height);
   assert(TextureDetail::count==1 && TextureDetail::pixels==e.width*e.height);
   bool visible=false;
   for(auto c:t.raster->p)if(c.alpha>0){visible=true;break;}
   assert(visible);
   TextureDetail::Enhance(&t,e.set);
   assert(TextureDetail::count==1);
   TextureDetail::Forget(&t,nullptr);
   delete t.raster;
   assert(!TextureDetail::count && !TextureDetail::pixels);
   printf("PASS %s %dx%d\n",e.path,e.width,e.height);
 }
 char path[512],set[120],name[120];int id=0;
 while(scanf_s("%511s %119s %119s",path,512,set,120,name,120)==3){
  for(char* p=name;*p;++p)if(*p=='~')*p=' ';
  RwTexture t={RtPNGImageRead(path),name};
  auto original=*t.raster;
  TextureDetail::Enhance(&t,set);
  auto i=t.raster;
  int scale=i->w/original.w;
  if (DetailFor(set)==DetailKind::Fixed) assert(TextureDetail::count==1 && scale==1);
  assert(i->w==original.w*scale && i->h==original.h*scale);
  double sum=0,coverage=0,base=0;
  for(int y=0;y<i->h;y++)for(int x=0;x<i->w;x++){
   auto& c=i->p[y*i->w+x];auto a=original.p[y/scale*original.w+x/scale];
   sum+=(abs(c.red-a.red)+abs(c.green-a.green)+abs(c.blue-a.blue))*c.alpha/255.0;
   coverage+=c.alpha;base+=a.alpha;
   if (DetailFor(set)==DetailKind::Fixed) assert(c.alpha==a.alpha);
  }
  ++id;
  printf("%d,%d,%d,%d,%d,%.4f,%.5f\n",id,int(DetailFor(set)),scale,i->w,i->h,sum/(3*i->w*i->h),(coverage-base)/(255.0*i->w*i->h));
  assert(scale>=1 && scale<=8);
  TextureDetail::Forget(&t,nullptr);delete i;assert(!TextureDetail::count && !TextureDetail::pixels);
 }
 MaterialDetail::Release();Gdiplus::GdiplusShutdown(token);
}
