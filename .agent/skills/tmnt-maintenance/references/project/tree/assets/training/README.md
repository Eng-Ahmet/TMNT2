# Training selection atlases

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/asset-workshop.md)

`assets/training`

## Responsibility

maps.png holds 68 arena previews in eight columns of 384 by 216 pixels. roster.png covers picks 12 through 86 in ten columns of 384 by 448 pixels.

## Where to start

For a roster pick subtract 12 before computing the row and column. TrainingArtwork clears opaque black connected to each tile edge during loading. Shadow costumes use values as low as 1, so preserve those pixels. For a venue use its position in TrainingMaps.hpp. Tournament script IDs share the Battle Nexus geometry.

## What to check

Inspect the first cell, last cell and first cell of each new row. Confirm the selected actor or course in a live session after a sheet change.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../assets/training)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [maps.png](../../../../../../../../assets/training/maps.png) | 3072 × 1944 px |
| [roster.png](../../../../../../../../assets/training/roster.png) | 3840 × 3584 px |
