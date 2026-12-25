# Windows startup, display and controllers

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/windows.md)

`src/System/PC`

## Responsibility

The PC runtime enters the game directory, selects settings, initializes the framework and dispatches the game. It also integrates local networking, display options and physical controllers.

## Where to start

Trace main.cpp, PCPaths, PCSetting, PCSystem and PCGraphicsDevice in order. Use DesktopDisplay for monitor selection and PCPhysicalController for hot-plug behavior.

## What to check

Open an isolated multilingual installation, reach the title, minimize and restore it. Compare client bounds with the chosen monitor and test a controller connected after launch.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../src/System/PC)

## Inside this directory

- [Windows resource access](File/README.md) · `File`
- [Save files on Windows](SaveLoad/README.md) · `SaveLoad`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [DesktopDisplay.hpp](../../../../../../../../../src/System/PC/DesktopDisplay.hpp) | `DesktopDisplay` · `Bounds` |
| [EditionArt.cpp](../../../../../../../../../src/System/PC/EditionArt.cpp) | `EditionArt::Portrait` · `EditionArt::Material` · `EditionArt::ApplyPackage` |
| [EditionArt.hpp](../../../../../../../../../src/System/PC/EditionArt.hpp) | `RwImage` · `EditionArt` |
| [EditionAssets.rc2](../../../../../../../../../src/System/PC/EditionAssets.rc2) | 1,175 bytes |
| [Game.manifest](../../../../../../../../../src/System/PC/Game.manifest) | 368 bytes |
| [LanLobby.inl](../../../../../../../../../src/System/PC/LanLobby.inl) | 9,977 bytes |
| [LanPanel.inl](../../../../../../../../../src/System/PC/LanPanel.inl) | 3,316 bytes |
| [LanStory.inl](../../../../../../../../../src/System/PC/LanStory.inl) | `Lan` · `File` |
| [PCClockDevice.cpp](../../../../../../../../../src/System/PC/PCClockDevice.cpp) | `CPCClockDevice::GetDateTime` |
| [PCClockDevice.hpp](../../../../../../../../../src/System/PC/PCClockDevice.hpp) | `CPCClockDevice` |
| [PCDebug.cpp](../../../../../../../../../src/System/PC/PCDebug.cpp) | `CPCDebug::Initialize` · `CPCDebug::Terminate` · `CPCDebug::Output` |
| [PCDebug.hpp](../../../../../../../../../src/System/PC/PCDebug.hpp) | `CPCDebug` |
| [PCError.cpp](../../../../../../../../../src/System/PC/PCError.cpp) | `CPCError::Show` · `CPCError::ShowNoRet` |
| [PCError.hpp](../../../../../../../../../src/System/PC/PCError.hpp) | `CPCError` |
| [PCFrameSkipController.cpp](../../../../../../../../../src/System/PC/PCFrameSkipController.cpp) | `CPCFrameSkipController::Sync` · `CPCFrameSkipController::SetEnable` · `CPCFrameSkipController::IsEnabled` |
| [PCFrameSkipController.hpp](../../../../../../../../../src/System/PC/PCFrameSkipController.hpp) | `CPCFrameSkipController` |
| [PCFrameTimer.cpp](../../../../../../../../../src/System/PC/PCFrameTimer.cpp) | `CPCFrameTimer::~CPCFrameTimer` · `CPCFrameTimer::Update` · `CPCFrameTimer::Sync` |
| [PCFrameTimer.hpp](../../../../../../../../../src/System/PC/PCFrameTimer.hpp) | `CPCGraphicsDevice` · `CPCFrameTimer` |
| [PCFramework.cpp](../../../../../../../../../src/System/PC/PCFramework.cpp) | `CPCFramework::Instance` · `CPCFramework::~CPCFramework` · `CPCFramework::Initialize` |
| [PCFramework.hpp](../../../../../../../../../src/System/PC/PCFramework.hpp) | `CPCSystem` · `CPCTimer` · `CPCGraphicsDevice` |
| [PCGraphicsDevice.cpp](../../../../../../../../../src/System/PC/PCGraphicsDevice.cpp) | `VIDEOMODE::SortCallback` · `VIDEOMODE::Eval` · `CPCGraphicsDevice::~CPCGraphicsDevice` |
| [PCGraphicsDevice.hpp](../../../../../../../../../src/System/PC/PCGraphicsDevice.hpp) | `CPCFrameTimer` · `CPCGraphicsDevice` · `VIDEOMODE` |
| [PCInputsDevice.cpp](../../../../../../../../../src/System/PC/PCInputsDevice.cpp) | `CPCInputsDevice::SyncVirtualController` · `CController::Max` · `CPCInputsDevice::Sync` |
| [PCInputsDevice.hpp](../../../../../../../../../src/System/PC/PCInputsDevice.hpp) | `CPCInputsDevice` |
| [PCLan.cpp](../../../../../../../../../src/System/PC/PCLan.cpp) | `TrainingQA::Enabled` |
| [PCLan.hpp](../../../../../../../../../src/System/PC/PCLan.hpp) | `CSaveLoadDataBase` · `Lan` · `LobbyView` |
| [PCMemory.cpp](../../../../../../../../../src/System/PC/PCMemory.cpp) | `CPCMemoryDefault::CPCMemoryDefault` · `CPCMemoryDefault::~CPCMemoryDefault` · `CPCMemoryDefault::RepAlloc` |
| [PCMemory.hpp](../../../../../../../../../src/System/PC/PCMemory.hpp) | `CPCMemoryDefault` · `CPCMemory` · `CPCMemoryPool` |
| [PCMovie.cpp](../../../../../../../../../src/System/PC/PCMovie.cpp) | `CPCMovie::~CPCMovie` · `CPCMovie::Update` · `CPCMovie::Draw` |
| [PCMovie.hpp](../../../../../../../../../src/System/PC/PCMovie.hpp) | `CPCMovie` |
| [PCOnline.cpp](../../../../../../../../../src/System/PC/PCOnline.cpp) | `Lan::Start` · `CConfigure::CheckArg` |
| [PCOnline.hpp](../../../../../../../../../src/System/PC/PCOnline.hpp) | `RemotePlay` |
| [PCPad.hpp](../../../../../../../../../src/System/PC/PCPad.hpp) | `PCPad` · `Kind` · `Sample` |
| [PCPaths.hpp](../../../../../../../../../src/System/PC/PCPaths.hpp) | `PCPaths` |
| [PCPhysicalController.cpp](../../../../../../../../../src/System/PC/PCPhysicalController.cpp) | `CPCKeyboardController::~CPCKeyboardController` · `CPCKeyboardController::Close` · `CPCKeyboardController::Update` |
| [PCPhysicalController.hpp](../../../../../../../../../src/System/PC/PCPhysicalController.hpp) | `CPCPhysicalController` |
| [PCPhysicalControllerKey.hpp](../../../../../../../../../src/System/PC/PCPhysicalControllerKey.hpp) | 8,543 bytes |
| [PCSetting.cpp](../../../../../../../../../src/System/PC/PCSetting.cpp) | `CPCSetting::Initialize` · `CPCSetting::Terminate` · `CPCSetting::Load` |
| [PCSetting.hpp](../../../../../../../../../src/System/PC/PCSetting.hpp) | `CPCSetting` |
| [PCSoundDevice.cpp](../../../../../../../../../src/System/PC/PCSoundDevice.cpp) | `CPCSoundDevice::~CPCSoundDevice` · `CPCSoundDevice::Initialize` · `CPCSoundDevice::Terminate` |
| [PCSoundDevice.hpp](../../../../../../../../../src/System/PC/PCSoundDevice.hpp) | `CPCSoundDevice` |
| [PCSpecific.cpp](../../../../../../../../../src/System/PC/PCSpecific.cpp) | `CPCSpecific::GetKeyboradPort` · `CPCSpecific::MapDigital` · `CPCSpecific::MapDigitalFixed` |
| [PCSpecific.hpp](../../../../../../../../../src/System/PC/PCSpecific.hpp) | `CPCSpecific` |
| [PCSystem.cpp](../../../../../../../../../src/System/PC/PCSystem.cpp) | `Lan::Active` · `CPCSystem::Instance` · `CPCSystem::~CPCSystem` |
| [PCSystem.hpp](../../../../../../../../../src/System/PC/PCSystem.hpp) | `CPCFramework` · `CPCSystem` |
| [PCTimer.cpp](../../../../../../../../../src/System/PC/PCTimer.cpp) | `CGetTimeFunctorOS::CGetTimeFunctorOS` · `CGetTimeFunctorOS::~CGetTimeFunctorOS` · `CGetTimeFunctorOS::operator` |
| [PCTimer.hpp](../../../../../../../../../src/System/PC/PCTimer.hpp) | `CPCTimer` · `IGetTimeFunctor` · `CGetTimeFunctorOS` |
| [PCTypedefs.hpp](../../../../../../../../../src/System/PC/PCTypedefs.hpp) | `PC` · `VIDEOMODE` |
| [SceneCapture.inl](../../../../../../../../../src/System/PC/SceneCapture.inl) | 15,109 bytes |
| [SharpPass.inl](../../../../../../../../../src/System/PC/SharpPass.inl) | `SharpPass` · `Vertex` |
| [edition.rgba](../../../../../../../../../src/System/PC/edition.rgba) | 65,536 bytes |
| [expanded.ico](../../../../../../../../../src/System/PC/expanded.ico) | 110,155 bytes |
| [main.cpp](../../../../../../../../../src/System/PC/main.cpp) | `PCPaths::EnterGameDirectory` |
| [resources.hpp](../../../../../../../../../src/System/PC/resources.hpp) | 409 bytes |
| [tmnt2.ico](../../../../../../../../../src/System/PC/tmnt2.ico) | 2,238 bytes |
| [tmnt2.rc](../../../../../../../../../src/System/PC/tmnt2.rc) | 852 bytes |
