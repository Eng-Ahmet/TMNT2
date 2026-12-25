# Shared object helpers

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/Component/Gimmick/Utils`

## Responsibility

GeneratorObj and GimmickUtils support more than one object implementation. A common helper can affect every stage that uses its callers.

## Where to start

Find the concrete caller before changing a utility. Inspect the object identifier, spawn parameters and the lifetime of the resulting reference.

## What to check

Spawn twice, remove one object and leave the stage. Confirm that an independent generator still works and that references to the removed object are discarded.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Gimmick/Utils)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [GeneratorObj.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/Utils/GeneratorObj.cpp) | `MANIP::Generate` · `MANIP::Show` · `MANIP::Activate` |
| [GeneratorObj.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/Utils/GeneratorObj.hpp) | `CEnemy` · `CGenEnemyManipTable` · `MANIP` |
| [GimmickUtils.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/Utils/GimmickUtils.cpp) | `CGimmickUtils::QuaternionToRotationMatrix` · `CGimmickUtils::QuaternionFromAxisAngle` · `CGimmickUtils::QuaternionToRotationY` |
| [GimmickUtils.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/Utils/GimmickUtils.hpp) | `CHitAttackData` · `CGimmickUtils` |
