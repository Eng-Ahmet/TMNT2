# Repository entry points

[Handbook](../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../.agent/rules/project-overview.md)

`.`

## Responsibility

This checkout contains the game code, tools and source artwork. Local builds, retail archives, captures and editable exports occupy separate folders. The launcher combines the installed game data with the selected build.

## Where to start

Read AGENTS.md first. CMakeLists.txt selects the native or browser target. run_tmnt2.bat deploys the Windows executable. The LAN and remote play batch files start different network paths.

## What to check

Use Git status to separate source edits from ignored files. Identify the game directory, configuration and save before testing a build. Keep the retail executable intact.

<!-- DIRECTORY INDEX -->

[Source directory](../../../../../..)

## Inside this directory

- [Project instructions and evidence](.agent/README.md) · `.agent`
- [Repository automation](.github/README.md) · `.github`
- [Editable asset library](AssetWorkshop/README.md) · `AssetWorkshop`
- [Historical local baseline](Phase1/README.md) · `Phase1`
- [Historical visual audit](UltraAudit/README.md) · `UltraAudit`
- [Runtime image bundle](archives/README.md) · `archives`
- [Runtime artwork](assets/README.md) · `assets`
- [Built game outputs](bin/README.md) · `bin`
- [Generated files and isolated tests](build/README.md) · `build`
- [Platform and SDK selection](cmake/README.md) · `cmake`
- [Source art and auxiliary game data](data/README.md) · `data`
- [Public visuals and usage evidence](docs/README.md) · `docs`
- [Local game installation](game/README.md) · `game`
- [Two multiplayer programs](online/README.md) · `online`
- [Inventory and cross references](remaster/README.md) · `remaster`
- [Build and packaging entry points](scripts/README.md) · `scripts`
- [Runtime source tree](src/README.md) · `src`
- [Small regression programs](tests/README.md) · `tests`
- [Third-party dependencies](vendor/README.md) · `vendor`

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [.gitignore](../../../../../../.gitignore) | 491 bytes |
| [.ignore](../../../../../../.ignore) | 138 bytes |
| [AGENTS.md](../../../../../../AGENTS.md) | Project instructions |
| [CMakeLists.txt](../../../../../../CMakeLists.txt) | 4,384 bytes |
| [CMakePresets.json](../../../../../../CMakePresets.json) | 4,598 bytes |
| [README.md](../../../../../../README.md) | TMNT 2 · Battle Nexus — Expanded Edition |
| [run_tmnt2.bat](../../../../../../run_tmnt2.bat) | 4,155 bytes |
| [run_tmnt2_lan.bat](../../../../../../run_tmnt2_lan.bat) | 250 bytes |
| [run_tmnt2_online.bat](../../../../../../run_tmnt2_online.bat) | 138 bytes |
