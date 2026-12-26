# Windows build and release jobs

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/github-setup.md)

`.github/workflows`

## Responsibility

The release workflow assembles a Windows build, runs checks and controls which artifacts can be attached to a release. Local previews have a separate lifecycle.

## Where to start

Follow windows-release.yml from checkout and dependency preparation through packaging, tests, digest generation and release conditions. Compare artifact names with pack-online.ps1.

## What to check

Check that a pull request cannot publish a release and that each expected file has a producer and consumer. Inspect signing requirements without printing secrets.

The tag job publishes Setup.exe, TMNT2-Update.zip and SHA256SUMS.txt. Confirm that GitHub marks the version as the latest stable release, that the installer file version matches the tag and that the downloaded files match the recorded hashes. The startup updater consumes the ZIP directly. Installed clients do not need to download Setup.exe again.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../.github/workflows)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [windows-release.yml](../../../../../../../../.github/workflows/windows-release.yml) | 5,655 bytes |
