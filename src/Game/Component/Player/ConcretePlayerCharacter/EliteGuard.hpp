#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Elite Guard (Foot Elite A rig "enemy076" + shadow rig "enemy092", Common/Stage/ST52FB.lpac)
//
//  Ability <-> original behaviour (BaseEliteFootChr.cpp, 076EliteFootA.cpp):
//      D  level 1/2/3   Bunshin: 1 / 2 / 3 shadow clones ("enemy092"). Original keeps the boss in Idle while the
//                       clones appear. Clones are FRIENDLY (attack nearest enemy for 12s), exactly ONE spawn event.
//      AABBC            motion "AAC" spin attack, moving forward at run speed * 1.2 (CSpinAttackStatusObserver)
//      R                shadow warp (CEliteWarpStatusObserver: warp_start effect) behind the nearest enemy, then "A"
//
namespace EliteGuard
{
    const RwV3d JUMPATTACK_VELOCITY = { 0.0f, -6.5f, 13.5f };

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
        int32   m_nClones;
        float   m_fTimer;
        bool    m_bSummoned;
    };
}; /* namespace EliteGuard */


class CEliteGuard : public CPlayerCharacter
{
public:
    CEliteGuard(GAMETYPES::COSTUME costume);
    virtual ~CEliteGuard(void);
};
