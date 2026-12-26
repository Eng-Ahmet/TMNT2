# Build and packaging entry points

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/portable.md)

`scripts`

## Responsibility

The root scripts prepare network programs, package portable or online builds and manage installed updates. Asset, QA and diagnostic tasks have narrower subdirectories.

## Where to start

Choose pack-online.ps1 for the internet installer, pack-full.ps1 for the local portable payload and pack-lan.ps1 for the network package. Inspect the input list before execution.

On a stable tag, pack-online.ps1 reads GITHUB_REF and compiles the tag into the Windows file version of Setup.exe. For example, v1.0.7 produces 1.0.7.0. This property identifies the installer. The launcher uses the latest stable GitHub release and the update ZIP digest to decide which game build to activate.

## What to check

Use a fresh output directory. Compare staged executables with their build outputs and ensure that private saves and workshop copies cannot enter an update.

After publication, test a new installation and an upgrade from the previous release in separate directories. Match all nine code files against the published ZIP. Check that the upgraded save is unchanged and that a second launch reuses the active release.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../scripts)

## Inside this directory

- [AFS archive lists](afsview/README.md) · `afsview`
- [Image recovery and workshop export](assets/README.md) · `assets`
- [Trial and web build wrappers](build/README.md) · `build`
- [Combat and inventory diagnostics](diagnostics/README.md) · `diagnostics`
- [Handbook maintenance](docs/README.md) · `docs`
- [Installer, launcher and upgrading](installer/README.md) · `installer`
- [LPAC chunk inspection](lpacview/README.md) · `lpacview`
- [Automated scenario checks](qa/README.md) · `qa`
- [Asset audits and generated reports](remaster/README.md) · `remaster`
- [Trial sound metadata](sdcut/README.md) · `sdcut`
- [Local web serving](web/README.md) · `web`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [build-online.ps1](../../../../../../../scripts/build-online.ps1) | 1,482 bytes |
| [lan.ps1](../../../../../../../scripts/lan.ps1) | `Get-ReleaseHash` · `Read-ReleaseInfo` · `Save-ReleaseAsset` |
| [pack-full.ps1](../../../../../../../scripts/pack-full.ps1) | 4,934 bytes |
| [pack-lan.ps1](../../../../../../../scripts/pack-lan.ps1) | 1,306 bytes |
| [pack-online.ps1](../../../../../../../scripts/pack-online.ps1) | 7,559 bytes |
