# Gameplay components

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/Component`

## Responsibility

Characters, enemies, effects, stage objects, gauges and persistent game data have separate responsibilities. Their runtime connections meet in GameMain.

## Where to start

For a gameplay event, identify the originating actor and its state, the affected object and the manager updating each. Trace the visible response last.

## What to check

Compare a clean stage start, an event in progress and a restart. Confirm that a transient object cannot change permanent progress by accident.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../src/Game/Component)

## Inside this directory

- [Combat and environmental effects](Effect/README.md) · `Effect`
- [Enemy actors and observers](Enemy/README.md) · `Enemy`
- [Game state and results](GameData/README.md) · `GameData`
- [Stage orchestration and Training](GameMain/README.md) · `GameMain`
- [During-play HUD](Gauge/README.md) · `Gauge`
- [Interactive world objects](Gimmick/README.md) · `Gimmick`
- [Shared dialogs and message windows](Menu/README.md) · `Menu`
- [Reusable character attachments](Module/README.md) · `Module`
- [Playable actors and state transitions](Player/README.md) · `Player`
- [Projectile identity and lifetime](Shot/README.md) · `Shot`
