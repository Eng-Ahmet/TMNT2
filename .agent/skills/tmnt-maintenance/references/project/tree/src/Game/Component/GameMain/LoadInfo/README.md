# Per-scene resource requests

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/STAGE_SPECIFIC_ENTITY_EXTRACTION.md)

`src/Game/Component/GameMain/LoadInfo`

## Responsibility

Load information tables describe player, ride, enemy, effect, map, stage and victory resources. Some fighters borrow a rig from a stage package.

## Where to start

Compare PlayerLoadInfo with EnemyLoadInfo and the binary loader. A borrowed actor needs the matching rig and effects while the selected arena retains its map and camera.

## What to check

Start two different arenas with the same borrowed rig. Verify that stage geometry, camera and gimmicks match the selected arena in both cases.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [EffectLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/EffectLoadInfo.cpp) | `CEffectCommonLoadInfo::MakeFileName` · `EFFECTID::IsGeneric` · `CEffectLoadInfo::MakeFileName` |
| [EffectLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/EffectLoadInfo.hpp) | `CEffectCommonLoadInfo` · `CEffectLoadInfo` |
| [EnbuLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/EnbuLoadInfo.cpp) | `CEnbuLoadInfo::~CEnbuLoadInfo` · `CEnbuLoadInfo::GetFileID` · `CEnbuLoadInfo::MakeFileName` |
| [EnbuLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/EnbuLoadInfo.hpp) | `CEnbuLoadInfo` |
| [EnemyLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/EnemyLoadInfo.cpp) | `CEnemyCommonLoadInfo::MakeFileName` · `CEnemyLoadInfo::MakeFileName` · `ENEMYID::GetImplementProgress` |
| [EnemyLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/EnemyLoadInfo.hpp) | `CEnemyCommonLoadInfo` · `CEnemyLoadInfo` |
| [MapLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/MapLoadInfo.cpp) | `CMapLoadInfo::~CMapLoadInfo` · `CMapLoadInfo::MakeFileName` |
| [MapLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/MapLoadInfo.hpp) | `CMapLoadInfo` |
| [PlayerLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/PlayerLoadInfo.cpp) | `CPlayerCommonLoadInfo::MakeFileName` · `CPlayerLoadInfo::~CPlayerLoadInfo` · `CPlayerLoadInfo::GetFileID` |
| [PlayerLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/PlayerLoadInfo.hpp) | `CPlayerCommonLoadInfo` · `CPlayerLoadInfo` |
| [RidePlayerLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/RidePlayerLoadInfo.cpp) | `CRidePlayerLoadInfo::~CRidePlayerLoadInfo` · `CRidePlayerLoadInfo::GetFileID` · `CRidePlayerLoadInfo::MakeFileName` |
| [RidePlayerLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/RidePlayerLoadInfo.hpp) | `CRidePlayerLoadInfo` |
| [StageLoadInfo.cpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/StageLoadInfo.cpp) | `CStageCommonLoadInfo::~CStageCommonLoadInfo` · `CStageCommonLoadInfo::GetFileID` · `CStageCommonLoadInfo::MakeFileName` |
| [StageLoadInfo.hpp](../../../../../../../../../../../src/Game/Component/GameMain/LoadInfo/StageLoadInfo.hpp) | `CStageCommonLoadInfo` · `CStageGimmickSetDataLoadInfo` · `CStageLoadInfo` |
