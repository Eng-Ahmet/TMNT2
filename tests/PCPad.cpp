#include <cassert>
#include <cstdint>
#include <windows.h>
#include <Xinput.h>

using uint32=std::uint32_t;
using int32=std::int32_t;
using int16=std::int16_t;
using uint8=std::uint8_t;
#define BITSOF(x) (sizeof(x)*8)
#include "System/PC/PCPad.hpp"

int main()
{
    using namespace PCPad;
    assert(Directions(8192,-8192)==0);
    assert(Directions(-32000,32000)==(C::DIGITAL_LLEFT|C::DIGITAL_LUP));
    assert(Hat(0xffff)==0 && Hat(0xffffffff)==0 && Hat(36000)==0);
    const unsigned hats[]={1,9,8,10,2,6,4,5};
    for (unsigned i=0;i<8;i++) assert(Hat(i*4500)==hats[i]);

    const unsigned masks[]={1,2,4,8,512,256,4096,32768,1024,8192,0,0,32,128,64,16};
    for (int i=0;i<16;++i) assert(XboxButtons(1u<<i,0,0)==masks[i]);
    assert(XboxButtons(0,30,30)==0);
    assert(XboxButtons(0,31,255)==(C::DIGITAL_L2|C::DIGITAL_R2));
    const unsigned sony[]={64,32,128,16,1024,8192,2048,16384,256,512,4096,32768};
    const unsigned generic[]={32,64,128,16,1024,2048,8192,16384,256,512,4096,32768};
    for (int i=0;i<12;++i)
    {
        unsigned char raw[12]={};
        raw[i]=0x80;
        assert(DirectButtons(raw,Kind::PlayStation)==sony[i]);
        assert(DirectButtons(raw,Kind::Generic)==generic[i]);
    }

    unsigned old=0;
    const auto press=[&](unsigned button,unsigned tap){
        unsigned held=XboxButtons(button,0,0);
        assert(LobbyTaps(held,old)==tap);
        for (int tick=0;tick<120;++tick) assert(LobbyTaps(held,old)==0);
        assert(LobbyTaps(0,old)==0);
    };
    press(XINPUT_GAMEPAD_DPAD_UP,1);
    press(XINPUT_GAMEPAD_DPAD_DOWN,2);
    press(XINPUT_GAMEPAD_START,4);
    press(XINPUT_GAMEPAD_A,8);
    press(XINPUT_GAMEPAD_B,16);
    press(XINPUT_GAMEPAD_X,32);
    press(XINPUT_GAMEPAD_Y,64);
    press(XINPUT_GAMEPAD_BACK,16);
    press(XINPUT_GAMEPAD_A,8);
    Sample move={XboxButtons(XINPUT_GAMEPAD_RIGHT_SHOULDER|XINPUT_GAMEPAD_A,0,0),-20000,0,0,0};
    assert(Network(Local(move))==(C::DIGITAL_LLEFT|C::DIGITAL_R1|C::DIGITAL_RDOWN));
    assert(Network(C::DIGITAL_R3)==0);
    assert(Network(0xffffffff)==0x2fff);
    assert(Network(Local({}))==0);
}
