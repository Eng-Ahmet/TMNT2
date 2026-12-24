#pragma once

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/Component/Player/PlayerStatus.hpp"
#include "Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp"


//
//  Elite Guard (Foot Elite A rig "enemy076" + shadow rig "enemy092", Common/Stage/ST52FB.lpac)
//
//  Ability <-> original behaviour (BaseEliteFootChr.cpp, 076EliteFootA.cpp):
//      D  tap (0)  motion "AAA"  Spinning weapon strike (0 energy, two complete turns; chains D->F->F at Tier >= 1)
//      D  charge 1 [30 Energy]   Shadow Split Lv1: 1 dark clone peels out of body (12s, zero warp flash)
//      D  charge 2 [65 Energy]   Shadow Split Lv2: 2 flanking clones (12s) + immediate advancing "A" weapon strike
//      D  charge 3 [100 Energy]  Shadow Split Lv3: 3 elite clones (15s) + immediate advancing "AAA" shadow whirlwind
//      AABBC       motion "AAA"  Spinning finisher (splits 1 flanking shadow clone for 10s if >= 30 energy)
//      R           smooth shadow rush toward nearest hostile enemy, then "A" blade strike (limited ammo)
//
namespace EliteGuard
{
    void SummonShadowClones(CPlayerCharacter* owner,int32 count,const RwV3d& origin,float lifetime=12.f,int variant=0);
    const RwV3d JUMPATTACK_VELOCITY = { 0.0f, -5.0f, 10.0f };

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
        float   m_fSpinTimer;
        bool    m_bEmpowered;
        bool    m_bCloneSplit;
    };

    class CAttackB : public PlayerStatus::CAttackB
    {
    public:
        virtual void OnAttach(void) override;
        virtual void OnDetach(void) override;
        virtual void OnRun(void) override;
        virtual void OnDischargeWave(MAGIC_GENERIC::STEP step) override;

    private:
        bool    m_bChargeDenied;
        int32   m_nClones;
        float   m_fTimer;
        bool    m_bSummoned;
        bool    m_bFollowUp;
        float   m_fFollowUpTimer;
        RwV3d   m_vAnchorPos;
    };
}; /* namespace EliteGuard */


class CEliteGuard : public CPlayerCharacter
{
public:
    CEliteGuard(GAMETYPES::COSTUME costume);
    virtual ~CEliteGuard(void);
};
