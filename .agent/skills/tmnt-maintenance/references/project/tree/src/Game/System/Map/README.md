# World geometry, camera and collision

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/STAGE_SPECIFIC_ENTITY_EXTRACTION.md)

`src/Game/System/Map`

## Responsibility

WorldMap, MapClumpModelMan and MapCollision provide world resources. MapCamera and CameraDataMan select the view. A visible mesh can differ from a collision or camera volume.

## Where to start

Find the stage package and its world, collision and camera records. Use the model index to distinguish BSP worlds from DFF clumps before adjusting placement.

## What to check

Check a wall, an edge, an elevated surface and camera transitions. Compare the same location with a different player model to isolate scale problems.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Map)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [CameraDataMan.cpp](../../../../../../../../../../src/Game/System/Map/CameraDataMan.cpp) | `CCameraData::~CCameraData` · `CCameraData::Read` · `CCameraData::PostRead` |
| [CameraDataMan.hpp](../../../../../../../../../../src/Game/System/Map/CameraDataMan.hpp) | `CCameraDataManager` |
| [MapAttribute.cpp](../../../../../../../../../../src/Game/System/Map/MapAttribute.cpp) | `CMapAttribute::CheckAttribute` |
| [MapAttribute.hpp](../../../../../../../../../../src/Game/System/Map/MapAttribute.hpp) | `CMapAttribute` |
| [MapCamera.cpp](../../../../../../../../../../src/Game/System/Map/MapCamera.cpp) | `CIntroduction::Skip` · `CIntroduction::Update` · `CVibration::Period` |
| [MapCamera.hpp](../../../../../../../../../../src/Game/System/Map/MapCamera.hpp) | `CCamera` · `CMapCamera` · `CIntroduction` |
| [MapClumpModelMan.cpp](../../../../../../../../../../src/Game/System/Map/MapClumpModelMan.cpp) | `CMapModelInfo::~CMapModelInfo` · `CMapModelInfo::Cleanup` · `CMapModelInfo::SetName` |
| [MapClumpModelMan.hpp](../../../../../../../../../../src/Game/System/Map/MapClumpModelMan.hpp) | `CMapClumpModelManager` |
| [MapCollision.cpp](../../../../../../../../../../src/Game/System/Map/MapCollision.cpp) | `CMapCollision::GetMaterialTextureName` · `CMapCollision::GetMaterialColor` · `Intersection::PointWithinTriangle` |
| [MapCollision.hpp](../../../../../../../../../../src/Game/System/Map/MapCollision.hpp) | `CMapCollision` · `COLLISIONPARAM` |
| [MapCollisionModel.cpp](../../../../../../../../../../src/Game/System/Map/MapCollisionModel.cpp) | `CMapCollisionModelContainer::CheckModelCollisionCallback` · `CMapCollisionModelContainer::GetMaterialTextureName` · `CMapCollisionModelContainer::GetMaterialColor` |
| [MapCollisionModel.hpp](../../../../../../../../../../src/Game/System/Map/MapCollisionModel.hpp) | `CMapCollisionModel` · `COLLISIONPARAM_MODEL` |
| [MapTypes.hpp](../../../../../../../../../../src/Game/System/Map/MapTypes.hpp) | `MAPTYPES` · `HITTYPE` · `GIMMICKTYPE` |
| [WorldMap.cpp](../../../../../../../../../../src/Game/System/Map/WorldMap.cpp) | `CWorldMapManager::~CWorldMapManager` · `CWorldMapManager::OnLoaded` · `CWorldMapManager::ReadWorldBsp` |
| [WorldMap.hpp](../../../../../../../../../../src/Game/System/Map/WorldMap.hpp) | `CWorldMap` · `DRAWTYPE` · `WEATHER` |
