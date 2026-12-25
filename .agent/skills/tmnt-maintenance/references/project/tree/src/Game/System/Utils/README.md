# Game utility primitives

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/System/Utils`

## Responsibility

List, MathFunction and RenderWareUtils supply shared operations used throughout the game. Small changes can affect unrelated systems.

## Where to start

Find at least two callers of the exact helper. Check coordinate space, numeric units, ownership and any assumptions about empty lists or zero-length vectors.

## What to check

Cover the normal case and a boundary input. Exercise a second caller using different geometry or data to catch accidental behavior changes.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Utils)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [List.hpp](../../../../../../../../../../src/Game/System/Utils/List.hpp) | `CListNodeDefaultTag` · `CListNode` · `CList` |
| [MathFunction.cpp](../../../../../../../../../../src/Game/System/Utils/MathFunction.cpp) | 10,617 bytes |
| [MathFunction.hpp](../../../../../../../../../../src/Game/System/Utils/MathFunction.hpp) | `Math` · `LinearTweenRet` |
| [RenderWareUtils.cpp](../../../../../../../../../../src/Game/System/Utils/RenderWareUtils.cpp) | 934 bytes |
| [RenderWareUtils.hpp](../../../../../../../../../../src/Game/System/Utils/RenderWareUtils.hpp) | `RwUtil` |
