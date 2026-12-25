# Edition texture detail and LPAC curves

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/visual-style.md)

`assets/materials/edition`

## Responsibility

The five rendered sheets each hold four material regions. The edition.lut table applies bounded color changes to selected original packages at load time.

## Where to start

Trace a package from the local Changes.csv through EditionArt::ApplyPackage. Match the exact content length and SHA-256 before applying any RGB curve to a palette or a direct image.

## What to check

Run the local package comparison after exporting. Check both an exact-sized and a sector-padded load. Verify that native mode skips the adjustments.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../assets/materials/edition)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [allies.png](../../../../../../../../../assets/materials/edition/allies.png) | 1254 × 1254 px |
| [edition.lut](../../../../../../../../../assets/materials/edition/edition.lut) | 65,264 bytes |
| [guard.png](../../../../../../../../../assets/materials/edition/guard.png) | 1254 × 1254 px |
| [nature.png](../../../../../../../../../assets/materials/edition/nature.png) | 1254 × 1254 px |
| [surfaces.png](../../../../../../../../../assets/materials/edition/surfaces.png) | 1254 × 1254 px |
| [turtles.png](../../../../../../../../../assets/materials/edition/turtles.png) | 1254 × 1254 px |
