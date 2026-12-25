# Save and load screen transitions

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/windows.md)

`src/Game/Sequence/SaveLoad`

## Responsibility

SaveLoadSequence presents a save or load operation and coordinates the next scene. The data format and platform filesystem live in separate layers.

## Where to start

Follow the caller into the sequence, the game save flow and the target platform manager. Identify whether the player cancelled, the data failed validation or disk access failed.

## What to check

In an isolated installation test missing data, a valid profile and an invalid copy. Check that the player receives an accurate result and can leave the screen.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/SaveLoad)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [SaveLoadSequence.cpp](../../../../../../../../../../src/Game/Sequence/SaveLoad/SaveLoadSequence.cpp) | `CSaveLoadSequence::~CSaveLoadSequence` · `CSaveLoadSequence::OnAttach` · `CSaveLoadSequence::OnDetach` |
| [SaveLoadSequence.hpp](../../../../../../../../../../src/Game/Sequence/SaveLoad/SaveLoadSequence.hpp) | `CSaveLoadSequence` · `PHASE` · `CSaveLoadAutoSequence` |
