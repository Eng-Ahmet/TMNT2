# Scheduling and timer adapters

[Handbook](../../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../../.agent/rules/game-architecture.md)

`src/System/Common/Sound/Os`

## Responsibility

The Win and Web subdirectories implement platform-specific loading, worker and timer responsibilities for the shared sound layer.

## Where to start

Use the selected platform to choose the adapter. Follow a queued load from submission through callback completion and shutdown.

## What to check

Repeat a request immediately after a scene change. Confirm the prior task no longer references released sound data.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../../src/System/Common/Sound/Os)

## Inside this directory

- [Browser sound scheduling](Web/README.md) · `Web`
- [Windows sound scheduling](Win/README.md) · `Win`
