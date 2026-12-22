#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Hun (rig "enemy083" = Hun B, Common/Stage/ST56NB.lpac)
//
//  Ability <-> original motion / timing (BaseHunChr.cpp, 083Hun.cpp):
//      D  level 1  motion "B"   Wind Press at the motion's timing marker, feet + (0,0,0.9), scale 1.0,
//                               status FLYAWAY, camera shake (0.75, 1.0, 8)      -> ONE damage event
//      D  level 2  motion "C"   heavy smash   (hit spheres from the motion data only; water-splash effect not reproduced)
//      D  level 3  motion "D"   heavy strike  (hit spheres from the motion data only)
//      AABBC       motion "D"   same heavy strike as the finisher
//      R           motion "A"   original punch (aimed at the target) preceded by a short gap-closing step
//
namespace Hun
{
    const RwV3d JUMPATTACK_VELOCITY = { 0.0f, -7.0f, 12.5f };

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
}; /* namespace Hun */


class CHun : public CPlayerCharacter
{
public:
    CHun(GAMETYPES::COSTUME costume);
    virtual ~CHun(void);
};
