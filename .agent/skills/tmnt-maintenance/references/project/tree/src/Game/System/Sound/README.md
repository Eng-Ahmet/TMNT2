# Game sound and voice selection

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/System/Sound`

## Responsibility

GameSound, SeGroupID and VoiceManager choose sounds for gameplay events. Platform and common sound services manage the associated buffers and playback.

## Where to start

Identify the event, actor, voice group and playback request. Check the presence of the relevant bank before investigating mixer or device behavior.

## What to check

Trigger the same event with two actors and with optional streams absent. Verify independent volume controls and normal exit.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Sound)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [GameSound.cpp](../../../../../../../../../../src/Game/System/Sound/GameSound.cpp) | `std::strcmp` · `CGameSound::IsIDPlaying` · `CGameSound::Initialize` |
| [GameSound.hpp](../../../../../../../../../../src/Game/System/Sound/GameSound.hpp) | `CPlayer` · `CEffect` · `CGimmick` |
| [GameSound.inl](../../../../../../../../../../src/Game/System/Sound/GameSound.inl) | 1,244 bytes |
| [MessageManager.cpp](../../../../../../../../../../src/Game/System/Sound/MessageManager.cpp) | `CMessageContainer::~CMessageContainer` · `CMessageContainer::Period` · `CMessageContainer::Draw` |
| [MessageManager.hpp](../../../../../../../../../../src/Game/System/Sound/MessageManager.hpp) | `CMessageManager` |
| [SeGroupID.cpp](../../../../../../../../../../src/Game/System/Sound/SeGroupID.cpp) | 15,186 bytes |
| [SeGroupID.hpp](../../../../../../../../../../src/Game/System/Sound/SeGroupID.hpp) | `SEGROUPID` · `VALUE` |
| [Sound.cpp](../../../../../../../../../../src/Game/System/Sound/Sound.cpp) | 787 bytes |
| [Sound.hpp](../../../../../../../../../../src/Game/System/Sound/Sound.hpp) | 849 bytes |
| [SoundPreprocess.hpp](../../../../../../../../../../src/Game/System/Sound/SoundPreprocess.hpp) | 127 bytes |
| [VoiceManager.cpp](../../../../../../../../../../src/Game/System/Sound/VoiceManager.cpp) | `CVoiceChooseTool::GetExistCharacter` · `CVoiceChooseTool::GetVoiceID` · `CVoiceChooseTool::MakePlayerIdArrayMask` |
| [VoiceManager.hpp](../../../../../../../../../../src/Game/System/Sound/VoiceManager.hpp) | `CVoiceManager` |
