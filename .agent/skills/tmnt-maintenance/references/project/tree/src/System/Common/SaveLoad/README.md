# Shared save abstractions

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/windows.md)

`src/System/Common/SaveLoad`

## Responsibility

SaveLoadData, SaveLoadFlow and SaveLoadFrame separate profile bytes, operation flow and the visible save or load sequence.

## Where to start

Start with the common contract. Compare the game-specific representation with the PC and web implementations before changing a return status.

## What to check

Exercise missing, valid and malformed input in isolated fixtures. Ensure the caller can distinguish a new profile from an unreadable existing file.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Common/SaveLoad)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SaveLoadData.cpp](../../../../../../../../../../src/System/Common/SaveLoad/SaveLoadData.cpp) | `CSaveLoadDataBase::~CSaveLoadDataBase` · `CSaveLoadDataBase::Initialize` · `CSaveLoadDataBase::Terminate` |
| [SaveLoadData.hpp](../../../../../../../../../../src/System/Common/SaveLoad/SaveLoadData.hpp) | `CSaveLoadDataBase` · `HEADER` |
| [SaveLoadFlow.cpp](../../../../../../../../../../src/System/Common/SaveLoad/SaveLoadFlow.cpp) | `CSaveLoadFlow::Create` · `CSaveLoadFlow::Destroy` · `CSaveLoadFlow::~CSaveLoadFlow` |
| [SaveLoadFlow.hpp](../../../../../../../../../../src/System/Common/SaveLoad/SaveLoadFlow.hpp) | `CSaveLoadDataBase` · `CSaveLoadFrameBase` · `CSaveLoadFlow` |
| [SaveLoadFrame.cpp](../../../../../../../../../../src/System/Common/SaveLoad/SaveLoadFrame.cpp) | `CSaveLoadFrameBase::~CSaveLoadFrameBase` · `CSaveLoadFrameBase::Start` · `CSaveLoadFrameBase::Stop` |
| [SaveLoadFrame.hpp](../../../../../../../../../../src/System/Common/SaveLoad/SaveLoadFrame.hpp) | `CSaveLoadFrameBase` · `PADBTN` · `MODE` |
