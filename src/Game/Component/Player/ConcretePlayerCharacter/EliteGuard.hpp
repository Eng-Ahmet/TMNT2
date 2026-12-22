#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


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

    private:
        bool m_bDischarged;
    };

    class CAttackB : public PlayerStatus::CAttackB
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
        virtual void OnDischargeWave(MAGIC_GENERIC::STEP step) override;

    private:
        bool m_bDischarged;
    };

    class CAttackDashWarp : public PlayerStatus::CAttackKnife
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
    };
}; /* namespace EliteGuard */


class CEliteGuard : public CPlayerCharacter
{
public:
    CEliteGuard(GAMETYPES::COSTUME costume);
    virtual ~CEliteGuard(void);
};
