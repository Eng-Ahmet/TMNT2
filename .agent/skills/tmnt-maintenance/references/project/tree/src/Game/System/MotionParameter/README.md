# Animation event data

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-audit.md)

`src/Game/System/MotionParameter`

## Responsibility

Attack, hit sphere, chain, trail and timing parameters describe actions associated with motion playback. An animation can load without all of its expected markers.

## Where to start

Match the rig and animation key to the parameter package. Follow the active frame into MotionParameterController and check which consumer reads the marker.

## What to check

Observe the first and last active frame, a combo transition and an interruption. Verify damage against a real receiver before declaring an attack complete.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/MotionParameter)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AttackParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/AttackParameter.cpp) | `CAttackParameter::~CAttackParameter` · `CAttackParameter::Initialize` · `CAttackParameter::Attach` |
| [AttackParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/AttackParameter.hpp) | `CHitAttackData` · `CAttackParameter` · `INIT_PARAMETER` |
| [ChainMotionParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/ChainMotionParameter.cpp) | `CChainMotionParameter::~CChainMotionParameter` · `CChainMotionParameter::Initialize` · `CChainMotionParameter::Attach` |
| [ChainMotionParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/ChainMotionParameter.hpp) | `CChainMotionParameter` · `INIT_PARAMETER` · `ATTACH_PARAMETER` |
| [CharacterParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/CharacterParameter.cpp) | `CCharacterParameter::~CCharacterParameter` · `CCharacterParameter::Cleanup` · `CCharacterParameter::Initialize` |
| [CharacterParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/CharacterParameter.hpp) | `CCharacterParameter` · `INIT_PARAMETER` |
| [HitSphereParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/HitSphereParameter.cpp) | `CHitSphereParameter::~CHitSphereParameter` · `CHitSphereParameter::Initialize` · `CHitSphereParameter::GetBoneID` |
| [HitSphereParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/HitSphereParameter.hpp) | `CHitSphereParameter` · `INIT_PARAMETER` |
| [LocusParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/LocusParameter.cpp) | `CLocusParameter::~CLocusParameter` · `CLocusParameter::Initialize` · `CLocusParameter::GetBoneID` |
| [LocusParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/LocusParameter.hpp) | `CLocusParameter` · `INIT_PARAMETER` |
| [MotionParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/MotionParameter.cpp) | `CMotionParameter::~CMotionParameter` · `CMotionParameter::Initialize` · `CMotionParameter::CreateAttackParameter` |
| [MotionParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/MotionParameter.hpp) | `CMotionParameter` · `INIT_PARAMETER` |
| [MotionParameterController.cpp](../../../../../../../../../../src/Game/System/MotionParameter/MotionParameterController.cpp) | `CMotionParameterController::~CMotionParameterController` · `CMotionParameterController::GetMotionNum` · `CMotionParameterController::GetMotionName` |
| [MotionParameterController.hpp](../../../../../../../../../../src/Game/System/MotionParameter/MotionParameterController.hpp) | `CHitAttackData` · `CHitCatchData` · `CMotionParameter` |
| [MotionParameterManager.cpp](../../../../../../../../../../src/Game/System/MotionParameter/MotionParameterManager.cpp) | `CBinaryReader::~CBinaryReader` · `CBinaryReader::PosCurrent` · `CBinaryReader::PosOriginal` |
| [MotionParameterManager.hpp](../../../../../../../../../../src/Game/System/MotionParameter/MotionParameterManager.hpp) | `CCharacterParameter` · `CMotionParameterManager` |
| [TimingParameter.cpp](../../../../../../../../../../src/Game/System/MotionParameter/TimingParameter.cpp) | `CTimingParameter::~CTimingParameter` · `CTimingParameter::Initialize` · `CTimingParameter::GetKind` |
| [TimingParameter.hpp](../../../../../../../../../../src/Game/System/MotionParameter/TimingParameter.hpp) | `CTimingParameter` · `TIMING_KIND` · `INIT_PARAMETER` |
