#pragma once
#include "System/Common/Controller.hpp"

// The low 16 bits are the physical buttons used by Controller and LAN.
// Translate the device layout before applying the game's per-port mappings.
namespace PCPad
{
    using C = CController;
    enum class Kind { Generic, Xbox, PlayStation };

    struct Sample
    {
        unsigned buttons;
        int leftX, leftY, rightX, rightY;
    };

    inline unsigned Directions(int x, int y)
    {
        unsigned result=0;
        if (x<=-16000) result|=C::DIGITAL_LLEFT;
        if (x>= 16000) result|=C::DIGITAL_LRIGHT;
        if (y<=-16000) result|=C::DIGITAL_LDOWN;
        if (y>= 16000) result|=C::DIGITAL_LUP;
        return result;
    }

    inline unsigned Hat(unsigned pov)
    {
        if (pov>=36000) return 0;
        const unsigned masks[]={1,9,8,10,2,6,4,5};
        return masks[((pov+2250)/4500)%8];
    }

    inline unsigned DirectButtons(const unsigned char* buttons, Kind kind)
    {
        const unsigned generic[]={C::DIGITAL_RDOWN,C::DIGITAL_RLEFT,C::DIGITAL_RRIGHT,C::DIGITAL_RUP,
            C::DIGITAL_L1,C::DIGITAL_L2,C::DIGITAL_R1,C::DIGITAL_R2,
            C::DIGITAL_SELECT,C::DIGITAL_START,C::DIGITAL_L3,C::DIGITAL_R3};
        const unsigned sony[]={C::DIGITAL_RLEFT,C::DIGITAL_RDOWN,C::DIGITAL_RRIGHT,C::DIGITAL_RUP,
            C::DIGITAL_L1,C::DIGITAL_R1,C::DIGITAL_L2,C::DIGITAL_R2,
            C::DIGITAL_SELECT,C::DIGITAL_START,C::DIGITAL_L3,C::DIGITAL_R3};
        const unsigned* map=kind==Kind::PlayStation?sony:generic;
        unsigned result=0;
        for (int i=0;i<12;++i)
            if (buttons[i]&0x80) result|=map[i];
        return result;
    }

    inline unsigned XboxButtons(unsigned buttons, unsigned leftTrigger, unsigned rightTrigger)
    {
        // XInput orders the D-pad as up/down/left/right, followed by Start and Back.
        const unsigned map[]={C::DIGITAL_LUP,C::DIGITAL_LDOWN,C::DIGITAL_LLEFT,C::DIGITAL_LRIGHT,
            C::DIGITAL_START,C::DIGITAL_SELECT,C::DIGITAL_L3,C::DIGITAL_R3,
            C::DIGITAL_L1,C::DIGITAL_R1,0,0,
            C::DIGITAL_RDOWN,C::DIGITAL_RRIGHT,C::DIGITAL_RLEFT,C::DIGITAL_RUP};
        unsigned result=0;
        for (int i=0;i<16;++i)
            if (buttons&(1u<<i)) result|=map[i];
        if (leftTrigger>30) result|=C::DIGITAL_L2;
        if (rightTrigger>30) result|=C::DIGITAL_R2;
        return result;
    }

    inline unsigned Local(const Sample& sample)
    {
        return sample.buttons | Directions(sample.leftX,sample.leftY);
    }

    // One edge per press, including across lobby phase changes.
    inline unsigned LobbyTaps(unsigned held, unsigned& previous)
    {
        unsigned pressed=held&~previous;
        previous=held;
        unsigned taps=pressed&(C::DIGITAL_LUP|C::DIGITAL_LDOWN);
        if (pressed&C::DIGITAL_START) taps|=4;
        if (pressed&C::DIGITAL_RDOWN) taps|=8;
        if (pressed&(C::DIGITAL_RRIGHT|C::DIGITAL_SELECT)) taps|=16;
        if (pressed&C::DIGITAL_RLEFT) taps|=32;
        if (pressed&C::DIGITAL_RUP) taps|=64;
        return taps;
    }

    inline unsigned Network(unsigned held)
    {
        // Preserve the established LAN wire format. R3 is local connection info.
        return held&0x2fffu;
    }
}
