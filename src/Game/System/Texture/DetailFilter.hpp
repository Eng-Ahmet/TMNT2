#pragma once

// Sample at quarter texels. Prefer the diagonal when both adjacent samples
// agree on a contour. Blend in premultiplied space to protect cutout edges.
namespace DetailFilter
{
    template<class Pixel>
    constexpr int Difference(const Pixel& a, const Pixel& b)
    {
        // Invisible palette RGB must not steer contour detection.
        if (!a.alpha || !b.alpha)
        {
            const int alpha = int(a.alpha) - b.alpha;
            return 2*alpha*alpha;
        }
        const int r = int(a.red) - b.red, g = int(a.green) - b.green;
        const int blue = int(a.blue) - b.blue, alpha = int(a.alpha) - b.alpha;
        return r*r + g*g + blue*blue + 2*alpha*alpha;
    }

    template<class Pixel>
    constexpr Pixel Quarter(Pixel a, Pixel b, Pixel c, Pixel d)
    {
        const int diagonal = Difference(b,c);
        const int opposite = Difference(a,d);
        const bool edge = diagonal < 600 && opposite > 6400 &&
                          Difference(a,b) > 2500 && Difference(a,c) > 2500;
        // Steeper interpolation across strong edges without new extrema.
        const int side = edge ? 4 : (opposite > 6400 ? 2 : 3);
        const int corner = edge ? 0 : 1;
        const int center = 16 - 2*side - corner;
        const int wa = center*a.alpha, wb = side*b.alpha;
        const int wc = side*c.alpha, wd = corner*d.alpha;
        const int total = wa + wb + wc + wd;
        if (!total) return a;
        Pixel out = {};
        out.alpha = static_cast<unsigned char>((total + 8) / 16);
        out.red = static_cast<unsigned char>((wa*a.red + wb*b.red + wc*c.red + wd*d.red + total/2) / total);
        out.green = static_cast<unsigned char>((wa*a.green + wb*b.green + wc*c.green + wd*d.green + total/2) / total);
        out.blue = static_cast<unsigned char>((wa*a.blue + wb*b.blue + wc*c.blue + wd*d.blue + total/2) / total);
        return out;
    }
}
