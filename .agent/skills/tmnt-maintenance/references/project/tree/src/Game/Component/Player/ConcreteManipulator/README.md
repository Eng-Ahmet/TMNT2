# Character input translation

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/ENTITY_CONTROL_IMPLEMENTATION.md)

`src/Game/Component/Player/ConcreteManipulator`

## Responsibility

Manipulators translate controls into character actions. ExpansionAIController supports AI-driven actions. Physical controller discovery occurs earlier in the platform layer.

## Where to start

Find the manipulator selected for the actor. Inspect the input edge, held state, allowed status and generated command. Check CPU choices independently.

## What to check

Compare keyboard, pad and CPU requests for the same action. Hold then release the button across a status change and confirm there is only one initial press.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [ExpansionAIController.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ExpansionAIController.hpp) | `ExpansionAI` · `MOVE_CMD` · `ATTACK_CMD` |
| [ManipulatorCasey.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorCasey.cpp) | `CCaseyManipulator::~CCaseyManipulator` |
| [ManipulatorCasey.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorCasey.hpp) | `CCaseyManipulator` |
| [ManipulatorDonatello.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorDonatello.cpp) | `CDonatelloManipulator::~CDonatelloManipulator` |
| [ManipulatorDonatello.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorDonatello.hpp) | `CDonatelloManipulator` |
| [ManipulatorHomelander.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorHomelander.cpp) | `CHomelanderManipulator::~CHomelanderManipulator` · `CHomelanderManipulator::IsAIEnabled` · `CHomelanderManipulator::SetAIEnabled` |
| [ManipulatorHomelander.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorHomelander.hpp) | `CHomelanderManipulator` |
| [ManipulatorKarai.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorKarai.cpp) | `CKaraiManipulator::~CKaraiManipulator` |
| [ManipulatorKarai.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorKarai.hpp) | `CKaraiManipulator` |
| [ManipulatorLeonardo.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorLeonardo.cpp) | `CLeonardoManipulator::~CLeonardoManipulator` |
| [ManipulatorLeonardo.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorLeonardo.hpp) | `CLeonardoManipulator` |
| [ManipulatorMichelangero.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorMichelangero.cpp) | `CMichelangeroManipulator::~CMichelangeroManipulator` · `CMichelangeroManipulator::BranchForStatus` · `CMichelangeroManipulator::RunAttackJump` |
| [ManipulatorMichelangero.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorMichelangero.hpp) | `CMichelangeroManipulator` |
| [ManipulatorRaphael.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorRaphael.cpp) | `CRaphaelManipulator::~CRaphaelManipulator` |
| [ManipulatorRaphael.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorRaphael.hpp) | `CRaphaelManipulator` |
| [ManipulatorSlashuur.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorSlashuur.cpp) | `CSlashuurManipulator::~CSlashuurManipulator` |
| [ManipulatorSlashuur.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorSlashuur.hpp) | `CSlashuurManipulator` |
| [ManipulatorSplinter.cpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorSplinter.cpp) | `CSplinterManipulator::~CSplinterManipulator` |
| [ManipulatorSplinter.hpp](../../../../../../../../../../../src/Game/Component/Player/ConcreteManipulator/ManipulatorSplinter.hpp) | `CSplinterManipulator` |
