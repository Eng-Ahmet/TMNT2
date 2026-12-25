#include "System/PC/DesktopDisplay.hpp"
#include <cassert>
#include <cstdio>

int main()
{
    using namespace DesktopDisplay;
    const int panels[][2]={{800,600},{1024,768},{1280,720},{1280,800},{1366,768},
        {1600,900},{1920,1080},{1920,1200},{2560,1440},{3440,1440},{3840,2160},
        {1080,1920},{5120,1440}};
    for (const auto& size : panels)
    {
        const int w=size[0],h=size[1];
        Bounds secondary={-w,-240,0,h-240};
        assert(secondary.Width()==w && secondary.Height()==h);
        assert(Rank(secondary,false,true)>Rank({0,0,1920,1080},true,false));
        assert(Rank(secondary,false,false)>Rank({0,0,0,0},true,true));
    }
    assert(Rank({0,0,1920,1080},true,false)>Rank({0,1080,1600,1980},false,false));
    assert(Samples(0,1280,720)==1 && Samples(2,1366,768)==2);
    assert(Samples(8,2560,1440)==4 && Samples(8,3840,2160)==1);
    std::puts("PASS: 13 display sizes, monitor preference, negative origins, MSAA fallback");
}
