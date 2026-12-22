#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Shredder (Ultimate Shredder rig "enemy090", Common/Stage/ST58OB1.lpac)
//
//  Ability <-> original motion / timing (090UltimateShredder.cpp, BaseAI6034.cpp):
//      D  level 1  motion "AA"  Tengu Sword, fired ONCE at the motion's timing marker, 3 swords fan (centre,+-0.25)
//      D  level 2  motion "C"   Elec attack, 2 elec-balls (hand bones 4 and 3) at the 3rd timing marker
//      D  level 3  motion "E"   Thunder, one strike per target foot position when the motion ends
//      AABBC       motion "F3"  Touchdown: Wind Press (scale 3.0) once at start
//      R           motion chain B1 -> B2 (dash 15) -> B3 (dash 20) -> B4   (CChargeAttackObserver)
//
namespace Shredder
{
    const RwV3d JUMPATTACK_VELOCITY          = { 0.0f, -6.5f, 14.0f };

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
}; /* namespace Shredder */


class CShredder : public CPlayerCharacter
{
public:
    CShredder(GAMETYPES::COSTUME costume);
    virtual ~CShredder(void);
};
