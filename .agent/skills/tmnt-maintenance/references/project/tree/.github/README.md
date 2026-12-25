# Repository automation

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/github-setup.md)

`.github`

## Responsibility

The repository separates automated Windows checks from local packaging. The workflow consumes source files, scripts and explicitly available build inputs.

## Where to start

Inspect the event filters and job conditions in workflows/windows-release.yml before changing packaging. Identify which step builds and which step publishes.

## What to check

Review the conditions for branches, pull requests and tags separately. Keep documentation checks independent of private game files and signing credentials.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../.github)

## Inside this directory

- [Windows build and release jobs](workflows/README.md) · `workflows`
