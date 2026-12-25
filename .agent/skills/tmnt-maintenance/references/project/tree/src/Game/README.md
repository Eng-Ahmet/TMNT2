# Game registration and organization

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/game-architecture.md)

`src/Game`

## Responsibility

ProcessList registers game flow. Sequence code controls transitions, components implement play and the game system layer provides shared services.

## Where to start

Start with the process associated with the visible screen. Trace its setup and exit, then inspect the specific component that owns the state or resource.

## What to check

Repeat the transition twice. Check that the second entry has fresh state and no leftover scene resources.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../src/Game)

## Inside this directory

- [Gameplay components](Component/README.md) · `Component`
- [Routing between scenes](Sequence/README.md) · `Sequence`
- [Game services](System/README.md) · `System`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [ProcessList.cpp](../../../../../../../../src/Game/ProcessList.cpp) | 8,279 bytes |
| [ProcessList.hpp](../../../../../../../../src/Game/ProcessList.hpp) | 1,624 bytes |
| [pch.cpp](../../../../../../../../src/Game/pch.cpp) | 18 bytes |
| [pch.hpp](../../../../../../../../src/Game/pch.hpp) | `_underlying_type_size` · `_underlying_type_uint` |
