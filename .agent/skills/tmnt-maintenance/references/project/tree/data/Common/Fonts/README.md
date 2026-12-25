# Regional font metadata

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/regions.md)

`data/Common/Fonts`

## Responsibility

MainFont.met_na and MainFont.met_eu are separate metadata sources. Text layout depends on choosing the intended regional data with the correct glyph sheet.

## Where to start

Confirm the CMake region and inspect GameFont and font loading before adjusting glyph positions. Identify whether the fault is in the text, metrics or texture.

## What to check

Compare a short label, a long menu line and region-specific characters. Confirm that changing installer language has no effect on the game font selection.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../data/Common/Fonts)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [MainFont.met_eu](../../../../../../../../../data/Common/Fonts/MainFont.met_eu) | 5,771 bytes |
| [MainFont.met_na](../../../../../../../../../data/Common/Fonts/MainFont.met_na) | 4,585 bytes |
