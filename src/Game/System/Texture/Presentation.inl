// Colour work is independent of sprite metrics, UV cuts and animation timing.
namespace Presentation
{
    enum class Style { None, Panel, Art, Map, Medal, Ink, Alloy, Cloth, Stone };
    inline Style Interface(const char* set,const char* name)
    {
        auto is=[set](const char* key){return !std::strcmp(set,key);};
        auto has=[name](const char* key){return std::strstr(name,key)!=nullptr;};
        if (has("mask") || has("shadow") || has("fade") || has("black") || has("glow") ||
            is("Logo") || is("logo_mini") || is("logotr") || is("neon")) return Style::None;
        if (has("_txt_") || has("_text_") || has("_name_") || has("_num") || has("arrow") ||
            has("icon") || has("cursor") || is("EnemyRadar")) return Style::Ink;
        if (is("MessageWindow") || is("Options") || is("password") || is("BG") ||
            is("viewer_base") || is("Home") || is("ride_2d") || has("_win")) return Style::Panel;
        if (!std::strncmp(set,"area_",5) || is("nexusmenu")) return Style::Map;
        if (!std::strncmp(set,"result",6) || is("gg_clear") || is("antique")) return Style::Medal;
        return Style::Art;
    }

    inline void Grade(RwRGBA& p,Style style)
    {
        if (style==Style::None || p.alpha<64) return;
        const int lum=MaterialDetail::Light(p);
        // Fade the split tone at both endpoints. Keep black ink and white paper.
        const int weight=(lum<128?lum:255-lum)*p.alpha/255;
        const int dark=weight*(255-lum)/2048, lit=weight*lum/2048;
        int r=0,g=0,b=0,sat=0;
        switch(style)
        {
        case Style::Panel: r=-dark; g=lit/2; b=dark+lit; break;
        case Style::Map: r=lit-dark; g=lit; b=dark; sat=12; break;
        case Style::Medal: r=lit; g=lit/2; b=dark-lit; sat=14; break;
        case Style::Art: r=lit/2; b=dark/2; sat=18; break;
        case Style::Ink: r=g=b=(lum-128)*weight/1600; break;
        case Style::Alloy: r=lit-dark/2; g=lit; b=dark+lit; break;
        case Style::Cloth: r=g=b=-dark/2; sat=24; break;
        case Style::Stone: r=lit/2; b=dark/2; break;
        default: break;
        }
        auto tint=[=](int value,int shift){
            return MaterialDetail::Shade(value,shift+(sat?(value-lum)/sat:0));
        };
        p.red=tint(p.red,r); p.green=tint(p.green,g); p.blue=tint(p.blue,b);
    }

    inline void Fixed(RwImage* image,Style style)
    {
        for(int y=0;y<RwImageGetHeight(image);++y)
        {
            auto* p=reinterpret_cast<RwRGBA*>(RwImageGetPixels(image)+y*RwImageGetStride(image));
            for(int x=0;x<RwImageGetWidth(image);++x) Grade(p[x],style);
        }
    }
}
