# Attack, defense and movement states

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/player-system.md)

`src/Game/Component/Player/ConcretePlayerStatus`

## Responsibility

PlayerStatusBasic, Attack, Damage, Guard, Jump and Throw divide action state logic. Entering and leaving an action can depend on motion timing and interruption.

## Where to start

Trace the entry condition, the current motion and each exit. Inspect the fallback when the native enemy rig lacks a one-shot player animation.

## What to check

Test an interrupted attack, landing during a move, a blocked hit and a missed throw. Confirm control returns after every exit.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [PlayerStatusAttack.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.cpp) | `CAttackCommon::OnAttach` · `CAttackCommon::OnRun` · `CAttackA::OnAttach` |
| [PlayerStatusAttack.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusAttack.hpp) | `PlayerStatus` · `CAttackCommon` · `CAttackA` |
| [PlayerStatusBasic.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusBasic.cpp) | `CIdle::OnAttach` · `CIdle::OnDetach` · `CIdle::OnRun` |
| [PlayerStatusBasic.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusBasic.hpp) | `PlayerStatus` · `CIdle` · `CWalk` |
| [PlayerStatusDamage.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusDamage.cpp) | `CKnockCommon::OnAttach` · `CKnockCommon::OnDetach` · `CKnockCommon::OnRun` |
| [PlayerStatusDamage.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusDamage.hpp) | `PlayerStatus` · `CKnockCommon` · `CKnockFront` |
| [PlayerStatusGuard.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusGuard.cpp) | `CGuardReady::OnAttach` · `CGuardReady::OnDetach` · `CGuardReady::OnRun` |
| [PlayerStatusGuard.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusGuard.hpp) | `PlayerStatus` · `CGuardReady` · `CGuard` |
| [PlayerStatusJump.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusJump.cpp) | `CJumpReady::OnAttach` · `CJumpReady::OnDetach` · `CJumpReady::OnRun` |
| [PlayerStatusJump.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusJump.hpp) | `PlayerStatus` · `CJumpReady` · `CJumpCommon` |
| [PlayerStatusThrow.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusThrow.cpp) | `CLiftChallenge::OnAttach` · `CarryConfig::Find` · `CLiftChallenge::OnDetach` |
| [PlayerStatusThrow.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerStatus/PlayerStatusThrow.hpp) | `CGameObject` · `PlayerStatus` · `CLiftChallenge` |
