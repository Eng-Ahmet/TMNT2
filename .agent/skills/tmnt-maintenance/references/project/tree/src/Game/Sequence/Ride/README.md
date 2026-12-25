# Vehicle courses and coin races

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/lan.md)

`src/Game/Sequence/Ride`

## Responsibility

RideStageSequence owns vehicle stages. CoinRace and CoinRaceHUD handle the competition objective and presentation. Vehicle characters and camera state differ from a normal combat arena.

## Where to start

Find the stage route before inspecting the score. Compare medal collection, HUD values and the end condition across seats. Keep each course ID aligned with its preview.

## What to check

Run a clean win and a shared top score. Confirm the race stays a collection challenge, the tie is reported consistently and both players reach the result screen.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Ride)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [CoinRace.hpp](../../../../../../../../../../src/Game/Sequence/Ride/CoinRace.hpp) | `CoinRace` · `Board` |
| [CoinRaceHUD.inl](../../../../../../../../../../src/Game/Sequence/Ride/CoinRaceHUD.inl) | `CoinRace` |
| [Ride2D.cpp](../../../../../../../../../../src/Game/Sequence/Ride/Ride2D.cpp) | `CRide2DMedalAnimation::~CRide2DMedalAnimation` · `CRide2DMedalAnimation::Period` · `CRide2DMedalAnimation::Draw` |
| [Ride2D.hpp](../../../../../../../../../../src/Game/Sequence/Ride/Ride2D.hpp) | `CRide2D` |
| [RideCamera.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideCamera.cpp) | `CRideCamera::~CRideCamera` · `CRideCamera::Update` · `std::strcmp` |
| [RideCamera.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideCamera.hpp) | `CRideCamera` |
| [RideCharacter.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideCharacter.cpp) | `CRideCharacter::New` · `CRideCharacter::Delete` · `CRideCharacter::~CRideCharacter` |
| [RideCharacter.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideCharacter.hpp) | `CRidePlayer` · `CRideCharacter` · `RIDERTYPE` |
| [RideCharacterTracer.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideCharacterTracer.cpp) | `CRideCharacterTracer::~CRideCharacterTracer` · `CRideCharacterTracer::GetDirection` · `CRideCharacterTracer::GetPosition` |
| [RideCharacterTracer.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideCharacterTracer.hpp) | `CRideCharacter` · `CRideCharacterTracer` |
| [RideGamePlayer.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideGamePlayer.cpp) | `CRideGamePlayer::~CRideGamePlayer` · `CRideGamePlayer::AddRef` · `CRideGamePlayer::Release` |
| [RideGamePlayer.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideGamePlayer.hpp) | `CRidePlayer` · `CRideGamePlayer` |
| [RideGamePlayerContainer.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideGamePlayerContainer.cpp) | `CRideGamePlayerContainer::~CRideGamePlayerContainer` · `CRideGamePlayerContainer::GamePlayer` · `CRideGamePlayerContainer::GetPlayerNum` |
| [RideGamePlayerContainer.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideGamePlayerContainer.hpp) | `CRideGamePlayer` · `CRideGamePlayerContainer` |
| [RidePlayer.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RidePlayer.cpp) | `CRidePlayer::New` · `CRidePlayer::Delete` · `CRidePlayer::~CRidePlayer` |
| [RidePlayer.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RidePlayer.hpp) | `CRideCharacter` · `CRidePlayer` |
| [RidePlayerStatus.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RidePlayerStatus.cpp) | `CRideStatus::ChangeMotion` · `CRideStatus::RideCharacter` · `CGroundCommon::OnAttach` |
| [RidePlayerStatus.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RidePlayerStatus.hpp) | `CRideCharacter` · `RidePlayerStatus` · `CRideStatus` |
| [RideStage.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideStage.cpp) | `CRideStageMessage::Period` · `CRideStage::GetTime` · `CRideStageContainer::OnLoaded` |
| [RideStage.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideStage.hpp) | `CHitCatchData` · `CHitAttackData` · `CRideStage` |
| [RideStageSeqState.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideStageSeqState.cpp) | `CLoadRideStageSeqState::LoadPlayers` · `CPlayRideStageSeqState::OnAttach` · `CPlayRideStageSeqState::OnDetach` |
| [RideStageSeqState.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideStageSeqState.hpp) | `CLoadRideStageSeqState` · `CRideCamera` · `CPlayRideStageSeqState` |
| [RideStageSequence.cpp](../../../../../../../../../../src/Game/Sequence/Ride/RideStageSequence.cpp) | `CRideStageSequence::Instance` · `CRideStageSequence::CRideStageSequence` · `CRideStageSequence::~CRideStageSequence` |
| [RideStageSequence.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideStageSequence.hpp) | `CRideStageSequence` |
| [RideTypes.hpp](../../../../../../../../../../src/Game/Sequence/Ride/RideTypes.hpp) | `RIDETYPES` · `SCOREKIND` |
