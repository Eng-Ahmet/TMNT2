# Inventory and cross references

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/skills/tmnt-maintenance/references/full-asset-inventory.md)

`remaster`

## Responsibility

inventory.csv identifies physical records. links.csv relates stages to packages. entities.json records rigs, animations and package associations. A reused asset can have several offsets.

## Where to start

Join by file and offset for a specific occurrence. For a fighter, start with the rig and package list. Use the content hash to identify repeated bytes across packages.

## What to check

Review errors.csv and unresolved mappings before using totals. Compare a sample against the source bytes and separate structural checks from visual review.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../remaster)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [entities.json](../../../../../../../remaster/entities.json) | 323,793 bytes |
| [errors.csv](../../../../../../../remaster/errors.csv) | 34 bytes |
| [inventory.csv](../../../../../../../remaster/inventory.csv) | 6,253,573 bytes |
| [links.csv](../../../../../../../remaster/links.csv) | 15,597 bytes |
| [session-1.txt](../../../../../../../remaster/session-1.txt) | 8,876 bytes |
