# Runtime source tree

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/game-architecture.md)

`src`

## Responsibility

The game is split into platform services and game-specific logic. The build selects a platform backend while retaining common gameplay systems.

## Where to start

Start in the chosen platform main function. Follow framework startup into the game process list, then find the active sequence and its component managers.

## What to check

When a change crosses layers, check startup, entering a stage, returning to a menu and shutdown. Test platform-specific behavior on its own target.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../src)

## Inside this directory

- [Game registration and organization](Game/README.md) · `Game`
- [Platform boundary](System/README.md) · `System`
