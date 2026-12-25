# WebAssembly runtime

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/web.md)

`src/System/Web`

## Responsibility

The web target connects game code to browser graphics, input, memory, files and persistence. It has a separate main function and Emscripten export lists.

## Where to start

Inspect PlatformWeb.cmake, the generated page configuration and WebFramework. Separate a failed module load from an error reading the selected game folder.

## What to check

Test the local asset path and range-backed path independently. Confirm the correct region, canvas dimensions, input and persistence across a page reload.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../src/System/Web)

## Inside this directory

- [Web archive compatibility](Cri/README.md) · `Cri`
- [Browser filesystem adapters](File/README.md) · `File`
- [Browser launch page](Page/README.md) · `Page`
- [Profile persistence in the browser](SaveLoad/README.md) · `SaveLoad`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [WebClockDevice.cpp](../../../../../../../../../src/System/Web/WebClockDevice.cpp) | `CWebClockDevice::GetDateTime` |
| [WebClockDevice.hpp](../../../../../../../../../src/System/Web/WebClockDevice.hpp) | `CWebClockDevice` |
| [WebDebug.cpp](../../../../../../../../../src/System/Web/WebDebug.cpp) | `CWebDebug::Initialize` · `CWebDebug::Terminate` · `CWebDebug::Output` |
| [WebDebug.hpp](../../../../../../../../../src/System/Web/WebDebug.hpp) | `CWebDebug` |
| [WebError.cpp](../../../../../../../../../src/System/Web/WebError.cpp) | `CWebError::Show` · `CWebError::ShowNoRet` |
| [WebError.hpp](../../../../../../../../../src/System/Web/WebError.hpp) | `CWebError` |
| [WebFramework.cpp](../../../../../../../../../src/System/Web/WebFramework.cpp) | `CWebFramework::~CWebFramework` · `CWebFramework::Initialize` · `CFramework::Initialize` |
| [WebFramework.hpp](../../../../../../../../../src/System/Web/WebFramework.hpp) | `CWebSystem` · `CWebGraphicsDevice` · `CWebSoundDevice` |
| [WebGraphicsDevice.cpp](../../../../../../../../../src/System/Web/WebGraphicsDevice.cpp) | `CWebGraphicsDevice::CWebGraphicsDevice` · `CWebGraphicsDevice::~CWebGraphicsDevice` · `CWebGraphicsDevice::Initialize` |
| [WebGraphicsDevice.hpp](../../../../../../../../../src/System/Web/WebGraphicsDevice.hpp) | `CWebGraphicsDevice` |
| [WebInputsDevice.cpp](../../../../../../../../../src/System/Web/WebInputsDevice.cpp) | `CWebInputsDevice::SyncVirtualController` · `CController::Max` · `CWebInputsDevice::Sync` |
| [WebInputsDevice.hpp](../../../../../../../../../src/System/Web/WebInputsDevice.hpp) | `CWebInputsDevice` |
| [WebMemory.cpp](../../../../../../../../../src/System/Web/WebMemory.cpp) | `CWebMemoryDefault::~CWebMemoryDefault` · `CWebMemoryDefault::RepAlloc` · `CWebMemoryDefault::RepFree` |
| [WebMemory.hpp](../../../../../../../../../src/System/Web/WebMemory.hpp) | `CWebMemory` · `CWebMemoryDefault` · `CWebMemoryPool` |
| [WebMovie.cpp](../../../../../../../../../src/System/Web/WebMovie.cpp) | 0 bytes |
| [WebMovie.hpp](../../../../../../../../../src/System/Web/WebMovie.hpp) | 0 bytes |
| [WebMsgBox.cpp](../../../../../../../../../src/System/Web/WebMsgBox.cpp) | `CWebMsgBox::Invoke` |
| [WebMsgBox.hpp](../../../../../../../../../src/System/Web/WebMsgBox.hpp) | `CWebMsgBox` · `TYPE` · `ANSWER` |
| [WebPhysicalController.cpp](../../../../../../../../../src/System/Web/WebPhysicalController.cpp) | `CWebKeyboardController::SDLEventHandler` · `CWebKeyboardController::~CWebKeyboardController` · `CWebKeyboardController::Close` |
| [WebPhysicalController.hpp](../../../../../../../../../src/System/Web/WebPhysicalController.hpp) | `CWebPhysicalController` |
| [WebSoundDevice.cpp](../../../../../../../../../src/System/Web/WebSoundDevice.cpp) | `CWebSoundDevice::CWebSoundDevice` · `CWebSoundDevice::~CWebSoundDevice` · `CWebSoundDevice::Initialize` |
| [WebSoundDevice.hpp](../../../../../../../../../src/System/Web/WebSoundDevice.hpp) | `CWebSoundDevice` |
| [WebSpecific.cpp](../../../../../../../../../src/System/Web/WebSpecific.cpp) | `CWebSpecific::GetKeyboradPort` · `CWebSpecific::GetTouchPort` · `CWebSpecific::MapDigital` |
| [WebSpecific.hpp](../../../../../../../../../src/System/Web/WebSpecific.hpp) | `CWebSpecific` · `SYSTEMTIME` |
| [WebSystem.cpp](../../../../../../../../../src/System/Web/WebSystem.cpp) | `CWebSystem::PreInitializeGL4ES` · `CConfigure::CheckArgValue` · `CWebSystem::EmscriptenOnFullscreen` |
| [WebSystem.hpp](../../../../../../../../../src/System/Web/WebSystem.hpp) | `EmscriptenFullscreenChangeEvent` · `EmscriptenUiEvent` · `CWebFramework` |
| [WebTypedefs.hpp](../../../../../../../../../src/System/Web/WebTypedefs.hpp) | 74 bytes |
| [ems_asyncify_only.txt](../../../../../../../../../src/System/Web/ems_asyncify_only.txt) | 1,179 bytes |
| [ems_export_functions.txt](../../../../../../../../../src/System/Web/ems_export_functions.txt) | 170 bytes |
| [ems_export_runtime.txt](../../../../../../../../../src/System/Web/ems_export_runtime.txt) | 24 bytes |
| [ems_externs.js](../../../../../../../../../src/System/Web/ems_externs.js) | 556 bytes |
| [main.cpp](../../../../../../../../../src/System/Web/main.cpp) | 1,014 bytes |
