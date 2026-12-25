# Base character and attack dispatch

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-audit.md)

`src/Game/System/Character`

## Responsibility

CharacterManager manages shared actors. Character and CharacterAttackCalculator connect motion updates to collision and combat calculations.

## Where to start

Start with the active motion and follow the attack parameter into the generated collision volume. Identify the owner and target categories before investigating damage.

## What to check

Compare a visual swing with its active hit frames. Test an enemy, an object and a miss while checking the expected target filters.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Character)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Character.cpp](../../../../../../../../../../src/Game/System/Character/Character.cpp) | `CCharacter::~CCharacter` · `CCharacter::Run` · `CCharacter::MessageProc` |
| [Character.hpp](../../../../../../../../../../src/Game/System/Character/Character.hpp) | `CHitAttackData` · `CHitCatchData` · `CCharacterAttackCalculator` |
| [CharacterAttackCalculator.cpp](../../../../../../../../../../src/Game/System/Character/CharacterAttackCalculator.cpp) | `CCharacterAttackCalculator::~CCharacterAttackCalculator` · `CCharacterAttackCalculator::CalcAtackParameter` · `CCharacterAttackCalculator::CalcDamage` |
| [CharacterAttackCalculator.hpp](../../../../../../../../../../src/Game/System/Character/CharacterAttackCalculator.hpp) | `CCharacter` · `CGameObject` · `CHitAttackData` |
| [CharacterManager.cpp](../../../../../../../../../../src/Game/System/Character/CharacterManager.cpp) | `CSearchPtrFunctor::operator` · `CDrawFunctor::operator` · `CCharacterContainer::~CCharacterContainer` |
| [CharacterManager.hpp](../../../../../../../../../../src/Game/System/Character/CharacterManager.hpp) | `CCharacter` · `CCharacterManager` |
| [CharacterTypes.hpp](../../../../../../../../../../src/Game/System/Character/CharacterTypes.hpp) | `CHitAttackData` · `CHARACTERTYPES` · `BONEID` |
