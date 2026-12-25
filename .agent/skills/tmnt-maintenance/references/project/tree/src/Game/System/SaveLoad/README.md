# Game profile format and flow

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/BOSS_UNLOCK_SYSTEM.md)

`src/Game/System/SaveLoad`

## Responsibility

The TMNT-specific save layer converts game progress into save data. The common flow and platform implementations coordinate validation, storage and user feedback.

## Where to start

Trace SaveLoadTMNT2, SaveLoadData and SaveLoadFlow before changing serialized fields. Check how records translate into unlock conditions.

## What to check

Compare a disposable legacy save, a newly saved profile and an interrupted operation. Confirm progress, options and awards round-trip without changing unrelated fields.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/SaveLoad)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SaveLoad.cpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoad.cpp) | `CSaveLoadSystem::~CSaveLoadSystem` · `CSaveLoadSystem::Start` · `CSaveLoadSystem::Stop` |
| [SaveLoad.hpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoad.hpp) | `CSaveLoad` · `TYPE` |
| [SaveLoadData.cpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadData.cpp) | `CSaveLoadData::CSaveLoadData` · `CSaveLoadData::~CSaveLoadData` · `CSaveLoadData::Initialize` |
| [SaveLoadData.hpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadData.hpp) | `CSaveLoadData` |
| [SaveLoadFlow.hpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadFlow.hpp) | 66 bytes |
| [SaveLoadFrame.cpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadFrame.cpp) | `CGameData::Attribute` · `CSaveLoadFrame::~CSaveLoadFrame` · `CSaveLoadFrame::Start` |
| [SaveLoadFrame.hpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadFrame.hpp) | `CMessageWindow` · `CSaveLoadFrame` |
| [SaveLoadTMNT2.cpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadTMNT2.cpp) | `TMNT2_SAVE_DATA::IsValid` |
| [SaveLoadTMNT2.hpp](../../../../../../../../../../src/Game/System/SaveLoad/SaveLoadTMNT2.hpp) | `TMNT2_SAVE_DATA` |
