#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusJump.hpp"


//
//  Shredder (Ultimate Shredder rig "enemy090", Common/Stage/ST58OB1.lpac)
//
//  Ability <-> original motion / timing (090UltimateShredder.cpp, BaseAI6034.cpp):
//      D  tap (0)  motion "AA"  Heavy Tengu Sword melee cleave (hit sphere only, no magic, no aura)
//      D  charge 1 motion "E"   Thunder: one strike per target foot position when the motion ends
//      D  charge 2 motion "C"   Elec attack: 2 elec-balls (hand bones 4 and 3) at the 3rd timing marker
//      D  charge 3 motion "AA"  Tengu Sword barrage: 3 swords fan (centre, +-0.25) at the timing marker
//      Jump+Atk    motion "F2"  Descending stomp -> CTouchdown plays "F3" + Wind Press (scale 2.0)
//      AABBC       motion "F3"  Touchdown: Wind Press (scale 3.0) once at start
//      R           motion chain B1 -> B2 (dash 15) -> B3 (dash 20) -> B4   (CChargeAttackObserver)
//
namespace Shredder
{
    const RwV3d JUMPATTACK_VELOCITY          = { 0.0f, -9.0f, 7.0f };

    class CAttackJump : public CStatus
    {
    public:
        virtual bool IsEnableChangeStatus(PLAYERTYPES::STATUS status) override;
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
    };

    class CTouchdown : public PlayerStatus::CTouchdown
    {
    public:
        virtual void OnAttach(void) override;
    };

    class CAttackAABBC : public PlayerStatus::CAttackAABBC
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
        virtual void OnDischargeWave(void) override;
    };

    class CAttackB : public PlayerStatus::CAttackB
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
        virtual void OnDischargeWave(MAGIC_GENERIC::STEP step) override;

    private:
        void ShotTenguSword(void);
        void ShotElball(void);
        void ShotThunder(void);

    private:
        int32   m_level;
        int32   m_nTimingCount;
        bool    m_bFired;
    };

    class CConsole : public CStatus
    {
    public:
        virtual bool IsEnableChangeStatus(PLAYERTYPES::STATUS status) override;
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;

    private:
        float   m_fStartTimer;
    };
}; /* namespace Shredder */


class CShredder : public CPlayerCharacter
{
public:
    CShredder(GAMETYPES::COSTUME costume);
    virtual ~CShredder(void);
};
