# Collision categories and combat contact

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/TRAINING_ATTACK_RESULTS.md)

`src/Game/System/Hit`

## Responsibility

BodyHitManager handles physical contacts. HitAttackManager uses attack and catch data for combat. Intersection contains geometry tests.

## Where to start

Trace an attack volume and a receiver through their categories, intersection and result dispatch. Check the timing interval and per-target repeat rules.

## What to check

Test a centered hit, a near miss, a guard and two targets. Compare the number of registered contacts against damage events.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Hit)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [BodyHitData.cpp](../../../../../../../../../../src/Game/System/Hit/BodyHitData.cpp) | `CBodyHitData::~CBodyHitData` · `CBodyHitData::InitData` · `CBodyHitData::SetHitID` |
| [BodyHitData.hpp](../../../../../../../../../../src/Game/System/Hit/BodyHitData.hpp) | `CBodyHitData` · `STATE` |
| [BodyHitManager.cpp](../../../../../../../../../../src/Game/System/Hit/BodyHitManager.cpp) | `CBodyHitContainer::CBodyHitContainer` · `CBodyHitContainer::~CBodyHitContainer` · `CBodyHitContainer::Check` |
| [BodyHitManager.hpp](../../../../../../../../../../src/Game/System/Hit/BodyHitManager.hpp) | `CBodyHitData` · `CBodyHitManager` |
| [HitAttackData.cpp](../../../../../../../../../../src/Game/System/Hit/HitAttackData.cpp) | `CHitAttackData::~CHitAttackData` · `CHitAttackData::Cleanup` · `CHitAttackData::CopyData` |
| [HitAttackData.hpp](../../../../../../../../../../src/Game/System/Hit/HitAttackData.hpp) | `CHitCatchData` · `CGameObject` · `CHitAttackData` |
| [HitAttackManager.cpp](../../../../../../../../../../src/Game/System/Hit/HitAttackManager.cpp) | `CCatchDataRecord::~CCatchDataRecord` · `CCatchDataRecord::Cleanup` · `CCatchDataRecord::SetNewAllocated` |
| [HitAttackManager.hpp](../../../../../../../../../../src/Game/System/Hit/HitAttackManager.hpp) | `CHitAttackData` · `CHitCatchData` · `CHitAttackManager` |
| [HitCatchData.cpp](../../../../../../../../../../src/Game/System/Hit/HitCatchData.cpp) | `CHitCatchData::~CHitCatchData` · `CHitCatchData::Cleanup` · `CHitCatchData::CopyData` |
| [HitCatchData.hpp](../../../../../../../../../../src/Game/System/Hit/HitCatchData.hpp) | `CHitAttackData` · `CGameObject` · `CHitCatchData` |
| [HitDebug.cpp](../../../../../../../../../../src/Game/System/Hit/HitDebug.cpp) | 275 bytes |
| [HitDebug.hpp](../../../../../../../../../../src/Game/System/Hit/HitDebug.hpp) | `CHitDebug` |
| [Intersection.cpp](../../../../../../../../../../src/Game/System/Hit/Intersection.cpp) | `Math::Vec3_Dot` |
| [Intersection.hpp](../../../../../../../../../../src/Game/System/Hit/Intersection.hpp) | `Intersection` |
