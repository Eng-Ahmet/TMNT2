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
int main(){
 ULONG_PTR token;Gdiplus::GdiplusStartupInput input;
 Gdiplus::GdiplusStartup(&token,&input,nullptr);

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


