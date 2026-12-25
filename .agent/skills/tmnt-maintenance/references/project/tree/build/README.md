# Generated files and isolated tests

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/windows.md)

`build`

## Responsibility

This ignored area holds CMake caches, network build outputs, packaging workspaces, replay workers and test installs. Names reflect local runs and may differ on another PC.

## Where to start

Locate a CMakeCache.txt with the correct source and toolchain. Inspect a package manifest to identify which executable a preview actually embeds. Treat old captures as historical evidence.

## What to check

Use fresh output names for packaging and isolated tests. Compare log timestamps with the run start. Preserve existing archives and test evidence.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md)
