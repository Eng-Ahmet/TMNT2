#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusJump.hpp"


//
//  Shredder (Ultimate Shredder rig "enemy090", Common/Stage/ST58OB1.lpac)
//
//  Ability <-> original motion / timing (090UltimateShredder.cpp, BaseAI6034.cpp):
//      D  tap (0)  motion "AA"  Heavy Tengu Sword melee cleave (0 energy; chains D->F->F at Tier >= 1)
//      D  charge 1 motion "E"   [30 Energy] Thunder: one strike per target foot position when the motion ends
//      D  charge 2 motion "C"   [65 Energy] Elec attack: 2 elec-balls (hand bones 4 and 3) at the 3rd timing marker
//      D  charge 3 motion "AA"  [100 Energy] Tengu Sword barrage: 3 swords fan (centre, +-0.25) at the timing marker
//      Jump+Atk    motion "F2"  Descending stomp -> CTouchdown plays "F3" + Wind Press (scale 2.0)
//      AABBC       motion "F3"  Touchdown: Wind Press (empowered scale 3.0 if >= 30 energy, else scale 1.6)
//      R           motion chain B1 -> B2 (dash 15) -> B3 (dash 20) -> B4   (CChargeAttackObserver)
//
namespace Shredder
{
    // Per-status and per-player. C is used by the F chain and charged D.
    // Console interactions that reuse C must never cast an attack.
    class CElectricHands
    {
    public:
        void Begin(CPlayerCharacter& player);
        void Step(CPlayerCharacter& player, bool charged);
        void End();
        int Markers() const { return m_markers; }
    private:
        uint32 m_glow[2] = {};
        int m_markers = 0;
        float m_refresh = 0.f;
        float m_lastMarker = -1.f;
    };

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

    private:
        bool    m_bEmpowered;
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
        void ShotThunder(void);

    private:
        int32   m_level;
        CElectricHands m_hands;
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
