#pragma once
struct RwImage;

namespace EditionArt
{
    // Caller owns the image. Existing art is the fallback on a decode error.
    RwImage* Portrait(int slot);
    RwImage* Material(int sheet);
    void ApplyPackage(void* buffer, unsigned int size);
}
