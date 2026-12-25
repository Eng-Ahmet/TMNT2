# Interactive world objects

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/Component/Gimmick`

## Responsibility

GimmickFactory selects an object by identifier. GimmickManager tracks stage objects, while models, movement, parameters and queries describe their behavior.

## Where to start

Find the GimmickID and factory case for the object. Follow construction from its stage data into its concrete behavior and movement strategy.

## What to check

Check activation, repeated contact, state reset and stage teardown. Confirm that losing the visual model cannot leave an invisible collision obstacle.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Gimmick)

## Inside this directory

- [Doors, hazards and interactive props](ConcreteGimmick/README.md) · `ConcreteGimmick`
- [Prop movement and trajectories](MoveStrategy/README.md) · `MoveStrategy`
- [Shared object helpers](Utils/README.md) · `Utils`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Gimmick.cpp](../../../../../../../../../../src/Game/Component/Gimmick/Gimmick.cpp) | `CGimmick::~CGimmick` · `CGimmick::Run` · `CGimmick::MessageProc` |
| [Gimmick.hpp](../../../../../../../../../../src/Game/Component/Gimmick/Gimmick.hpp) | `CGimmickModel` · `CGimmickMove` · `CGimmickQuery` |
| [GimmickData.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickData.cpp) | `CGimmickData::~CGimmickData` · `CGimmickData::Read` · `CGimmickData::PostRead` |
| [GimmickData.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickData.hpp) | `CGimmickData` · `GIMMICKDATA` · `MGD_HEADER` |
| [GimmickDebug.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickDebug.cpp) | 630 bytes |
| [GimmickDebug.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickDebug.hpp) | `CGimmickDebug` |
| [GimmickFactory.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickFactory.cpp) | `CGimmickFactory::Create` · `std::strcmp` |
| [GimmickFactory.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickFactory.hpp) | `CGimmick` · `CGimmickFactory` |
| [GimmickID.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickID.hpp) | `GIMMICKID` · `VALUE` |
| [GimmickInfo.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickInfo.cpp) | `CGimmickInfo::MakeName` · `CGimmickInfo::GetBaseName` · `CGimmickInfo::GetDrawPriority` |
| [GimmickInfo.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickInfo.hpp) | `CGimmickInfo` · `DRAWPRI` · `PARAMTYPE` |
| [GimmickManager.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickManager.cpp) | `EVENT_PARAM::Init` · `CGimmickEventDispatcher::~CGimmickEventDispatcher` · `CGimmickEventDispatcher::Dispatch` |
| [GimmickManager.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickManager.hpp) | `CGimmick` · `CGimmickManager` |
| [GimmickModel.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickModel.cpp) | `CGimmickModel::~CGimmickModel` · `CGimmickModel::Draw` · `CGimmickModel::UpdateFrame` |
| [GimmickModel.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickModel.hpp) | `CModel` · `CGimmickModel` · `CNormalGimmickModel` |
| [GimmickMotion.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickMotion.cpp) | `CGimmickMotion::~CGimmickMotion` · `CGimmickMotion::Update` · `CGimmickMotion::StartRepeat` |
| [GimmickMotion.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickMotion.hpp) | `CMotionController` · `CModel` · `CGimmickMotion` |
| [GimmickMove.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickMove.cpp) | `CGimmickMove::~CGimmickMove` · `CGimmickMove::OnMove` · `CGimmickMove::Move` |
| [GimmickMove.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickMove.hpp) | `CGimmickMove` · `MOVESTATE` · `STATE` |
| [GimmickParam.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickParam.hpp) | `GIMMICKPARAM` · `QUATERNION` · `GIMMICK_COMMON_HEAD` |
| [GimmickQuery.cpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickQuery.cpp) | 27 bytes |
| [GimmickQuery.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickQuery.hpp) | `CGimmick` · `CGimmickQuery` · `CStateGimmickQuery` |
| [GimmickTypes.hpp](../../../../../../../../../../src/Game/Component/Gimmick/GimmickTypes.hpp) | `GIMMICKTYPES` · `EVENTTYPE` · `QUERY` |
