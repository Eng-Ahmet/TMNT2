#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Miyamoto Usagi (rig "enemy085", Common/Stage/ST60X_D09.lpac)
//
//  Ability <-> original motion / timing (085MiyamotoUsagi.cpp):
//      D  tap (0)  motion "Counter"  Fast rabbit-samurai iaijutsu slash (0 energy; chains D->F->F at Tier >= 1)
//      D  charge 1 motion "BB"       [30 Energy] Blade Flash at t>=0.6s + Wind Press (scale 1.0) at t>=1.0s
//      D  charge 2 motion "AAAAA"    [65 Energy] Advancing 5-hit rapid samurai sword flurry (8 hit spheres)
//      D  charge 3 motion "DAttack3" [100 Energy] Grand Advancing Iaijutsu Gale: lunge + Blade Flash + Wind Press (scale 1.7, FLYAWAY)
//      AABBC       motion "DAttack3" finishing slash (empowered Blade Flash + Wind Press scale 1.4 if >= 30 energy)
//      R           chain DAttack1 -> DAttack2 (dash to the nearest enemy) -> DAttack3   (CRunAttackStatusObserver)
//
namespace MiyamotoUsagi
{
    const RwV3d JUMPATTACK_VELOCITY = { 0.0f, -4.5f, 12.0f };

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
        bool    m_bFlash;
        bool    m_bWindPress;
    };
}; /* namespace MiyamotoUsagi */


class CMiyamotoUsagi : public CPlayerCharacter
{
public:
    CMiyamotoUsagi(GAMETYPES::COSTUME costume);
    virtual ~CMiyamotoUsagi(void);
};
