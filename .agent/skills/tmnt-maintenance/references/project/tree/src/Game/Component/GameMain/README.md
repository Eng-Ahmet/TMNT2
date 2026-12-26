# Stage orchestration and Training

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/TRAINING_MODE_ALL_ENTITIES.md)

`src/Game/Component/GameMain`

## Responsibility

GameLoader, stage tables and actor containers coordinate a running scene. Training.hpp describes the selection steps, 68 venues and a practice health maximum of 1,000.

## Where to start

Trace Fighter, Control, Rival and Arena into Playing or Racing. Match EntityCatalog and TrainingMaps against the artwork, then inspect TrainingProgress for campaign-based awards.

Training::Pursuit tracks the jump cooldown and second-jump window for each round. The roster loader clears edge-connected black pixels in each of the 75 actor cells while preserving dark costumes. Map previews use a separate path without this step.

## What to check

Choose a player, opponent and arena in order. Check duplicate-family rejection, a race objective, a return to the menu and an unchanged campaign save.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/GameMain)

## Inside this directory

- [Per-scene resource requests](LoadInfo/README.md) · `LoadInfo`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AntiqueID.hpp](../../../../../../../../../../src/Game/Component/GameMain/AntiqueID.hpp) | `ANTIQUEID` · `VALUE` |
| [AreaID.hpp](../../../../../../../../../../src/Game/Component/GameMain/AreaID.hpp) | `AREAID` · `VALUE` |
| [AreaInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/AreaInfo.cpp) | `CAreaInfo::GetDispName` · `CAreaInfo::GetDispWorldName` · `CAreaInfo::GetEpisode` |
| [AreaInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/AreaInfo.hpp) | `CAreaInfo` |
| [AutoHpCtrlObj.cpp](../../../../../../../../../../src/Game/Component/GameMain/AutoHpCtrlObj.cpp) | `CAutoHpCtrlObj::~CAutoHpCtrlObj` · `CAutoHpCtrlObj::Run` |
| [AutoHpCtrlObj.hpp](../../../../../../../../../../src/Game/Component/GameMain/AutoHpCtrlObj.hpp) | `CAutoHpCtrlObj` · `MODE` |
| [DatabaseItemID.hpp](../../../../../../../../../../src/Game/Component/GameMain/DatabaseItemID.hpp) | `DBITEMID` · `VALUE` |
| [EntityCatalog.hpp](../../../../../../../../../../src/Game/Component/GameMain/EntityCatalog.hpp) | `Training` · `Entity` |
| [EntityData.inl](../../../../../../../../../../src/Game/Component/GameMain/EntityData.inl) | 31,976 bytes |
| [EntityStages.inl](../../../../../../../../../../src/Game/Component/GameMain/EntityStages.inl) | 1,897 bytes |
| [GameEnemy.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameEnemy.cpp) | `CGameEnemy::Dummy` · `CGameEnemy::~CGameEnemy` · `CGameEnemy::Attach` |
| [GameEnemy.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameEnemy.hpp) | `CEnemy` · `CGameEnemy` |
| [GameEnemyContainer.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameEnemyContainer.cpp) | `CGameEnemyContainer::~CGameEnemyContainer` · `CGameEnemyContainer::GameEnemy` · `CGameEnemyContainer::Regist` |
| [GameEnemyContainer.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameEnemyContainer.hpp) | `CGameEnemy` · `CEnemy` · `CGameEnemyContainer` |
| [GameEvent.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameEvent.cpp) | `CGameEvent::Property` · `CGameEvent::AttachProperty` · `CGameEvent::DetachProperty` |
| [GameEvent.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameEvent.hpp) | `CGamePropertyObject` · `CGimmick` · `CEnemy` |
| [GameGimmick.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameGimmick.cpp) | `CGameGimmick::Dummy` · `CGameGimmick::~CGameGimmick` · `CGameGimmick::Attach` |
| [GameGimmick.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameGimmick.hpp) | `CGimmick` · `CGameGimmick` |
| [GameGimmickContainer.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameGimmickContainer.cpp) | `CGameGimmickContainer::~CGameGimmickContainer` · `CGameGimmickContainer::GameGimmick` · `CGameGimmickContainer::Regist` |
| [GameGimmickContainer.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameGimmickContainer.hpp) | `CGameGimmick` · `CGimmick` · `CGameGimmickContainer` |
| [GameLoader.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameLoader.cpp) | `CGameLoader::Instance` · `CGameLoader::~CGameLoader` · `CGameLoader::loadObjectRecursive` |
| [GameLoader.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameLoader.hpp) | `CGameObjLoadInfo` · `CGameLoader` · `MODE` |
| [GameObjLoadInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameObjLoadInfo.cpp) | `CGameObjLoadInfo::~CGameObjLoadInfo` · `CGameObjLoadInfo::GetFileID` · `CGameObjLoadInfo::GetFileName` |
| [GameObjLoadInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameObjLoadInfo.hpp) | `CGameObjLoadInfo` |
| [GamePlayer.cpp](../../../../../../../../../../src/Game/Component/GameMain/GamePlayer.cpp) | `CGamePlayerSharedProperty::~CGamePlayerSharedProperty` · `CGamePlayerSharedProperty::AddRef` · `CGamePlayerSharedProperty::Release` |
| [GamePlayer.hpp](../../../../../../../../../../src/Game/Component/GameMain/GamePlayer.hpp) | `CPlayer` · `CPlayerCharacter` · `CGamePlayerContainer` |
| [GamePlayerContainer.cpp](../../../../../../../../../../src/Game/Component/GameMain/GamePlayerContainer.cpp) | `CGamePlayerContainer::~CGamePlayerContainer` · `CGamePlayerContainer::GamePlayer` · `CGamePlayerContainer::GetPlayerNum` |
| [GamePlayerContainer.hpp](../../../../../../../../../../src/Game/Component/GameMain/GamePlayerContainer.hpp) | `IGamePlayer` · `IGamePlayerContainer` · `CGamePlayer` |
| [GameProperty.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameProperty.cpp) | `CGameProperty::Initialize` · `CGameProperty::Terminate` · `CGameProperty::Period` |
| [GameProperty.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameProperty.hpp) | `CMapCamera` · `IGamePlayer` · `CGameGimmick` |
| [GamePropertyObj.cpp](../../../../../../../../../../src/Game/Component/GameMain/GamePropertyObj.cpp) | `CGamePropertyObject::~CGamePropertyObject` · `CGamePropertyObject::Period` · `CGamePropertyObject::updateTime` |
| [GamePropertyObj.hpp](../../../../../../../../../../src/Game/Component/GameMain/GamePropertyObj.hpp) | `CMapCamera` · `IGamePlayerContainer` · `CGameEnemyContainer` |
| [GamePropertyObj.inl](../../../../../../../../../../src/Game/Component/GameMain/GamePropertyObj.inl) | 1,792 bytes |
| [GameRadar.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameRadar.cpp) | `CGameRadarImpl::~CGameRadarImpl` · `CGameRadarImpl::Update` · `CGameRadarImpl::Draw` |
| [GameRadar.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameRadar.hpp) | `CGameRadar` |
| [GameStage.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameStage.cpp) | `CGameStage::GetCurrent` · `CGameStage::~CGameStage` · `CGameStage::Initialize` |
| [GameStage.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameStage.hpp) | `CEnemy` · `CMapCamera` · `CGameObject` |
| [GameStageCameraUpdater.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameStageCameraUpdater.cpp) | `CDefaultCameraUpdater::Instance` · `CDefaultCameraUpdater::Update` · `TrainingQA::Photo` |
| [GameStageCameraUpdater.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameStageCameraUpdater.hpp) | `CMapCamera` · `IGameStageCameraUpdater` · `CDefaultCameraUpdater` |
| [GameStageDebug.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameStageDebug.cpp) | `CGameStageDebug::Reset` |
| [GameStageDebug.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameStageDebug.hpp) | `CGameStageDebug` |
| [GameStageGauge.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameStageGauge.cpp) | `CBossExGauge::Start` · `CBossExGauge::Stop` · `CBossExGauge::Update` |
| [GameStageGauge.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameStageGauge.hpp) | `CEnemy` · `IGameStageExGauge` · `CBossExGauge` |
| [GameStagePause.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameStagePause.cpp) | `CDummyStagePause::Instance` · `CDummyStagePause::Start` · `CDummyStagePause::Stop` |
| [GameStagePause.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameStagePause.hpp) | `CMessageWindow` · `IGameStagePause` · `CDummyStagePause` |
| [GameToon.cpp](../../../../../../../../../../src/Game/Component/GameMain/GameToon.cpp) | 390 bytes |
| [GameToon.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameToon.hpp) | `GameToon` |
| [GameTypes.hpp](../../../../../../../../../../src/Game/Component/GameMain/GameTypes.hpp) | `GAMETYPES` · `STAGEMODE` · `GAMEMODE` |
| [ItemID.hpp](../../../../../../../../../../src/Game/Component/GameMain/ItemID.hpp) | `ITEMID` · `VALUE` |
| [ItemInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/ItemInfo.cpp) | `CItemInfo::IsValidID` |
| [ItemInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/ItemInfo.hpp) | `CItemInfo` |
| [MapID.hpp](../../../../../../../../../../src/Game/Component/GameMain/MapID.hpp) | `MAPID` · `VALUE` |
| [MapInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/MapInfo.cpp) | `CMapInfo::GetName` · `CMapInfo::GetCategory` |
| [MapInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/MapInfo.hpp) | `CMapInfo` · `CATEGORY` |
| [NexusInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/NexusInfo.cpp) | `CNexusInfo::GetTeamName` |
| [NexusInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/NexusInfo.hpp) | `CNexusInfo` |
| [SecretID.hpp](../../../../../../../../../../src/Game/Component/GameMain/SecretID.hpp) | `SECRETID` · `VALUE` |
| [SecretInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/SecretInfo.cpp) | `CSecretInfo::CheckStartArea` · `CSecretInfo::CheckEndArea` · `CGameData::Attribute` |
| [SecretInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/SecretInfo.hpp) | `CSecretInfo` |
| [StageID.hpp](../../../../../../../../../../src/Game/Component/GameMain/StageID.hpp) | `STAGEID` · `VALUE` |
| [StageInfo.cpp](../../../../../../../../../../src/Game/Component/GameMain/StageInfo.cpp) | `CStageInfo::GetFileID` · `CStageInfo::GetMapID` · `CStageInfo::GetBgmNo` |
| [StageInfo.hpp](../../../../../../../../../../src/Game/Component/GameMain/StageInfo.hpp) | `CStageInfo` · `CAMERAUPDATE` · `IMPLEMENT` |
| [Training.hpp](../../../../../../../../../../src/Game/Component/GameMain/Training.hpp) | `Training` · `Step` · `Pursuit` |
| [TrainingArtwork.hpp](../../../../../../../../../../src/Game/Component/GameMain/TrainingArtwork.hpp) | `Training` |
| [TrainingCourt.inl](../../../../../../../../../../src/Game/Component/GameMain/TrainingCourt.inl) | `Training` · `Court` · `Mesh` |
| [TrainingHUD.inl](../../../../../../../../../../src/Game/Component/GameMain/TrainingHUD.inl) | `Training` |
| [TrainingMaps.hpp](../../../../../../../../../../src/Game/Component/GameMain/TrainingMaps.hpp) | `Training` · `Venue` |
| [TrainingProgress.hpp](../../../../../../../../../../src/Game/Component/GameMain/TrainingProgress.hpp) | `Training` |
| [WorldID.hpp](../../../../../../../../../../src/Game/Component/GameMain/WorldID.hpp) | `WORLDID` · `VALUE` |
