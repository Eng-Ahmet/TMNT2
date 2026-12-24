#pragma once
#include <cmath>

namespace Ring
{
    enum Mode { Cpu, Local, Practice };
    enum Phase { Closed, Select, Fight, Paused, Result };
    struct Input { int move=0; bool strike=false, grab=false, guard=false; };
    struct Fighter
    {
        float x=0, wait=0, stun=0, impact=0, travel=0, lift=0;
        int hp=100;
        bool guarding=false, throwing=false;
    };
    struct Match
    {
        Fighter f[2];
        Mode mode=Cpu;
        Phase phase=Closed;
        float time=0, decision=0, recovery=0;
        int hits=0, damage=0, turn=0;
        Input cpu;
        void Start()
        {
            const Mode chosen=mode;
            *this=Match{};
            mode=chosen;
            phase=Fight;
            f[0].x=mode==Practice ? 263.f : 190.f;
            f[1].x=mode==Practice ? 337.f : 450.f;
        }
        static float Tick(float value,float dt){return value>dt?value-dt:0.f;}
        Input Plan(float gap,float dt)
        {
            decision=Tick(decision,dt);
            if (!decision)
            {
                ++turn;
                decision=.16f+.035f*(turn%4);
                cpu={};
                if (gap>76) cpu.move=-1;
                else if (turn%5==1 && !f[0].guarding) cpu.guard=true;
                else if (gap<=60 && (f[0].guarding || turn%4==0)) cpu.grab=true;
                else if (f[0].guarding) cpu.move=-1;
                else cpu.strike=true;
            }
            return cpu;
        }
        void Step(float dt,Input a,Input b)
        {
            if (phase!=Fight || dt<=0) return;
            if (dt>.05f) dt=.05f;
            time+=dt;
            if (mode==Cpu) b=Plan(f[1].x-f[0].x,dt);
            if (mode==Practice)
            {
                b={};
                recovery=Tick(recovery,dt);
                if (!recovery && hits)
                {
                    f[1].hp=100;
                    hits=damage=0;
                }
                if (!f[1].stun && f[1].x-f[0].x>74) b.move=-1;
            }
            Input input[]={a,b};
            bool land[2]={};
            for (int i=0;i<2;++i)
            {
                Fighter& p=f[i];
                const Input& key=input[i];
                p.wait=Tick(p.wait,dt);
                p.stun=Tick(p.stun,dt);
                p.lift=Tick(p.lift,dt);
                p.guarding=false;
                if (p.stun) continue;
                if (p.impact>0)
                {
                    p.impact=Tick(p.impact,dt);
                    land[i]=!p.impact;
                }
                if (p.wait) continue;
                p.guarding=key.guard;
                if (p.guarding) continue;
                if (key.strike || key.grab)
                {
                    p.throwing=key.grab;
                    p.wait=key.grab?.76f:.38f;
                    p.impact=key.grab?.18f:.09f;
                    continue;
                }
                p.x+=key.move*134.f*dt;
                p.travel+=std::abs(key.move)*dt*13.f;
            }
            Bound();
            const float gap=f[1].x-f[0].x;
            // Resolve both contacts against the same positions and guard states.
            for (int i=0;i<2;++i)
            {
                Fighter& p=f[i];
                Fighter& target=f[1-i];
                if (!land[i] || gap>(p.throwing?61.f:85.f)) continue;
                const bool blocked=target.guarding && !p.throwing;
                const int amount=blocked?0:(p.throwing?24:11);
                target.x+=(i?-1:1)*(blocked?4.f:(p.throwing?55.f:13.f));
                if (blocked) continue;
                target.stun=p.throwing?.48f:.19f;
                target.lift=p.throwing?.48f:0;
                target.impact=0;
                target.hp=target.hp>amount?target.hp-amount:0;
                if (mode==Practice)
                {
                    ++hits;
                    damage+=amount;
                    recovery=1.6f;
                    if (!target.hp) target.hp=100;
                }
            }
            Bound();
            if (!f[0].hp || !f[1].hp) phase=Result;
        }
        void Bound()
        {
            if (f[0].x<58) f[0].x=58;
            if (f[1].x>582) f[1].x=582;
            if (f[1].x-f[0].x>=46) return;
            float left=(f[0].x+f[1].x)*.5f-23;
            f[0].x=left<58?58:left>536?536:left;
            f[1].x=f[0].x+46;
        }
    };
}
