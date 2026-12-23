#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Miyamoto Usagi (rig "enemy085", Common/Stage/ST60X_D09.lpac)
//
//  Ability <-> original motion / timing (085MiyamotoUsagi.cpp):
//      D  tap (0)  motion "Counter"  Fast rabbit-samurai iaijutsu slash (3 hit spheres, no magic, no aura)
//      D  charge 1 motion "BB"       Blade Flash at t>=0.6s (visual), Wind Press 1.5 ahead at t>=1.0s (ONE event)
//      D  charge 2 motion "AAAAA"    Long rapid sword flurry (8 hit spheres)
//      D  charge 3 motion "BB"       Blade Flash at t>=0.6s + wide Wind Press (scale 1.6) at t>=1.0s
//      AABBC       motion "DAttack3" finishing slash (hit spheres from the motion data only)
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
