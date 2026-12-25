# Prop movement and trajectories

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/carry-system.md)

`src/Game/Component/Gimmick/MoveStrategy`

## Responsibility

Movement strategies isolate motion such as falling, riding a path, rolling or being thrown. Visual and collision transforms need to advance together.

## Where to start

Find the strategy selected by the concrete gimmick. Compare its initial position, update rule and stop condition with the owner transform.

## What to check

Test the first and final frame of a movement, a collision in transit and a reset. For a carried object observe release direction and landing height.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [ApproachingTrailerGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/ApproachingTrailerGimmickMove.cpp) | `CApproachingTrailerGimmickMove::UpdateRotation` · `CApproachingTrailerHeadGimmickMove::OnMove` · `CApproachingTrailerHeadGimmickMove::GetRotation` |
| [ApproachingTrailerGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/ApproachingTrailerGimmickMove.hpp) | `CApproachingTrailerGimmickMove` · `CApproachingTrailerHeadGimmickMove` |
| [CrumbleFloorGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/CrumbleFloorGimmickMove.cpp) | `CCrumbleFloorGimmickMove::~CCrumbleFloorGimmickMove` · `CCrumbleFloorGimmickMove::OnMove` · `CCrumbleFloorGimmickMove::Wait` |
| [CrumbleFloorGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/CrumbleFloorGimmickMove.hpp) | `CCrumbleFloorGimmickMove` · `STEP` |
| [CrystalGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/CrystalGimmickMove.cpp) | `CCrystalGimmickMove::~CCrystalGimmickMove` · `CCrystalGimmickMove::OnMove` · `CCrystalGimmickMove::SpasmMove` |
| [CrystalGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/CrystalGimmickMove.hpp) | `CCrystalGimmickMove` · `MOVETYPE` |
| [CuttingGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/CuttingGimmickMove.cpp) | `CCuttingGimmickMove::~CCuttingGimmickMove` · `CCuttingGimmickMove::OnMove` |
| [CuttingGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/CuttingGimmickMove.hpp) | `CCuttingGimmickMove` |
| [FallGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/FallGimmickMove.cpp) | `CFallGimmickMove::~CFallGimmickMove` · `CFallGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [FallGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/FallGimmickMove.hpp) | `CFallGimmickMove` |
| [FallRubbleGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/FallRubbleGimmickMove.cpp) | `CFallRubbleGimmickMove::~CFallRubbleGimmickMove` · `CFallRubbleGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [FallRubbleGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/FallRubbleGimmickMove.hpp) | `CFallRubbleGimmickMove` |
| [FenceGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/FenceGimmickMove.cpp) | `CFenceGimmickMove::~CFenceGimmickMove` · `CFenceGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [FenceGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/FenceGimmickMove.hpp) | `CFenceGimmickMove` |
| [GSMachineGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/GSMachineGimmickMove.cpp) | `CGSMachineGimmickMove::CGSMachineGimmickMove` · `CGSMachineGimmickMove::~CGSMachineGimmickMove` · `CGSMachineGimmickMove::UpdatePathTime` |
| [GSMachineGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/GSMachineGimmickMove.hpp) | `CGSMachineGimmickMove` |
| [GuillotineGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/GuillotineGimmickMove.cpp) | `CGuillotineGimmickMove::~CGuillotineGimmickMove` · `CGuillotineGimmickMove::OnMove` · `CGuillotineGimmickMove::InitFulcrumMatrix` |
| [GuillotineGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/GuillotineGimmickMove.hpp) | `CGuillotineGimmickMove` · `INITPARAM` · `PENDULUMSTATE` |
| [HatchGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/HatchGimmickMove.cpp) | `CHatchGimmickMove::~CHatchGimmickMove` · `CHatchGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [HatchGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/HatchGimmickMove.hpp) | `CHatchGimmickMove` |
| [MadCarGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/MadCarGimmickMove.cpp) | `CMadCarGimmickMove::~CMadCarGimmickMove` · `CMadCarGimmickMove::UpdatePathTime` · `CMadCarGimmickMove::UpdateRotation` |
| [MadCarGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/MadCarGimmickMove.hpp) | `CMadCarGimmickMove` |
| [NormalGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/NormalGimmickMove.cpp) | `CNormalGimmickMove::~CNormalGimmickMove` · `CNormalGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [NormalGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/NormalGimmickMove.hpp) | `CNormalGimmickMove` |
| [PathMoveGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/PathMoveGimmickMove.cpp) | `CPathMoveGimmickMove::OnMove` · `CPathMoveGimmickMove::SetPathTimeRate` · `CPathMoveGimmickMove::UpdatePathTime` |
| [PathMoveGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/PathMoveGimmickMove.hpp) | `CPathMoveGimmickMove` |
| [PillarGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/PillarGimmickMove.cpp) | `CPillarGimmickMove::~CPillarGimmickMove` · `CPillarGimmickMove::OnMove` |
| [PillarGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/PillarGimmickMove.hpp) | `CPillarGimmickMove` |
| [PushingGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/PushingGimmickMove.cpp) | `CPushingGimmickMove::~CPushingGimmickMove` · `CPushingGimmickMove::OnMove` · `CWorldMap::CheckCollisionMoveSphere` |
| [PushingGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/PushingGimmickMove.hpp) | `CPlayerCharacter` · `CPushingGimmickMove` · `PUSHSTATE` |
| [RideFlagGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideFlagGimmickMove.cpp) | `CRideFlagGimmickMove::~CRideFlagGimmickMove` · `CRideFlagGimmickMove::OnMove` |
| [RideFlagGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideFlagGimmickMove.hpp) | `CRideFlagGimmickMove` |
| [RideGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideGimmickMove.cpp) | `CRideGimmickMove::~CRideGimmickMove` · `CRideGimmickMove::OnMove` |
| [RideGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideGimmickMove.hpp) | `CRideGimmickMove` |
| [RideMineGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideMineGimmickMove.cpp) | `CRideMineGimmickMove::~CRideMineGimmickMove` · `CRideMineGimmickMove::OnMove` |
| [RideMineGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideMineGimmickMove.hpp) | `CRideMineGimmickMove` |
| [RideRockGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideRockGimmickMove.cpp) | `CRideRockGimmickMove::~CRideRockGimmickMove` · `CRideRockGimmickMove::OnMove` |
| [RideRockGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RideRockGimmickMove.hpp) | `CRideRockGimmickMove` |
| [RollingRockGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RollingRockGimmickMove.cpp) | `CRollingRockGimmickMove::~CRollingRockGimmickMove` · `CRollingRockGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [RollingRockGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/RollingRockGimmickMove.hpp) | `CRollingRockGimmickMove` |
| [SeesawGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/SeesawGimmickMove.cpp) | `CSeesawGimmickMove::~CSeesawGimmickMove` · `CSeesawGimmickMove::OnMove` · `CSeesawGimmickMove::GetTheta` |
| [SeesawGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/SeesawGimmickMove.hpp) | `CSeesawGimmickMove` |
| [ThrowingGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/ThrowingGimmickMove.cpp) | `CThrowingGimmickMove::~CThrowingGimmickMove` · `CThrowingGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [ThrowingGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/ThrowingGimmickMove.hpp) | `CThrowingGimmickMove` |
| [TransferFloorGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/TransferFloorGimmickMove.cpp) | `CTransferFloorGimmickMove::~CTransferFloorGimmickMove` · `CTransferFloorGimmickMove::OnMove` · `CTransferFloorGimmickMove::StartTransfer` |
| [TransferFloorGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/TransferFloorGimmickMove.hpp) | `CTransferFloorGimmickMove` · `PHASE` · `PASSINGWAY` |
| [UtromGimmickMove.cpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/UtromGimmickMove.cpp) | `CUtromGimmickMove::~CUtromGimmickMove` · `CUtromGimmickMove::OnMove` · `CWorldMap::CheckCollisionSphereMove` |
| [UtromGimmickMove.hpp](../../../../../../../../../../../src/Game/Component/Gimmick/MoveStrategy/UtromGimmickMove.hpp) | `CUtromGimmickMove` |
