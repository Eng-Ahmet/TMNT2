# Platform boundary

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/game-architecture.md)

`src/System`

## Responsibility

Common code defines shared device interfaces and process services. Windows and browser backends provide their own entry points, filesystems, graphics, controllers and saves.

## Where to start

Identify the compiled target from CMake, then move from the common interface to the selected backend. Verify that a problem occurs on that target before changing shared code.

## What to check

Check initialization order, normal exit and a failing resource request. Where a shared interface changes, build or check both consumers.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../src/System)

## Inside this directory

- [Shared runtime services](Common/README.md) · `Common`
- [Windows startup, display and controllers](PC/README.md) · `PC`
- [WebAssembly runtime](Web/README.md) · `Web`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [pch.cpp](../../../../../../../../src/System/pch.cpp) | 18 bytes |
| [pch.hpp](../../../../../../../../src/System/pch.hpp) | 90 bytes |
