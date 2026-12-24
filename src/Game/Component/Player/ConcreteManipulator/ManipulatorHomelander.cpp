#include "Game/Component/GameMain/Training.hpp"
#include "ManipulatorHomelander.hpp"

#include "Game/Component/Player/PlayerCharacter.hpp"
#include "Game/System/Misc/Gamepad.hpp"
#include "Game/System/Sound/GameSound.hpp"

#ifdef TARGET_PC
#include "System/PC/PCSpecific.hpp"
#include "System/PC/PCPhysicalControllerKey.hpp"
#endif /* TARGET_PC */


CHomelanderManipulator::CHomelanderManipulator(CPlayerCharacter* pPlayerChr, int32 nControllerNo)
: CManipulator("hl_mp", pPlayerChr, nControllerNo)
, m_ai()
, m_bAIEnabled(false)
{
    // Auto-enable intelligent ELITE_GUARD-grade AI for any non-human/CPU controller slot
    if (m_nControllerNo >= IGamepad::Max())
        m_bAIEnabled = true;
};


CHomelanderManipulator::~CHomelanderManipulator(void)
{
    if (m_pPlayerChr)
        m_ai.Reset(m_pPlayerChr->GetPlayerNo());
};


bool CHomelanderManipulator::IsAIEnabled(void) const
{
    return m_bAIEnabled;
};


void CHomelanderManipulator::SetAIEnabled(bool bEnable)
{
    if (m_bAIEnabled != bEnable)
    {
        m_bAIEnabled = bEnable;
        if (m_pPlayerChr)
        {
            m_ai.Reset(m_pPlayerChr->GetPlayerNo());
            OUTPUT("[DBG][AI] P%d %s AI autopilot %s\n",
                   m_pPlayerChr->GetPlayerNo() + 1,
                   m_pPlayerChr->GetName(),
                   m_bAIEnabled ? "ENABLED" : "DISABLED");
        };
    };
};


bool CHomelanderManipulator::HasManualHumanInput(void) const
{
    return (m_input.m_move != MOVE_IDLE)
        || (m_input.m_dash == DASH_ON)
        || (m_input.m_jump == JUMP_ON)
        || (m_input.m_attack != ATTACK_OFF)
        || (m_input.m_attackCharge == ATTACK_CHARGE_ON)
        || (m_input.m_knife == KNIFE_ON)
        || (m_input.m_guard == GUARD_ON)
        || (m_input.m_lift == LIFT_ON);
};


void CHomelanderManipulator::ApplyAIDecisionToInput(const ExpansionAI::AI_ACTION& rAction)
{
    ClearInput();

    switch (rAction.move)
    {
    case ExpansionAI::MOVE_WALK: m_input.m_move = MOVE_WALK; break;
    case ExpansionAI::MOVE_RUN:  m_input.m_move = MOVE_RUN;  break;
    default:                     m_input.m_move = MOVE_IDLE; break;
    };

    m_input.m_fDirection   = rAction.direction;
    m_input.m_dash         = rAction.dash       ? DASH_ON          : DASH_OFF;
    m_input.m_jump         = rAction.jump       ? JUMP_ON          : JUMP_OFF;
    m_input.m_attackCharge = rAction.holdCharge ? ATTACK_CHARGE_ON : ATTACK_CHARGE_OFF;
    m_input.m_knife        = rAction.useR       ? KNIFE_ON         : KNIFE_OFF;
    m_input.m_guard        = rAction.guard      ? GUARD_ON         : GUARD_OFF;
    m_input.m_recover      = rAction.recover    ? RECOVER_ON       : RECOVER_OFF;
    m_input.m_passive      = rAction.passive    ? PASSIVE_ON       : PASSIVE_OFF;

    switch (rAction.attack)
    {
    case ExpansionAI::ATK_A: m_input.m_attack = ATTACK_A; break;
    case ExpansionAI::ATK_B: m_input.m_attack = ATTACK_B; break;
    case ExpansionAI::ATK_C: m_input.m_attack = ATTACK_C; break;
    default:                 m_input.m_attack = ATTACK_OFF; break;
    };
};


void CHomelanderManipulator::Run(void)
{
    AnalyzeInputDevice();

#ifdef TARGET_PC
    // F9 toggles live ELITE_GUARD-grade AI Autopilot on/off for the active expansion character
    if (!Training::Active() && CPCSpecific::IsKeyTrigger(DIK_F9))
    {
        SetAIEnabled(!m_bAIEnabled);
        CGameSound::PlaySE(SDCODE_SE(4118));
    };
#endif /* TARGET_PC */

    // When AI is enabled, drive the character intelligently unless a human on a real pad actively overrides
    const bool bIsCpuSlot = (m_nControllerNo >= IGamepad::Max());
    if (!Training::Active() && m_bAIEnabled && (bIsCpuSlot || !HasManualHumanInput()))
    {
        ExpansionAI::AI_ACTION action = {};
        m_ai.ThinkAndDecide(*m_pPlayerChr, action);
        ApplyAIDecisionToInput(action);
    };

    SetConfusionInput();
    SetSpecificAbilityFlag();
    BranchForStatus(m_pPlayerChr->GetStatus());
};
