#pragma once
#include <cstring>
#include "SkinRouting.hpp"

namespace HD
{
    struct Sprite { const char *set,*name,*path; int w,h,width,height; };
    static const Sprite sprites[] = {
#include "HDSprites.inc"
    };
    inline bool IsSpriteSet(const char* set)
    {
        return !std::strcmp(set,"item") || !std::strcmp(set,"gg_guage") ||
               !std::strcmp(set,"gg_e_guage") || !std::strcmp(set,"gg_status");
    }
    inline const Sprite* Find(const char* set,const char* name,int w,int h)
    {
        for (const auto& entry:sprites)
            if (entry.w==w && entry.h==h && !std::strcmp(entry.set,set) &&
                !std::strcmp(entry.name,name)) return &entry;
        return nullptr;
    }
}

inline bool IsWorldTextureSet(const char* name)
{
    if (std::strstr(name,"_ef")) return false;
    if (std::strstr(name,"_ship") || !std::strcmp(name,"ride")) return true;
    // Solid stage props only. UI sheets use explicit mappings above.
    static const char* const props[]={
        "irongate","push_rock2x2","switch","candlestick","vase","drum",
        "door7","tree","scrap","turara","guillotine","push_rock3x3","capital",
        "capital_sw","rolling","egg","crystal","bridgepillar","ridemedal",
        "rakuban","seesaw","icepillar","movefloor_bar","billboad","fireplug2",
        "belt_tex","door2","roadsign","spaceship_f","chair","desk","kirai",
        "i_mine","door4","door3","inseki","door5","bamboo","movefloor_disk",
        "rock","utrom","door6","seesaw_bar","dustbox","snakehead","signal",
        "fireplug","breakable_car2","breakable_car1","fence","crane","streetlamp",
        "breakcar4","door8","pc"
    };
    for (const char* prop:props) if (!std::strcmp(name,prop)) return true;
    return !std::strcmp(name, "player") ||
           !std::strcmp(name, "maptex") ||
           !std::strncmp(name, "enemy0", 6) ||
           !std::strcmp(name, "door1") ||
           !std::strcmp(name, "gen_door") ||
           !std::strcmp(name, "movefloor") ||
           !std::strcmp(name, "console") ||
           !std::strcmp(name, "box");
}

enum class DetailKind { Original, Sprite, Surface, Effect, Interface, Fixed };
inline DetailKind DetailFor(const char* set)
{
    if (HD::IsSpriteSet(set)) return DetailKind::Sprite;
    if (IsWorldTextureSet(set)) return DetailKind::Surface;
    if (std::strstr(set,"_ef") || !std::strcmp(set,"mapeffect") ||
        !std::strcmp(set,"neon_sp") || !std::strcmp(set,"streetlamp_sp") ||
        !std::strcmp(set,"glass")) return DetailKind::Effect;
    if (!std::strcmp(set,"toon") || !std::strcmp(set,"toonPC") ||
        !std::strcmp(set,"invisiblewall") || !std::strcmp(set,"MainFont") ||
        
        !std::strcmp(set,"stopper")) return DetailKind::Original;
    if (!std::strcmp(set,"ride_2d") || !std::strcmp(set,"Home")) return DetailKind::Fixed;
    return DetailKind::Interface;
}
