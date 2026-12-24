#pragma once

#include "Game/Component/Player/Manipulator.hpp"
#include "ExpansionAIController.hpp"


class CHomelanderManipulator : public CManipulator
{
public:
    CHomelanderManipulator(CPlayerCharacter* pPlayerChr, int32 nControllerNo);
    virtual ~CHomelanderManipulator(void);
    virtual void Run(void) override;

    bool IsAIEnabled(void) const;
    void SetAIEnabled(bool bEnable);

private:
    bool HasManualHumanInput(void) const;
    void ApplyAIDecisionToInput(const ExpansionAI::AI_ACTION& rAction);

private:
    ExpansionAI::CExpansionAIController m_ai;
    bool                                m_bAIEnabled;
};
