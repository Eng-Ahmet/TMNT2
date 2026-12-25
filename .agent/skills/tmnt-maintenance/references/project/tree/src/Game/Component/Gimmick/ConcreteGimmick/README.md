# Doors, hazards and interactive props

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/carry-system.md)

`src/Game/Component/Gimmick/ConcreteGimmick`

## Responsibility

Concrete gimmicks include barriers, destructible props, generators, switches and environmental hazards. Similar props can differ in their trigger conditions.

## Where to start

For a blocked route, inspect the door or gate class and the object responsible for activation. For a hazard, trace the movement and damage independently.

## What to check

Trigger the object before and after its condition. Restart the area and check the initial state, collision and any associated animation.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [ApproachingTrailerGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ApproachingTrailerGimmick.cpp) | `CAttackBase::Run` · `CAttackBase::Charge` · `CAttackBase::SetShotPos` |
| [ApproachingTrailerGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ApproachingTrailerGimmick.hpp) | `CApproachingTrailerGimmickMove` · `CApproachingTrailerHeadGimmickMove` · `CGimmickMotion` |
| [BeltConveyorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BeltConveyorGimmick.cpp) | `CBeltConveyorGimmick::~CBeltConveyorGimmick` · `CBeltConveyorGimmick::Draw` · `CBeltConveyorGimmick::PostMove` |
| [BeltConveyorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BeltConveyorGimmick.hpp) | `CBeltConveyorGimmick` · `SUBID` |
| [BreakableCarGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BreakableCarGimmick.cpp) | `CBreakableCarGimmick::~CBreakableCarGimmick` · `CBreakableCarGimmick::Run` · `CBreakableCarGimmick::GetPosition` |
| [BreakableCarGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BreakableCarGimmick.hpp) | `CBreakableCarGimmick` · `STATE` · `SMOKESTATE` |
| [BreakableGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BreakableGimmick.cpp) | `CBreakableGimmickEffect::Init` · `CBreakableGimmickEffect::Start` · `CBreakableGimmickEffect::Run` |
| [BreakableGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BreakableGimmick.hpp) | `CBodyHitData` · `CFallGimmickMove` · `CBreakableGimmick` |
| [BridgePillarGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BridgePillarGimmick.cpp) | `CBridgePillarGimmick::~CBridgePillarGimmick` · `CBridgePillarGimmick::Query` · `CBridgePillarGimmick::PostMove` |
| [BridgePillarGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/BridgePillarGimmick.hpp) | `CGimmickMotion` · `CCuttingGimmickMove` · `CBridgePillarGimmick` |
| [CaveGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CaveGimmick.cpp) | `CCaveGimmick::~CCaveGimmick` · `CCaveGimmick::Query` · `CCaveGimmick::PreMove` |
| [CaveGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CaveGimmick.hpp) | `CCaveGimmick` · `STATUS` |
| [ConsoleGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ConsoleGimmick.cpp) | `CConsoleGimmick::~CConsoleGimmick` · `CConsoleGimmick::GetPosition` · `CConsoleGimmick::PostMove` |
| [ConsoleGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ConsoleGimmick.hpp) | `CConsoleGimmick` · `STATE` · `COLLTYPE` |
| [CrumbleFloorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CrumbleFloorGimmick.cpp) | `CCrumbleFloorGimmick::~CCrumbleFloorGimmick` · `CCrumbleFloorGimmick::PreMove` · `CCrumbleFloorGimmick::PostMove` |
| [CrumbleFloorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CrumbleFloorGimmick.hpp) | `CCrumbleFloorGimmickMove` · `CCrumbleFloorGimmick` |
| [CrystalGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CrystalGimmick.cpp) | `CCrystalEffect::~CCrystalEffect` · `CCrystalEffect::Start` · `CCrystalEffect::End` |
| [CrystalGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CrystalGimmick.hpp) | `CModuleManager` · `CCrystalGimmickMove` · `CCrystalGimmick` |
| [CuttingGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CuttingGimmick.cpp) | `CCuttingGimmickModel::~CCuttingGimmickModel` · `CCuttingGimmickModel::Draw` · `CCuttingGimmickModel::SetState` |
| [CuttingGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/CuttingGimmick.hpp) | `CCuttingGimmickMove` · `CCuttingGimmickModel` · `STATE` |
| [DescentCityGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/DescentCityGimmick.cpp) | `CDescentCityGimmick::~CDescentCityGimmick` · `CDescentCityGimmick::GetCenterPosition` · `CDescentCityGimmick::Draw` |
| [DescentCityGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/DescentCityGimmick.hpp) | `CDescentCityGimmick` · `STATE` |
| [DoorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/DoorGimmick.cpp) | `CDoorGimmick::~CDoorGimmick` · `CDoorGimmick::Run` · `CDoorGimmick::Draw` |
| [DoorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/DoorGimmick.hpp) | `CDoorGimmick` · `STATUS` |
| [EggGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/EggGimmick.cpp) | `CEggGimmick::~CEggGimmick` · `CEggGimmick::Run` · `CEggGimmick::Draw` |
| [EggGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/EggGimmick.hpp) | `CModuleManager` · `CEggGimmick` · `STATE` |
| [ElevatorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ElevatorGimmick.cpp) | `CElevatorGimmick::~CElevatorGimmick` · `CElevatorGimmick::Draw` · `CElevatorGimmick::Query` |
| [ElevatorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ElevatorGimmick.hpp) | `CElevatorPartsGimmick` · `CElevatorGimmick` · `ID` |
| [EventCheckGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/EventCheckGimmick.cpp) | `CSimpleEventCheckGimmick::~CSimpleEventCheckGimmick` · `CSimpleEventCheckGimmick::PostMove` · `CSimpleEventCheckGimmick::Init` |
| [EventCheckGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/EventCheckGimmick.hpp) | `CSimpleEventCheckGimmick` · `PRIVATESTATE` · `CTimeCheckGimmick` |
| [FallGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FallGimmick.cpp) | `CFallGimmick::~CFallGimmick` · `CFallGimmick::Run` · `CFallGimmick::Draw` |
| [FallGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FallGimmick.hpp) | `CFallGimmickMove` · `CModuleManager` · `CFallGimmick` |
| [FallRubbleGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FallRubbleGimmick.cpp) | `CFallRubbleGimmick::~CFallRubbleGimmick` · `CFallRubbleGimmick::Run` · `CFallRubbleGimmick::Draw` |
| [FallRubbleGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FallRubbleGimmick.hpp) | `CFallRubbleGimmickMove` · `CModuleManager` · `CFallRubbleGimmick` |
| [FallRubbleGimmickManager.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FallRubbleGimmickManager.cpp) | `CFallRubbleGimmickManager::~CFallRubbleGimmickManager` · `CFallRubbleGimmickManager::Run` · `CFallRubbleGimmickManager::OnReceiveEvent` |
| [FallRubbleGimmickManager.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FallRubbleGimmickManager.hpp) | `CPlayerCharacter` · `CFallRubbleGimmickManager` · `TYPE` |
| [FenceGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FenceGimmick.cpp) | `CFenceGimmick::~CFenceGimmick` · `CFenceGimmick::PostMove` · `CFenceGimmick::OnCatchAttack` |
| [FenceGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FenceGimmick.hpp) | `CFenceGimmick` · `STATE` |
| [FenceGimmickManager.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FenceGimmickManager.cpp) | `CFenceGimmickManager::Initialize` · `CFenceGimmickManager::Terminate` · `CFenceGimmickManager::IntrudeObservation` |
| [FenceGimmickManager.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/FenceGimmickManager.hpp) | `CFenceGimmickManager` · `ATTACKERINFO` |
| [GSMachineGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GSMachineGimmick.cpp) | `CGSMachineGimmick::~CGSMachineGimmick` · `CGSMachineGimmick::MessageProc` · `CGSMachineGimmick::PostMove` |
| [GSMachineGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GSMachineGimmick.hpp) | `CGSMachineGimmickMove` · `CGimmickMotion` · `CBodyHitData` |
| [GateGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GateGimmick.cpp) | `CGateGimmick::~CGateGimmick` · `CGateGimmick::Run` · `CGateGimmick::OnReceiveEvent` |
| [GateGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GateGimmick.hpp) | `CModel` · `CGateGimmick` · `EFFECT` |
| [GearGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GearGimmick.cpp) | `std::strcmp` · `CGearGimmick::~CGearGimmick` · `CGearGimmick::Draw` |
| [GearGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GearGimmick.hpp) | `CGearGimmick` · `SUBINFO` · `SUBID` |
| [GeneratorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GeneratorGimmick.cpp) | `CEnemySettingGimmick::~CEnemySettingGimmick` · `CEnemySettingGimmick::Query` · `CEnemySettingGimmick::PreMove` |
| [GeneratorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GeneratorGimmick.hpp) | `CEnemySettingGimmick` · `MODE` · `CEnemyGeneratePointGimmick` |
| [GrassGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GrassGimmick.cpp) | `CGrassGimmick::~CGrassGimmick` · `CGrassGimmick::Draw` · `CGrassGimmick::GetFeatures` |
| [GrassGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GrassGimmick.hpp) | `CCuttingGimmickMove` · `CGrassGimmick` · `STATE` |
| [GuillotineGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GuillotineGimmick.cpp) | `CGuillotineGimmick::~CGuillotineGimmick` · `CGuillotineGimmick::Run` · `CGuillotineGimmick::Draw` |
| [GuillotineGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/GuillotineGimmick.hpp) | `CGuillotineGimmickMove` · `CModuleManager` · `CGuillotineGimmick` |
| [HatchGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/HatchGimmick.cpp) | `CHatchGimmick::~CHatchGimmick` · `CHatchGimmick::PreMove` · `CHatchGimmick::PostMove` |
| [HatchGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/HatchGimmick.hpp) | `CHatchGimmick` · `STATE` |
| [ItemGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ItemGimmick.cpp) | `CItemGimmick::~CItemGimmick` · `CItemGimmick::Draw` · `CItemGimmick::GetPosition` |
| [ItemGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ItemGimmick.hpp) | `CModuleManager` · `CItemGimmick` · `STATE` |
| [LaserGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/LaserGimmick.cpp) | `CLaserGimmickModel::~CLaserGimmickModel` · `CLaserGimmickModel::Draw` · `Math::Vec3_Length` |
| [LaserGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/LaserGimmick.hpp) | `CLaserGimmickModel` · `TYPE` · `CLaserGimmick` |
| [MadCarGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MadCarGimmick.cpp) | `CCarHeadLight::~CCarHeadLight` · `CCarHeadLight::Init` · `CCarHeadLight::Term` |
| [MadCarGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MadCarGimmick.hpp) | `CMadCarGimmickMove` · `CMadCarGimmick` · `CCarHeadLight` |
| [MadCarGimmickManager.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MadCarGimmickManager.cpp) | `CMadCarGimmickManager::GetPathLength` · `std::strcmp` · `CMadCarGimmickManager::IsPathDirection` |
| [MadCarGimmickManager.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MadCarGimmickManager.hpp) | `CMadCarGimmickManager` · `STATE` · `SUBID` |
| [MapEffectGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MapEffectGimmick.cpp) | `CMapEffectLightGimmick::~CMapEffectLightGimmick` · `CMapEffectLightGimmick::Draw` · `CMapEffectLightGimmick::PostMove` |
| [MapEffectGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MapEffectGimmick.hpp) | `CMapEffectLightGimmick` · `CMapEffectGimmick` · `EFFECTINFO` |
| [MapModelCtrlGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MapModelCtrlGimmick.cpp) | `CMapModelCtrlGimmick::~CMapModelCtrlGimmick` · `CMapModelCtrlGimmick::Draw` · `CMapModelCtrlGimmick::OnReceiveEvent` |
| [MapModelCtrlGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MapModelCtrlGimmick.hpp) | `CMapModelCtrlGimmick` |
| [MineGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MineGimmick.cpp) | `CMineGimmick::~CMineGimmick` · `CMineGimmick::PostMove` · `CMineGimmick::OnReceiveEvent` |
| [MineGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/MineGimmick.hpp) | `CMineGimmick` · `STATE` |
| [NormalDoorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/NormalDoorGimmick.cpp) | `CNormalDoorGimmick::~CNormalDoorGimmick` · `CNormalDoorGimmick::PreMove` · `CNormalDoorGimmick::OnReceiveEvent` |
| [NormalDoorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/NormalDoorGimmick.hpp) | `CGimmickMotion` · `CNormalDoorGimmick` · `STATE` |
| [PillarGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PillarGimmick.cpp) | `CPillarGimmick::~CPillarGimmick` · `CPillarGimmick::PreMove` · `CPillarGimmick::PostMove` |
| [PillarGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PillarGimmick.hpp) | `CPillarGimmickMove` · `CPillarGimmick` · `SHKSTEP` |
| [PipeGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PipeGimmick.cpp) | `CPipeGimmick::~CPipeGimmick` · `CPipeGimmick::GetPosition` · `CPipeGimmick::GetFeatures` |
| [PipeGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PipeGimmick.hpp) | `CPipeGimmick` · `STATE` · `SUBID` |
| [PistonGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PistonGimmick.cpp) | `CPistonGimmick::~CPistonGimmick` · `CPistonGimmick::PreMove` · `CPistonGimmick::PostMove` |
| [PistonGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PistonGimmick.hpp) | `CPistonGimmick` · `SUBINFO` · `SUBID` |
| [PropellerGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PropellerGimmick.cpp) | `CPropellerGimmick::~CPropellerGimmick` · `CPropellerGimmick::PostMove` · `CGimmickManager::IsPlayStarted` |
| [PropellerGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PropellerGimmick.hpp) | `CPropellerGimmick` · `SUBINFO` · `SUBID` |
| [PushingGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PushingGimmick.cpp) | `CPushingGimmick::~CPushingGimmick` · `CPushingGimmick::GetPosition` · `CPushingGimmick::PreMove` |
| [PushingGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/PushingGimmick.hpp) | `CPushingGimmickMove` · `CBodyHitData` · `CPushingGimmick` |
| [RideFlagGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideFlagGimmick.cpp) | `CRideFlagGimmick::Initialize` · `CRideStage::GetShadowFlag` · `CRideFlagGimmick::~CRideFlagGimmick` |
| [RideFlagGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideFlagGimmick.hpp) | `CRideFlagGimmick` · `FLAGTYPE` |
| [RideGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideGimmick.cpp) | `CRideGimmick::~CRideGimmick` · `CRideGimmick::Draw` · `CRideGimmick::PostMove` |
| [RideGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideGimmick.hpp) | `CRideGimmickMove` · `CModuleManager` · `CRideGimmick` |
| [RideMineGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideMineGimmick.cpp) | `CRideStage::GetShadowFlag` · `CRideMineGimmick::~CRideMineGimmick` · `CRideMineGimmick::PostMove` |
| [RideMineGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideMineGimmick.hpp) | `CRideMineGimmick` |
| [RideRockGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideRockGimmick.cpp) | `CRideStage::GetShadowFlag` · `CRideRockGimmick::~CRideRockGimmick` · `CRideRockGimmick::PostMove` |
| [RideRockGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideRockGimmick.hpp) | `CRideRockGimmick` |
| [RideShutterGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideShutterGimmick.cpp) | `CRideShutterGimmick::~CRideShutterGimmick` · `CRideShutterGimmick::PostMove` · `CRideShutterGimmick::OnReceiveEvent` |
| [RideShutterGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RideShutterGimmick.hpp) | `CGimmickMotion` · `CRideShutterGimmick` |
| [RollingRockGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RollingRockGimmick.cpp) | `CRollingRockGimmick::~CRollingRockGimmick` · `CRollingRockGimmick::Draw` · `CRollingRockGimmick::PostMove` |
| [RollingRockGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/RollingRockGimmick.hpp) | `CRollingRockGimmickMove` · `CModuleManager` · `CRollingRockGimmick` |
| [SeesawGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SeesawGimmick.cpp) | `CSeesawGimmick::~CSeesawGimmick` · `CSeesawGimmick::PreMove` · `CSeesawGimmick::PostMove` |
| [SeesawGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SeesawGimmick.hpp) | `CSeesawGimmickMove` · `CSeesawGimmick` |
| [SpaceShipGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SpaceShipGimmick.cpp) | `CSpaceShipGimmick::~CSpaceShipGimmick` · `CSpaceShipGimmick::GetPosition` · `CSpaceShipGimmick::Query` |
| [SpaceShipGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SpaceShipGimmick.hpp) | `CSpaceShipGimmick` · `SMOKEDATA` · `STATUS` |
| [StopperGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/StopperGimmick.cpp) | `CStopperGimmick::~CStopperGimmick` · `CStopperGimmick::setBodyHitDataState` · `CStopperGimmick::isNearRaphRockGimmick` |
| [StopperGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/StopperGimmick.hpp) | `CBodyHitData` · `CStopperGimmick` |
| [SwitchGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SwitchGimmick.cpp) | `CSwitchGimmick::~CSwitchGimmick` · `CSwitchGimmick::onSwitchChange` |
| [SwitchGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SwitchGimmick.hpp) | `CSwitchGimmick` · `SWITCHTYPE` · `SWITCHSTATE` |
| [SystemGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SystemGimmick.cpp) | `CAndSwitchGimmick::~CAndSwitchGimmick` · `CAndSwitchGimmick::PostMove` · `CAndSwitchGimmick::checkSwitch` |
| [SystemGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/SystemGimmick.hpp) | `CAndSwitchGimmick` · `PRIVATESTATE` · `CGroupGimmick` |
| [ThrowingGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ThrowingGimmick.cpp) | `CThrowingGimmick::~CThrowingGimmick` · `CThrowingGimmick::MessageProc` · `CThrowingGimmick::Draw` |
| [ThrowingGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/ThrowingGimmick.hpp) | `CThrowingGimmickMove` · `CModuleManager` · `CBodyHitData` |
| [TransferFloorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/TransferFloorGimmick.cpp) | `CTransferFloorGimmick::~CTransferFloorGimmick` |
| [TransferFloorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/TransferFloorGimmick.hpp) | `CTransferFloorGimmickMove` · `CRotateTransferFloorGimmickMove` · `CTransferFloorGimmick` |
| [UniqueTransferFloorGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/UniqueTransferFloorGimmick.cpp) | `CUniqueTransferFloorGimmickModel::SetModel` · `CUniqueTransferFloorGimmickModel::GetModelClump` · `CUniqueTransferFloorGimmick::~CUniqueTransferFloorGimmick` |
| [UniqueTransferFloorGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/UniqueTransferFloorGimmick.hpp) | `CTransferFloorGimmickMove` · `CUniqueTransferFloorGimmickModel` · `TYPE` |
| [UtromGimmick.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/UtromGimmick.cpp) | `CUtromGimmick::~CUtromGimmick` · `CBodyHitManager::CheckHit` · `CUtromGimmick::OnCatch` |
| [UtromGimmick.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/ConcreteGimmick/UtromGimmick.hpp) | `CUtromGimmickMove` · `CModuleManager` · `CBodyHitData` |
