#include "../src/Game/Sequence/Menu/RingMatch.hpp"
#include <cassert>
using namespace Ring;
int main()
{
    const Input jab{0,true}, slam{0,false,true}, block{0,false,false,true};
    Match m;
    auto run=[&](int n,Input a,Input b){while(n--) m.Step(1.f/60,a,b);};
    auto close=[&](){m.mode=Local; m.Start(); m.f[1].x=m.f[0].x+52;};
    close(); run(10,jab,{});
    assert(m.f[0].hp==100 && m.f[1].hp==89);
    close(); run(10,block,jab);
    assert(m.f[0].hp==100 && m.f[1].hp==100);
    close(); run(16,block,slam);
    assert(m.f[0].hp==76 && m.f[1].hp==100 && m.f[0].lift>0);
    close(); m.f[0].hp=m.f[1].hp=11; run(10,jab,jab);
    assert(m.phase==Result && !m.f[0].hp && !m.f[1].hp);
    m.Start(); run(45,jab,slam);
    assert(m.f[0].hp==100 && m.f[1].hp==100);
    m.phase=Paused; float t=m.time; run(40,{1},{-1}); assert(t==m.time);
    m.mode=Cpu; m.Start(); run(1800,{},{});
    assert(m.phase==Result && !m.f[0].hp && m.f[1].hp==100);
    m.mode=Practice; m.Start(); run(10,jab,{});
    assert(m.hits==1 && m.damage==11);
    run(120,{},{});
    assert(!m.hits && !m.damage && m.f[1].hp==100);
    for(int i=0;i<3000;++i)
    {
        m.Step(1.f/30,{1,i%2==0,i%5==0},{});
        assert(m.f[0].x>=58 && m.f[1].x<=582 && m.f[1].x-m.f[0].x>=45.99f);
        assert(m.phase==Fight && m.f[0].hp==100 && m.f[1].hp>0);
    }
}
