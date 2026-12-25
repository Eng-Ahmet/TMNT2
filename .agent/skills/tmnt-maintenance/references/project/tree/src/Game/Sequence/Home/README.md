# Home screen and hub state

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/Sequence/Home`

## Responsibility

The home sequences combine 2D controls, a scene camera, characters and internal stage states. Entry state can depend on the previous screen.

## Where to start

Read HomeSequence and HomeStageSequence, then match the active state to HomeStageSeqState. Inspect HomeCamera for framing and Home2D for overlay placement.

## What to check

Enter from two different routes, open a submenu and return. Confirm camera and controls are restored before accepting the next command.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Home)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Home2D.cpp](../../../../../../../../../../src/Game/Sequence/Home/Home2D.cpp) | `CHomeSprite::CHomeSprite` · `CHomeSprite::~CHomeSprite` · `CHomeSprite::SetTextureAndVirtualSize` |
| [Home2D.hpp](../../../../../../../../../../src/Game/Sequence/Home/Home2D.hpp) | `CHomeCamera` · `CHome2D` |
| [HomeCamera.cpp](../../../../../../../../../../src/Game/Sequence/Home/HomeCamera.cpp) | `CHomeCamera::~CHomeCamera` · `CHomeCamera::Update` · `CHomeCamera::SetCamera` |
| [HomeCamera.hpp](../../../../../../../../../../src/Game/Sequence/Home/HomeCamera.hpp) | `CHomeCamera` · `MODE` · `CAMERA_POS_INFO` |
| [HomeCharacter.cpp](../../../../../../../../../../src/Game/Sequence/Home/HomeCharacter.cpp) | `CHomeCharacterManipulator::~CHomeCharacterManipulator` · `CHomeCharacterManipulator::Run` · `CHomeCharacter::Initialize` |
| [HomeCharacter.hpp](../../../../../../../../../../src/Game/Sequence/Home/HomeCharacter.hpp) | `CHomeCharacter` |
| [HomeSequence.cpp](../../../../../../../../../../src/Game/Sequence/Home/HomeSequence.cpp) | `CHomeSequence::Instance` · `CHomeSequence::~CHomeSequence` · `CHomeSequence::OnAttach` |
| [HomeSequence.hpp](../../../../../../../../../../src/Game/Sequence/Home/HomeSequence.hpp) | `CHomeSequence` |
| [HomeStageSeqState.cpp](../../../../../../../../../../src/Game/Sequence/Home/HomeStageSeqState.cpp) | `CHomeMessage::Instance` · `CHomeMessage::Period` · `CHomeMessage::GetPlayerID` |
| [HomeStageSeqState.hpp](../../../../../../../../../../src/Game/Sequence/Home/HomeStageSeqState.hpp) | `CLoadHomeStageSeqState` · `CPlayHomeStageSeqState` · `STEP` |
| [HomeStageSequence.cpp](../../../../../../../../../../src/Game/Sequence/Home/HomeStageSequence.cpp) | `CHomeStageSequence::Instance` · `CHomeStageSequence::~CHomeStageSequence` · `CHomeStageSequence::OnAttach` |
| [HomeStageSequence.hpp](../../../../../../../../../../src/Game/Sequence/Home/HomeStageSequence.hpp) | `CHomeCamera` · `CHomeStageSequence` |
| [HomeTypes.hpp](../../../../../../../../../../src/Game/Sequence/Home/HomeTypes.hpp) | `HOMETYPES` · `DOORKIND` · `DOORPOSITION` |
