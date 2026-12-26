# Windows build and release jobs

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/github-setup.md)

`.github/workflows`

## Responsibility

The release workflow assembles a Windows build, runs checks and controls which artifacts can be attached to a release. Local previews have a separate lifecycle.

## Where to start

Follow windows-release.yml from checkout and dependency preparation through packaging, tests, digest generation and release conditions. Compare artifact names with pack-online.ps1.

## What to check

Check that a pull request cannot publish a release and that each expected file has a producer and consumer. Inspect signing requirements without printing secrets.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../.github/workflows)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [windows-release.yml](../../../../../../../../.github/workflows/windows-release.yml) | 5,655 bytes |
