# Installer, launcher and upgrading

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/github-setup.md)

`scripts/installer`

## Responsibility

OnlineSetup handles internet installation. GameSetup covers the portable package. Play starts the installed game. The shared helpers validate files and create shortcuts.

## Where to start

For a download issue inspect the expected asset and hash before extraction. For an installed game issue follow Upgrade, SetupFiles, SetupShortcut and the launcher to the final executable.

## What to check

Test an empty destination and a supported older install. Confirm that saves survive, failed changes roll back and a multilingual shortcut opens the right executable. Check signing independently.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/installer)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Cover.jpg](../../../../../../../../scripts/installer/Cover.jpg) | 110,961 bytes |
| [EditionBrand.cs](../../../../../../../../scripts/installer/EditionBrand.cs) | `EditionBrand` |
| [GameSetup.cs](../../../../../../../../scripts/installer/GameSetup.cs) | `GameSetup` |
| [OnlineSetup.cs](../../../../../../../../scripts/installer/OnlineSetup.cs) | `OnlineSetup` · `Attachment` · `Release` |
| [Play.cs](../../../../../../../../scripts/installer/Play.cs) | `Play` |
| [Setup.ico](../../../../../../../../scripts/installer/Setup.ico) | 118,111 bytes |
| [Setup.manifest](../../../../../../../../scripts/installer/Setup.manifest) | 457 bytes |
| [SetupFiles.cs](../../../../../../../../scripts/installer/SetupFiles.cs) | `SetupFiles` |
| [SetupImages.cs](../../../../../../../../scripts/installer/SetupImages.cs) | `SetupImages` |
| [SetupShortcut.cs](../../../../../../../../scripts/installer/SetupShortcut.cs) | `for` · `SetupShortcut` · `ShellLink` |
| [Upgrade.cs](../../../../../../../../scripts/installer/Upgrade.cs) | `OnlineSetup` |
| [base.sha256](../../../../../../../../scripts/installer/base.sha256) | 529 bytes |
| [build-launcher.ps1](../../../../../../../../scripts/installer/build-launcher.ps1) | 408 bytes |
| [signing.ps1](../../../../../../../../scripts/installer/signing.ps1) | `Initialize-EditionSigning` · `Set-EditionSignature` |
