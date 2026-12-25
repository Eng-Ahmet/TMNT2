# Shared input, rendering and transition helpers

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/windows.md)

`src/Game/System/Misc`

## Responsibility

PadStream, PadConnectCheck, Gamepad and TouchController support input and replay. Other helpers manage fades, loading, render state and UV animation.

## Where to start

For a control issue trace pad connection and replay input separately. For a visual defect check whether a state pushed before a draw is restored afterward.

## What to check

Disconnect and reconnect during a menu transition. For a rendering change inspect the next unrelated draw after the effect ends.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Misc)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [ControllerMisc.cpp](../../../../../../../../../../src/Game/System/Misc/ControllerMisc.cpp) | `IGamepad::GetDigitalTrigger` |
| [ControllerMisc.hpp](../../../../../../../../../../src/Game/System/Misc/ControllerMisc.hpp) | 350 bytes |
| [DebugShape.cpp](../../../../../../../../../../src/Game/System/Misc/DebugShape.cpp) | `CDebugShapeContainer::~CDebugShapeContainer` · `CDebugShapeContainer::Run` · `CDebugShapeContainer::FrameBegin` |
| [DebugShape.hpp](../../../../../../../../../../src/Game/System/Misc/DebugShape.hpp) | `CDebugShape` |
| [Gamepad.cpp](../../../../../../../../../../src/Game/System/Misc/Gamepad.cpp) | `IGamepad::CheckFunction` · `IGamepad::ClearAllButtonFunction` · `IGamepad::AppendButtonFunction` |
| [Gamepad.hpp](../../../../../../../../../../src/Game/System/Misc/Gamepad.hpp) | `IGamepad` · `FUNCTION` · `VIBRATIONTYPE` |
| [LoadingDisplay.cpp](../../../../../../../../../../src/Game/System/Misc/LoadingDisplay.cpp) | `CLoadingDisplay::Instance` · `CLoadingDisplay::Initialize` · `CLoadingDisplay::Terminate` |
| [LoadingDisplay.hpp](../../../../../../../../../../src/Game/System/Misc/LoadingDisplay.hpp) | `CLoadingDisplay` · `MODE` · `STATE` |
| [PadConnectCheck.cpp](../../../../../../../../../../src/Game/System/Misc/PadConnectCheck.cpp) | `CPadConnectCheckProcess::Instance` · `CPadConnectCheckProcess::Initialize` · `CPadConnectCheckProcess::Terminate` |
| [PadConnectCheck.hpp](../../../../../../../../../../src/Game/System/Misc/PadConnectCheck.hpp) | `CMessageWindow` · `CPadConnectCheckProcess` · `MESSAGE` |
| [PadStream.cpp](../../../../../../../../../../src/Game/System/Misc/PadStream.cpp) | `CPadFileStream::~CPadFileStream` · `CPadFileStream::GetInput` · `CPadFileStream::SetPacked` |
| [PadStream.hpp](../../../../../../../../../../src/Game/System/Misc/PadStream.hpp) | `CPadStream` · `MODE` · `CPadFileStream` |
| [RenderStateManager.cpp](../../../../../../../../../../src/Game/System/Misc/RenderStateManager.cpp) | `CDrawModelBlock::Push` · `CDrawModelBlock::Pop` · `CDrawIm2DBlock::Push` |
| [RenderStateManager.hpp](../../../../../../../../../../src/Game/System/Misc/RenderStateManager.hpp) | `CRenderStateManager` · `BLOCK` |
| [RenderStateStack.cpp](../../../../../../../../../../src/Game/System/Misc/RenderStateStack.cpp) | `CRenderStateStack::~CRenderStateStack` · `CRenderStateStack::Push` · `CRenderStateStack::set` |
| [RenderStateStack.hpp](../../../../../../../../../../src/Game/System/Misc/RenderStateStack.hpp) | `CRenderStateStack` |
| [ScreenFade.cpp](../../../../../../../../../../src/Game/System/Misc/ScreenFade.cpp) | `CScreenFadeController::Color4B_Lerp` · `CScreenFadeController::~CScreenFadeController` · `CScreenFadeController::Period` |
| [ScreenFade.hpp](../../../../../../../../../../src/Game/System/Misc/ScreenFade.hpp) | `CScreenFade` · `CScreenFadeController` · `CScreenFadeProcess` |
| [SoftwareReset.cpp](../../../../../../../../../../src/Game/System/Misc/SoftwareReset.cpp) | `CSoftwareResetProcess::Instance` · `CSoftwareResetProcess::Initialize` · `CSoftwareResetProcess::Terminate` |
| [SoftwareReset.hpp](../../../../../../../../../../src/Game/System/Misc/SoftwareReset.hpp) | `CSoftwareResetProcess` · `MODE` · `MESSAGE` |
| [Timeout.cpp](../../../../../../../../../../src/Game/System/Misc/Timeout.cpp) | `CTimerObj::~CTimerObj` · `CTimerObj::Update` · `CTimerObj::SetTime` |
| [Timeout.hpp](../../../../../../../../../../src/Game/System/Misc/Timeout.hpp) | `CTimeoutProcess` · `MESSAGE` · `TYPE` |
| [TouchController.cpp](../../../../../../../../../../src/Game/System/Misc/TouchController.cpp) | `CSpriteEx::CSpriteEx` · `CSpriteEx::~CSpriteEx` · `CSpriteEx::Move` |
| [TouchController.hpp](../../../../../../../../../../src/Game/System/Misc/TouchController.hpp) | `CTouchController` · `CSpriteEx` · `TOUCH` |
| [UVAnim.cpp](../../../../../../../../../../src/Game/System/Misc/UVAnim.cpp) | `CUVAnimManager::AddAnimatedMaterialToList` · `CUVAnimManager::AtomicForAllMaterials` · `CUVAnimManager::ClumpForAllMaterials` |
| [UVAnim.hpp](../../../../../../../../../../src/Game/System/Misc/UVAnim.hpp) | `CUVAnim` |
