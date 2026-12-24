#pragma once
#include <cstring>

namespace SurfacePalette
{
    enum class Finish { None, Metal, Masonry, Wood, Rock, Leaf, Frost, Cloth };
    enum class Effect { Soft, Flame, Arc, Ink };

    inline bool Data(const char* name)
    {
        return std::strstr(name,"mask") || std::strstr(name,"palette_") ||
               std::strstr(name,"ramp") || std::strstr(name,"_normal") ||
               std::strstr(name,"_bump") || std::strstr(name,"shadow") ||
               std::strstr(name,"Shadow") || !std::strcmp(name,"cp_uv1");
    }

    inline Finish Classify(const char* set,const char* name)
    {
        const auto has=[name](const char* s){return std::strstr(name,s)!=nullptr;};
        const auto is=[set](const char* s){return !std::strcmp(set,s);};
        // Continuous tones, projections and screens must not pick up a stone grain.
        if (Data(name) || has("water") || has("sky") || has("glass") || has("light") ||
            has("suimen") || has("falls") || has("mist") || has("moon") || has("enkei") ||
            has("nami") || has("cloud") || has("flare") || has("_rain") || has("streetlamp") ||
            has("mizu") || has("kumo") || has("sora") || has("ryusui") || has("_sea") ||
            has("osui") || has("hikari") || has("flame") || has("smoke") || has("neon") ||
            has("laser") || has("energy") || has("shine") || has("flash") || has("sparks") ||
            has("monita") || has("monitor") || is("billboad") || is("roadsign"))
            return Finish::None;
        // A number of stages pack animated overlays into the map dictionary.
        // Avoid partial matches such as kawa (river) in kawara (roof tile).
        if (is("maptex") && (has("_fire") || has("_fier") || has("warphole") ||
            has("beam") || has("thunder") || has("bubble") || has("poison") || has("ekitai") ||
            has("_dust") || has("sweep") || has("_mark") || has("footmark") || has("logo") ||
            has("dist_") || has("distant") || has("_star") || !std::strncmp(name,"star",4) ||
            !std::strncmp(name,"space",5) || !std::strncmp(name,"eye",3) ||
            !std::strcmp(name,"plamet") || !std::strcmp(name,"10awa01") ||
            !std::strcmp(name,"29awa01") || !std::strcmp(name,"33umi01") ||
            !std::strcmp(name,"34kawa01") || !std::strcmp(name,"47taki01")))
            return Finish::None;

        if (is("icepillar") || is("turara") || has("snow") || has("ice_") ||
            has("tsurara") || has("turara") || has("yuki")) return Finish::Frost;
        if (is("rolling") || is("rakuban") || is("inseki") || !std::strncmp(set,"push_rock",9) ||
            has("rock") || has("stone") || has("iwa") || has("gake") || has("cliff") ||
            has("gareki") || has("cave")) return Finish::Rock;
        if (has("grass") || has("sasa") || has("leaf") || has("kusa") || has("take_ha") ||
            has("siba")) return Finish::Leaf;
        if (is("bamboo") || is("box") || is("desk") || is("chair") || has("wood") ||
            has("tree") || has("bark") || has("take3") || has("plank") || has("kibako") ||
            has("kigumi") || has("yokoita")) return Finish::Wood;
        if (is("belt_tex") || has("nuno") || has("flag") || has("cloth") ||
            has("noboli") || has("jutan") || has("sofa")) return Finish::Cloth;
        if (is("capital") || is("bridgepillar") || is("vase")) return Finish::Masonry;
        if (!is("maptex") || has("metal") || has("iron") || has("pip") || has("door") ||
            has("train") || has("rail") || has("faucet") || has("duct") || has("vent") ||
            has("shutter") || has("tekkotsu") || has("paipu") || has("fence") || has("mesh") ||
            has("crane") || has("container") || has("panel") || has("hatch")) return Finish::Metal;
        return Finish::Masonry;
    }

    // Amount of the painted microtexture and subpixel contour recovery, in sixteenths.
    // Hard panels keep a tight edge. Fabric and foliage retain a softer transition.
    struct Response { int grain, contour; };
    inline Response For(Finish finish)
    {
        switch (finish)
        {
        case Finish::Metal:   return { 7, 9};
        case Finish::Wood:    return {14, 5};
        case Finish::Rock:    return {17, 4};
        case Finish::Leaf:    return {10, 4};
        case Finish::Frost:   return { 6, 6};
        case Finish::Cloth:   return {12, 3};
        case Finish::Masonry: return {13, 5};
        default:              return {16, 0};
        }
    }

    inline Effect Particle(const char* name)
    {
        if (!std::strncmp(name,"m_",2)) return Effect::Ink;
        const auto has=[name](const char* s){return std::strstr(name,s)!=nullptr;};
        if (has("fire") || has("flame") || has("boom") || has("baku")) return Effect::Flame;
        if (has("dengeki") || has("spark") || has("thunder") || has("shock") ||
            has("aura") || has("sword") || has("hibana")) return Effect::Arc;
        return Effect::Soft;
    }
}
