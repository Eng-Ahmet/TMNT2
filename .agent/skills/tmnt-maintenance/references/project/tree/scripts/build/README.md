# Trial and web build wrappers

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/web.md)

`scripts/build`

## Responsibility

The batch files wrap trial asset preparation and browser build configurations. Each depends on external tool and directory choices.

## Where to start

Read build-trial-assets.bat for the required source lists and destinations. Check build-web-multi.bat against the current CMake presets and Emscripten environment.

## What to check

Inspect the destination before building. Use separate evidence for a successful compile, availability of game archives and actual loading in a browser.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/build)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [build-trial-assets.bat](../../../../../../../../scripts/build/build-trial-assets.bat) | 1,378 bytes |
| [build-web-multi.bat](../../../../../../../../scripts/build/build-web-multi.bat) | 2,439 bytes |
