# Shared runtime services

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/windows.md)

`src/System/Common`

## Responsibility

Framework, device abstractions, memory pools, screen state and configuration form the cross-platform runtime. Several headers also provide controlled replay hooks.

## Where to start

Follow Framework to the active process dispatcher. Inspect Configure for switches and the relevant device interface for runtime state. Read QA switches in the matching header.

## What to check

Start once with ordinary settings and once in an isolated replay. Confirm ordinary play has no scripted input and that initialization precedes drawing.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../src/System/Common)

## Inside this directory

- [File queues, names and archive tables](File/README.md) · `File`
- [Sequence dispatch and messages](Process/README.md) · `Process`
- [Shared save abstractions](SaveLoad/README.md) · `SaveLoad`
- [Shared playback services](Sound/README.md) · `Sound`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Camera.cpp](../../../../../../../../../src/System/Common/Camera.cpp) | `CCamera::GetCamera` · `CCamera::CloneCamera` · `CCamera::FramebufferChanged` |
| [Camera.hpp](../../../../../../../../../src/System/Common/Camera.hpp) | `CCamera` |
| [ClockDevice.hpp](../../../../../../../../../src/System/Common/ClockDevice.hpp) | `CTimeObj` · `IClockDevice` |
| [Configure.cpp](../../../../../../../../../src/System/Common/Configure.cpp) | `CConfigure::InitArgs` · `CConfigure::CheckArg` · `CConfigure::CheckArgValue` |
| [Configure.hpp](../../../../../../../../../src/System/Common/Configure.hpp) | `CConfigure` |
| [ContinueQA.hpp](../../../../../../../../../src/System/Common/ContinueQA.hpp) | `ContinueQA` · `Drawn` · `Run` |
| [Controller.cpp](../../../../../../../../../src/System/Common/Controller.cpp) | `CController::Max` · `CController::Lock` · `CController::Unlock` |
| [Controller.hpp](../../../../../../../../../src/System/Common/Controller.hpp) | `CController` · `ANALOG` · `STICK` |
| [Debug.cpp](../../../../../../../../../src/System/Common/Debug.cpp) | `CDebug::Initialize` · `CDebug::Terminate` · `CDebug::StartRwDebug` |
| [Debug.hpp](../../../../../../../../../src/System/Common/Debug.hpp) | `_fname_ofs_evaluate` · `CDebug` |
| [EnemyQA.hpp](../../../../../../../../../src/System/Common/EnemyQA.hpp) | `EnemyQA` · `Stage` · `Run` |
| [EnemyStages.inc](../../../../../../../../../src/System/Common/EnemyStages.inc) | 810 bytes |
| [Font.cpp](../../../../../../../../../src/System/Common/Font.cpp) | `CStringParser::IsSeparator` · `CStringParser::IsNull` · `CStringParser::IsNewLine` |
| [Font.hpp](../../../../../../../../../src/System/Common/Font.hpp) | `CStringParser` · `CFont` · `CUnicodeFont` |
| [Framework.cpp](../../../../../../../../../src/System/Common/Framework.cpp) | `CFramework::GetConcreteInstance` · `CFramework::StartAndRun` · `CFramework::~CFramework` |
| [Framework.hpp](../../../../../../../../../src/System/Common/Framework.hpp) | `CMemory` · `CGraphicsDevice` · `CInputsDevice` |
| [GalleryQA.hpp](../../../../../../../../../src/System/Common/GalleryQA.hpp) | `GalleryQA` · `Run` |
| [GraphicsDevice.cpp](../../../../../../../../../src/System/Common/GraphicsDevice.cpp) | `CGraphicsDevice::~CGraphicsDevice` · `CGraphicsDevice::Initialize` · `CGraphicsDevice::Terminate` |
| [GraphicsDevice.hpp](../../../../../../../../../src/System/Common/GraphicsDevice.hpp) | `CGraphicsDevice` |
| [InputsDevice.cpp](../../../../../../../../../src/System/Common/InputsDevice.cpp) | `CInputsDevice::Instance` · `CInputsDevice::~CInputsDevice` · `CInputsDevice::Max` |
| [InputsDevice.hpp](../../../../../../../../../src/System/Common/InputsDevice.hpp) | `CInputsDevice` |
| [MemPool.cpp](../../../../../../../../../src/System/Common/MemPool.cpp) | `CMemPool::Align` · `CMemPool::GetBlockMaxCount` · `CMemPool::DetachAndDestroy` |
| [MemPool.hpp](../../../../../../../../../src/System/Common/MemPool.hpp) | `CMemPool` · `MEMBLK` · `STATE` |
| [Memory.cpp](../../../../../../../../../src/System/Common/Memory.cpp) | `CMemory::Instance` · `CMemory::malloc` · `CMemory::free` |
| [Memory.hpp](../../../../../../../../../src/System/Common/Memory.hpp) | `CMemory` |
| [MemoryStd.cpp](../../../../../../../../../src/System/Common/MemoryStd.cpp) | 1,573 bytes |
| [MemoryStd.hpp](../../../../../../../../../src/System/Common/MemoryStd.hpp) | 532 bytes |
| [Movie.cpp](../../../../../../../../../src/System/Common/Movie.cpp) | `CMovie::~CMovie` · `CMovie::IsEnded` · `CMovie::IsCreateSuccess` |
| [Movie.hpp](../../../../../../../../../src/System/Common/Movie.hpp) | `CMovie` |
| [RenderState.cpp](../../../../../../../../../src/System/Common/RenderState.cpp) | `CRenderState::Initialize` |
| [RenderState.hpp](../../../../../../../../../src/System/Common/RenderState.hpp) | `CRenderState` |
| [SceneQA.hpp](../../../../../../../../../src/System/Common/SceneQA.hpp) | `SceneQA` · `FaceRun` · `View` |
| [Screen.cpp](../../../../../../../../../src/System/Common/Screen.cpp) | `CScreen::AttachDevice` · `CScreen::DetachDevice` · `CScreen::DeviceChanged` |
| [Screen.hpp](../../../../../../../../../src/System/Common/Screen.hpp) | `CGraphicsDevice` · `CScreen` |
| [SoundDevice.cpp](../../../../../../../../../src/System/Common/SoundDevice.cpp) | `CSoundDevice::CSoundDevice` · `CSoundDevice::~CSoundDevice` · `CSoundDevice::GetFrameworkOptFlags` |
| [SoundDevice.hpp](../../../../../../../../../src/System/Common/SoundDevice.hpp) | `CSoundDevice` |
| [Sprite.cpp](../../../../../../../../../src/System/Common/Sprite.cpp) | `CSprite::SetDefaultVirtualScreen` · `CSprite::GetRealScreenPos` · `CSprite::PushRenderStates` |
| [Sprite.hpp](../../../../../../../../../src/System/Common/Sprite.hpp) | `CSprite` |
| [System2D.cpp](../../../../../../../../../src/System/Common/System2D.cpp) | `CSystem2D::Initialize` · `CSystem2D::Terminate` · `CSystem2D::BeginScene` |
| [System2D.hpp](../../../../../../../../../src/System/Common/System2D.hpp) | `CCamera` · `CSystem2D` |
| [SystemText.cpp](../../../../../../../../../src/System/Common/SystemText.cpp) | `CSystemText::Initialize` · `CSystemText::Terminate` · `CSystemText::Read` |
| [SystemText.hpp](../../../../../../../../../src/System/Common/SystemText.hpp) | `CSystemText` |
| [SystemTextID.hpp](../../../../../../../../../src/System/Common/SystemTextID.hpp) | `SYSTEXT` |
| [SystemTime.cpp](../../../../../../../../../src/System/Common/SystemTime.cpp) | `CTimeSpanObj::~CTimeSpanObj` · `CTimeSpanObj::Init` · `CTimeSpanObj::GetDays` |
| [SystemTime.hpp](../../../../../../../../../src/System/Common/SystemTime.hpp) | `CTimeSpanObj` · `CTimeObj` · `IClockDevice` |
| [TextData.cpp](../../../../../../../../../src/System/Common/TextData.cpp) | `CTextData::tostr` · `CTextData::strnlen` · `CTextData::strncpy` |
| [TextData.hpp](../../../../../../../../../src/System/Common/TextData.hpp) | `CTextData` · `HEADER` |
| [TrainingQA.hpp](../../../../../../../../../src/System/Common/TrainingQA.hpp) | `TrainingQA` · `StrikeSample` · `Run` |
| [Typedefs.hpp](../../../../../../../../../src/System/Common/Typedefs.hpp) | `TYPEDEF` · `CONFIG_TV` · `CONFIG_LANG` |
| [rweval.cpp](../../../../../../../../../src/System/Common/rweval.cpp) | `CConfigure::CheckArg` |
| [rweval.hpp](../../../../../../../../../src/System/Common/rweval.hpp) | 132 bytes |
