#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Hun (rig "enemy083" = Hun B, Common/Stage/ST56NB.lpac)
//
//  Ability <-> original motion / timing (BaseHunChr.cpp, 083Hun.cpp):
//      D  tap (0)  motion "D"   Signature spinning double-arm strike (0 energy; chains D->F->F at Tier >= 1)
//      D  charge 1 motion "B"   [30 Energy] Seismic Shockwave Slam: Wind Press (scale 1.0, FLYAWAY) + camera shake
//      D  charge 2 motion "C"   [65 Energy] Armored Juggernaut Bull-Charge Smash: high-speed forward rush into heavy slam
//      D  charge 3 motion "D"   [100 Energy] Titan Earthquake Whirlwind: advancing spin + massive Wind Press (scale 1.8, FLYAWAY)
//      AABBC       motion "D"   Spinning finisher (empowered Wind Press scale 1.3 FLYAWAY if >= 30 energy)
//      R           motion "A"   original punch (aimed at the target) preceded by a short gap-closing step
//
namespace Hun
{
    const RwV3d JUMPATTACK_VELOCITY = { 0.0f, -9.5f, 6.0f };

    class CAttackJump : public CStatus
    {
    public:
        virtual bool IsEnableChangeStatus(PLAYERTYPES::STATUS status) override;
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
    };

    class CAttackAABBC : public PlayerStatus::CAttackAABBC
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
        virtual void OnDischargeWave(void) override;

    private:
        bool    m_bEmpowered;
        bool    m_bWaveFired;
    };

    class CAttackB : public PlayerStatus::CAttackB
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
        virtual void OnDischargeWave(MAGIC_GENERIC::STEP step) override;

    private:
        int32   m_level;
        float   m_fTimer;
        bool    m_bFired;
    };

    class CPush : public CStatus
    {
    public:
        virtual bool IsEnableChangeStatus(PLAYERTYPES::STATUS status) override;
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
    };
}; /* namespace Hun */


class CHun : public CPlayerCharacter
{
public:
    CHun(GAMETYPES::COSTUME costume);
    virtual ~CHun(void);
};
