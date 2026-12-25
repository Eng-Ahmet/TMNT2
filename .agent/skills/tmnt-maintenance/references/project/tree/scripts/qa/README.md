# Automated scenario checks

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/windows.md)

`scripts/qa`

## Responsibility

The QA scripts exercise separate paths for installation, updates, local networks, streaming, Training entities and individual actions. Several need disposable game copies.

## Where to start

Use clean-install.ps1 for the real download and shortcut path, legacy.ps1 for upgrades and updates.ps1 for update fixtures. Use entity-sweep.mjs and strikes.mjs only with prepared replay folders.

## What to check

Record which scenario ran and whether it used fixtures or a real session. Check new logs and screenshots instead of reusing a previous result directory.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/qa)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [clean-install.ps1](../../../../../../../../scripts/qa/clean-install.ps1) | 4,138 bytes |
| [edition.cjs](../../../../../../../../scripts/qa/edition.cjs) | 3,021 bytes |
| [entity-sweep.mjs](../../../../../../../../scripts/qa/entity-sweep.mjs) | 2,405 bytes |
| [installer.ps1](../../../../../../../../scripts/qa/installer.ps1) | `Invoke-SetupCheck` |
| [lan.mjs](../../../../../../../../scripts/qa/lan.mjs) | 5,617 bytes |
| [legacy.ps1](../../../../../../../../scripts/qa/legacy.ps1) | `Write-TestEntry` · `Test-Import` · `Test-Upgrade` |
| [online.mjs](../../../../../../../../scripts/qa/online.mjs) | 3,032 bytes |
| [roster-textures.ps1](../../../../../../../../scripts/qa/roster-textures.ps1) | 1,005 bytes |
| [setup-ui.ps1](../../../../../../../../scripts/qa/setup-ui.ps1) | 4,901 bytes |
| [strikes.mjs](../../../../../../../../scripts/qa/strikes.mjs) | 2,222 bytes |
| [updates.ps1](../../../../../../../../scripts/qa/updates.ps1) | `Read-ReleaseInfo` · `Save-ReleaseAsset` · `Assert-ActiveVersion` |
