# Save files on Windows

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/lan.md)

`src/System/PC/SaveLoad`

## Responsibility

The Windows save manager handles the solo profile tmntsave.dat. Active LAN play has a separate story checkpoint path. Both depend on correct installation and working directories.

## Where to start

Trace the active mode in PCSaveLoadManager before following FileLoad or FileSave. For co-op check LanStory and the checkpoint state shown in the game.

## What to check

Use an isolated multilingual folder. Load and save a test profile, reopen it and confirm its content. Check that a co-op session leaves the solo profile unchanged.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/PC/SaveLoad)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [PCSaveLoad.cpp](../../../../../../../../../../src/System/PC/SaveLoad/PCSaveLoad.cpp) | `CPCSaveLoadBaseFlow::~CPCSaveLoadBaseFlow` · `CPCStartCheckFlow::CPCStartCheckFlow` · `CPCStartCheckFlow::~CPCStartCheckFlow` |
| [PCSaveLoad.hpp](../../../../../../../../../../src/System/PC/SaveLoad/PCSaveLoad.hpp) | `CPCSaveManager` · `CPCLoadManager` · `CPCQuestManager` |
| [PCSaveLoadFlow.cpp](../../../../../../../../../../src/System/PC/SaveLoad/PCSaveLoadFlow.cpp) | `CPCSaveLoadFlow::~CPCSaveLoadFlow` · `CPCSaveLoadFlow::Initialize` · `CPCSaveLoadFlow::Terminate` |
| [PCSaveLoadFlow.hpp](../../../../../../../../../../src/System/PC/SaveLoad/PCSaveLoadFlow.hpp) | `CPCSaveLoadBaseFlow` · `CPCSaveLoadFlow` |
| [PCSaveLoadManager.cpp](../../../../../../../../../../src/System/PC/SaveLoad/PCSaveLoadManager.cpp) | `CPCSaveLoadManager::Initialize` · `CPCSaveLoadManager::Terminate` · `CPCSaveLoadManager::SetMsg` |
| [PCSaveLoadManager.hpp](../../../../../../../../../../src/System/PC/SaveLoad/PCSaveLoadManager.hpp) | `CSaveLoadFrameBase` · `CSaveLoadDataBase` · `CPCSaveLoadManager` |
