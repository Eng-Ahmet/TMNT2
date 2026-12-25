# LPAC chunk inspection

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/skills/tmnt-maintenance/references/remaster-asset-mapping.md)

`scripts/lpacview`

## Responsibility

lpacview.py defines chunk identifiers used by the remaster inventory. Each LPAC groups resources such as texture dictionaries, clumps, motions or map data.

## Where to start

Start with a verified package copy. Inspect the chunk type, name, size and alignment. Cross-reference the same package and rig in the inventory.

## What to check

Compare the reported end of each chunk with the next boundary. Inspect a model and a texture from the same package before drawing conclusions about dependencies.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/lpacview)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [lpacview.py](../../../../../../../../scripts/lpacview/lpacview.py) | `line` · `lpac_print` · `lpac_str_isfloat` |
| [lpacview_eall.bat](../../../../../../../../scripts/lpacview/lpacview_eall.bat) | 123 bytes |
| [lpacview_mlpac.bat](../../../../../../../../scripts/lpacview/lpacview_mlpac.bat) | 124 bytes |
