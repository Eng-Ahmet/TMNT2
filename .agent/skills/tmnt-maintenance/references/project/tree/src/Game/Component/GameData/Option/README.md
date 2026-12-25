# Display, input and sound preferences

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/windows.md)

`src/Game/Component/GameData/Option`

## Responsibility

The option classes describe game settings for display, play, keyboard, gamepad, touch and sound. Platform-specific keyboard data shares a common interface.

## Where to start

Inspect DisplayOptionData for screen preferences or the matching input option class for bindings. Compare the chosen settings with command-line and platform defaults.

## What to check

Change one setting, exit and restart. Test a clean configuration and an older one. Check that the local fullscreen override preserves unrelated settings.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/Game/Component/GameData/Option)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [DisplayOptionData.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/DisplayOptionData.cpp) | `CDisplayOptionData::CDisplayOptionData` · `CDisplayOptionData::~CDisplayOptionData` · `CDisplayOptionData::Initialize` |
| [DisplayOptionData.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/DisplayOptionData.hpp) | `CDisplayOptionData` · `VIDEOMODE` · `RAWDATA` |
| [GamepadOptionData.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/GamepadOptionData.cpp) | `CGamepadOptionData::CGamepadOptionData` · `CGamepadOptionData::~CGamepadOptionData` · `CGamepadOptionData::Initialize` |
| [GamepadOptionData.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/GamepadOptionData.hpp) | `CGamepadOptionData` · `RAWDATA` |
| [KeyboardOptionData.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/KeyboardOptionData.hpp) | `IKeyboardOptionData` · `RAWDATA` |
| [KeyboardOptionDataWeb.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/KeyboardOptionDataWeb.cpp) | `CKeyboardOptionDataWeb::CKeyboardOptionDataWeb` · `CKeyboardOptionDataWeb::~CKeyboardOptionDataWeb` · `CKeyboardOptionDataWeb::Initialize` |
| [KeyboardOptionDataWeb.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/KeyboardOptionDataWeb.hpp) | `CKeyboardOptionDataWeb` |
| [KeyboardOptionDataWin.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/KeyboardOptionDataWin.cpp) | `CKeyboardOptionDataWin::CKeyboardOptionDataWin` · `CKeyboardOptionDataWin::~CKeyboardOptionDataWin` · `CKeyboardOptionDataWin::Initialize` |
| [KeyboardOptionDataWin.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/KeyboardOptionDataWin.hpp) | `CKeyboardOptionDataWin` |
| [OptionTypes.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/OptionTypes.hpp) | `OPTIONTYPES` · `VOLUMETYPE` · `BTNFUNC` |
| [PlayOptionData.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/PlayOptionData.cpp) | `CPlayOptionData::CPlayOptionData` · `CPlayOptionData::~CPlayOptionData` · `CPlayOptionData::Initialize` |
| [PlayOptionData.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/PlayOptionData.hpp) | `CPlayOptionData` · `RAWDATA` |
| [SoundOptionData.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/SoundOptionData.cpp) | `CSoundOptionData::CSoundOptionData` · `CSoundOptionData::~CSoundOptionData` · `CSoundOptionData::Initialize` |
| [SoundOptionData.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/SoundOptionData.hpp) | `CSoundOptionData` · `RAWDATA` |
| [TouchOptionData.cpp](../../../../../../../../../../../src/Game/Component/GameData/Option/TouchOptionData.cpp) | `CTouchOptionData::CTouchOptionData` · `CTouchOptionData::~CTouchOptionData` · `CTouchOptionData::Initialize` |
| [TouchOptionData.hpp](../../../../../../../../../../../src/Game/Component/GameData/Option/TouchOptionData.hpp) | `CTouchOptionData` · `RAWDATA` |
