# Fighter implementations and borrowing rigs

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/character-specializations.md)

`src/Game/Component/Player/ConcretePlayerCharacter`

## Responsibility

The folder contains individual fighter implementations, shared combat timing and Training adapters. Shredder, Usagi, Elite Guard and Hun have distinct combat identities.

## Where to start

Start with PlayerCharacter::New, then open the selected implementation. Use BossAbilityUtil, TrainingActions and TrainingEntity to trace the requested move to a loaded motion and effect.

## What to check

Check the actor, motion, contact, damage and recovery separately. A visible effect alone cannot prove that a move hit its target. Compare an unrelated fighter after a shared change.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [BossAbilityUtil.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/BossAbilityUtil.hpp) | `BossAbilityUtil` · `BOSSCHAINSTEP` · `CBossChainAttack` |
| [Casey.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Casey.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Casey.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Casey.hpp) | `Casey` · `MOTIONNAMES` · `CAttackJump` |
| [CombatTiming.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/CombatTiming.hpp) | `CombatTiming` |
| [Donatello.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Donatello.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Donatello.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Donatello.hpp) | `Donatello` · `MODELPART` · `MOTIONNAMES` |
| [EliteGuard.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/EliteGuard.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [EliteGuard.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/EliteGuard.hpp) | `EliteGuard` · `CAttackJump` · `CAttackAABBC` |
| [ExpansionCombatSystem.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/ExpansionCombatSystem.hpp) | `ExpansionCombat` · `PLAYER_ENERGY_STATE` |
| [Homelander.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Homelander.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Homelander.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Homelander.hpp) | `Homelander` · `MOTIONNAMES` · `CAttackJump` |
| [Hun.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Hun.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Hun.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Hun.hpp) | `Hun` · `CAttackJump` · `CAttackAABBC` |
| [Karai.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Karai.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Karai.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Karai.hpp) | `Karai` · `MOTIONNAMES` · `CAttackJump` |
| [Leonardo.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Leonardo.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Leonardo.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Leonardo.hpp) | `Leonardo` · `MOTIONNAMES` · `CAttackJump` |
| [Michelangero.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Michelangero.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Michelangero.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Michelangero.hpp) | `Michelangero` · `MOTIONNAMES` · `CAttackJump` |
| [MiyamotoUsagi.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/MiyamotoUsagi.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [MiyamotoUsagi.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/MiyamotoUsagi.hpp) | `MiyamotoUsagi` · `CAttackJump` · `CAttackAABBC` |
| [Raphael.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Raphael.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Raphael.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Raphael.hpp) | `Raphael` · `MOTIONNAMES` · `CAttackJump` |
| [Shredder.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Shredder.cpp) | `CElectricHands::Begin` · `CElectricHands::End` · `CElectricHands::Step` |
| [Shredder.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Shredder.hpp) | `Shredder` · `CElectricHands` · `CAttackJump` |
| [Slashuur.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Slashuur.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Slashuur.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Slashuur.hpp) | `Slashuur` · `MOTIONNAMES` · `CAttackJump` |
| [Splinter.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Splinter.cpp) | `CAttackJump::OnAttach` · `CAttackJump::OnDetach` · `CAttackJump::OnRun` |
| [Splinter.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/Splinter.hpp) | `Splinter` · `MOTIONNAMES` · `CAttackJump` |
| [TrainingActions.inl](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingActions.inl) | 9,867 bytes |
| [TrainingEntity.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingEntity.cpp) | `CTrainingEntity::Controller` · `CTrainingEntity::RequestStatusMorphing` · `CTrainingEntity::Pose` |
| [TrainingEntity.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingEntity.hpp) | `CManipulator` · `CTrainingEntity` |
