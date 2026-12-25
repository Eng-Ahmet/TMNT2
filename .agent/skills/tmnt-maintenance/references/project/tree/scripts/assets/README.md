# Image recovery and workshop export

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/asset-workshop.md)

`scripts/assets`

## Responsibility

images.ps1 manages the runtime bundle. roster-sheet.ps1 and training-maps.ps1 prepare atlases. workshop.cjs and its helpers produce editable copies with an offline gallery.

## Where to start

Select the source by task. Recovery uses the runtime ZIP. The workshop uses audited archive ranges, archived PNGs and replay captures. Read the script parameters before choosing a destination.

## What to check

Run the workshop verifier on an untouched export. Compare one actor, a map and a repeated texture to their source records. Preserve edited exports before a fresh extraction.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/assets)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [branding.ps1](../../../../../../../../scripts/assets/branding.ps1) | `Export-EditionIcon` |
| [edition-studio.py](../../../../../../../../scripts/assets/edition-studio.py) | `rows` · `pixels` · `save` |
| [images.ps1](../../../../../../../../scripts/assets/images.ps1) | `Read-EntryHash` |
| [roster-sheet.ps1](../../../../../../../../scripts/assets/roster-sheet.ps1) | 2,665 bytes |
| [training-maps.ps1](../../../../../../../../scripts/assets/training-maps.ps1) | 2,762 bytes |
| [workshop-gallery.cjs](../../../../../../../../scripts/assets/workshop-gallery.cjs) | 10,049 bytes |
| [workshop-guides.cjs](../../../../../../../../scripts/assets/workshop-guides.cjs) | 14,034 bytes |
| [workshop-images.ps1](../../../../../../../../scripts/assets/workshop-images.ps1) | `Get-WorkshopOutput` |
| [workshop.cjs](../../../../../../../../scripts/assets/workshop.cjs) | 16,624 bytes |
