#pragma once

// Texel bounds, right and bottom exclusive. Include the entire painted
// silhouette, with a transparent guard texel for linear filtering.
namespace PortraitFrame
{
    struct Art { int width,height,left,top,right,bottom; float pixelAspect=1.f; };
    constexpr Art edition={512,896,0,0,512,896};
    constexpr Art roster[] = {
        {128,256, 4,12,122,253}, {128,256,10, 2,125,254},
        {128,256, 4, 6,125,253}, {128,256, 4, 3,124,253},
        {128,256,11, 1,121,254}, {128,256,11, 9,119,254},
        {128,256,12, 6,117,254}, {128,256, 7,14,121,252},
        {756,1344,23,259,737,1128}, {864,1152,40,77,774,1152},
        {864,1152,39,99,832,1152}, {756,1344,0,283,756,1344}
    };
    constexpr Art fallback[] = {
        {128,256,0,25,128,207}, {128,256,0,16,128,256},
        {128,256,0,21,128,256}, {128,256,0,21,128,256}
    };
    // The four database drawings use the same non-square texel aspect
    // as DatabaseViewer. The four transparent HD sheets use square texels.
    constexpr Art full[] = {
        {476,800,20,28,452,772,640.f/524.f},
        {408,904,20,24,384,878,640.f/524.f},
        {476,868,16,30,472,846,640.f/524.f},
        {444,896,12,30,444,866,640.f/524.f},
        {1254,1254,82,12,534,1242}, {1254,1254,692,30,1175,1242},
        {1254,1254,90,18,524,1252}, {1254,1254,640,68,1162,1246},
        {1254,1254,28,12,654,1245}, {1254,1254,720,17,1217,1242},
        {1254,1254,60,25,572,1235}, {1254,1254,624,29,1216,1231}
    };

    struct Layout
    {
        float u0,v0,u1,v1;
        float width,height,y;
    };

    constexpr float centerX=-4.f;
    struct Panel
    {
        float x,scale;
        constexpr float Center() const { return x+centerX*scale; }
    };
    // Redistribute only unused space, keeping the outer edges fixed. All
    // four players retain their original column order and input ownership.
    constexpr Panel Column(unsigned mask,int index)
    {
        int n=0, preceding=0;
        for (int i=0;i<4;++i)
            if (mask&(1u<<i)) { ++n; if (i<index) ++preceding; }
        const float inactive=n ? .89f : 1.f;
        const float active=n ? (4.f-(4-n)*inactive)/n : 1.f;
        const float scale=(mask&(1u<<index)) ? active : inactive;
        return {-275.f+140.f*(preceding*active+(index-preceding)*inactive+.5f*scale),scale};
    }
    constexpr float top=-103.f;
    // Both the current name and the original four ribbons are overlays.
    // The team size has no influence on the drawing's viewport.
    constexpr float nameY=18.f;
    constexpr float bottom=139.f;
    // Both bamboo sides lean inward. Fit against the narrower, lower end
    // of the drawing. The margin includes a texel for the bamboo outlines.
    constexpr float Available(float lowerEdge)
    {
        return 87.f-.14f*lowerEdge;
    }
    constexpr Layout Fit(Art art,float sx,float sy,float scale=1.f)
    {
        const float ratio=float(art.right-art.left)*art.pixelAspect*sy/(float(art.bottom-art.top)*sx);
        const float height=bottom-top;
        // Anchor at the top so even wide characters keep their faces above
        // the name. Solve ratio*h <= scale*Available(top+h).
        const float limit=scale*Available(top)/(ratio+scale*.14f);
        const float h=height<limit ? height : limit;
        return {float(art.left)/art.width,float(art.top)/art.height,
                float(art.right)/art.width,float(art.bottom)/art.height,
                ratio*h,h,top+h*.5f};
    }
    // Training puts the label below the bamboo frame. Center the unframed
    // figures in that space and allow for their transparent guard pixels.
    constexpr Layout TrainingFit(float sx,float sy)
    {
        const float ratio=512.f*sy/(896.f*sx);
        const float h=81.f/ratio<211.f ? 81.f/ratio : 211.f;
        return {0.f,0.f,1.f,1.f,ratio*h,h,0.f};
    }
}
