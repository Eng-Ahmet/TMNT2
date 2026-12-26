#include "../src/Game/Sequence/Menu/PortraitFrame.hpp"
#include <cassert>
#include <cmath>
#include <cstdio>

int main()
{
    using namespace PortraitFrame;
    int total=0;
    const int screens[][2]={{640,480},{1024,768},{1280,1024},{1280,720},{1920,1080},
                             {2560,1440},{2560,1080},{3440,1440},{3840,2160}};
    for (auto& s:screens)
    {
        const float sx=s[0]/640.f,sy=s[1]/480.f;
        const auto b=TrainingFit(sx,sy);
        assert(b.width<=81.001f && b.height<=211.001f && b.y==0.f);
        assert(std::fabs(b.width*sx/(b.height*sy)-512.f/896.f)<.0001f);
        assert(b.u0==0 && b.u1==1 && b.v0==0 && b.v1==1);
    }
    for (unsigned mask=0;mask<16;++mask)
    {
      float edge=-275.f;
      for (int i=0;i<4;++i)
      {
        const auto panel=Column(mask,i);
        assert(std::fabs(panel.x-panel.scale*70.f-edge)<.001f);
        edge=panel.x+panel.scale*70.f;
        if (!(mask&(1u<<i))) continue;
        assert(panel.scale>=1.f);
        for (auto& s:screens)
        {
        float sx=s[0]/640.f,sy=s[1]/480.f;
            auto validate=[&](Art a)
            {
                Layout b=Fit(a,sx,sy,panel.scale);
                assert(b.u0>=0 && b.u0<b.u1 && b.u1<=1);
                assert(b.v0>=0 && b.v0<b.v1 && b.v1<=1);
                assert(std::fabs(b.u0*a.width-a.left)<.001f && std::fabs(b.u1*a.width-a.right)<.001f);
                assert(std::fabs(b.v0*a.height-a.top)<.001f && std::fabs(b.v1*a.height-a.bottom)<.001f);
                const float ratio=float(a.right-a.left)*a.pixelAspect/(a.bottom-a.top);
                assert(std::fabs(b.width*sx/(b.height*sy)-ratio)<.0001f);
                const float end=b.y+b.height*.5f;
                assert(std::fabs(b.y-b.height*.5f-top)<.001f && end<=bottom+.001f);
                assert(b.width<=Available(end)*panel.scale+.001f);
                assert(std::fabs(end-bottom)<.001f ||
                       std::fabs(b.width-Available(end)*panel.scale)<.001f);
                assert(panel.Center()-.5f*b.width>edge-140.f*panel.scale);
                assert(panel.Center()+.5f*b.width<edge);
                ++total;
            };
            for (auto a:roster) validate(a);
            for (auto a:fallback) validate(a);
            for (auto a:full) validate(a);
            validate(edition);
        }
      }
      assert(std::fabs(edge-285.f)<.001f);
    }
    std::printf("PASS %d layouts (16 occupancy masks, 12 portraits + 12 full + 4 fallbacks + edition, 9 displays)\n",total);
}
