# Registration and object lifetime

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/System/GameObject`

## Responsibility

GameObjectManager tracks objects across updates. Type metadata and object references connect independent systems without making every object a player or enemy.

## Where to start

Find the object registration, update dispatch and removal points. Check whether a caller keeps a reference beyond an object's lifetime.

## What to check

Remove an object during active play, then reload the scene. Watch for duplicate updates, dangling references and missing cleanup.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/GameObject)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [GameObject.cpp](../../../../../../../../../../src/Game/System/GameObject/GameObject.cpp) | `CGameObject::~CGameObject` · `CGameObject::Run` · `CGameObject::MessageProc` |
| [GameObject.hpp](../../../../../../../../../../src/Game/System/GameObject/GameObject.hpp) | `CGameObject` |
| [GameObjectManager.cpp](../../../../../../../../../../src/Game/System/GameObject/GameObjectManager.cpp) | `CObjectCollector::operator` · `COutOfGenerationCollector::operator` · `CFindFromName::operator` |
| [GameObjectManager.hpp](../../../../../../../../../../src/Game/System/GameObject/GameObjectManager.hpp) | `CGameObject` · `CGameObjectManager` |
| [GameObjectType.hpp](../../../../../../../../../../src/Game/System/GameObject/GameObjectType.hpp) | `GAMEOBJECTTYPE` · `VALUE` |
| [GameObjectTypes.hpp](../../../../../../../../../../src/Game/System/GameObject/GameObjectTypes.hpp) | `GAMEOBJECTTYPES` · `FLAG` |
