#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Hun (rig "enemy083" = Hun B, Common/Stage/ST56NB.lpac)
//
//  Ability <-> original motion / timing (BaseHunChr.cpp, 083Hun.cpp):
//      D  tap (0)  motion "D"   Signature spinning double-arm strike (8 hit spheres, no magic, no aura)
//      D  charge 1 motion "B"   Wind Press at the motion's timing marker, feet + (0,0,0.9), scale 1.0,
//                               status FLYAWAY, camera shake (0.75, 1.0, 8)      -> ONE damage event
//      D  charge 2 motion "C"   Heavy charge smash (hit spheres from motion data)
//      D  charge 3 motion "B"   Super Wind Press (scale 1.6) at timing marker
//      AABBC       motion "D"   Spinning finisher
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
