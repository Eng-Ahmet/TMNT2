#pragma once

// Physical monitor coordinates may be negative. Borderless mode follows
// the whole desktop of one display, independent of exclusive mode lists.
namespace DesktopDisplay
{
    struct Bounds
    {
        int left, top, right, bottom;
        int Width() const { return right-left; }
        int Height() const { return bottom-top; }
        bool Valid() const { return right>left && bottom>top; }
    };

    inline int Rank(const Bounds& bounds, bool primary, bool preferred)
    {
        if (!bounds.Valid()) return 0;
        return preferred ? 3 : primary ? 2 : 1;
    }

    inline int Samples(int maximum, int width, int height)
    {
        // Limit extra video memory on high resolution desktop surfaces.
        if (maximum < 2 || static_cast<long long>(width)*height > 2560LL*1440) return 1;
        return maximum >= 4 ? 4 : 2;
    }
}
