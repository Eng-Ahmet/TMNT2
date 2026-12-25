# Combat and inventory diagnostics

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-audit.md)

`scripts/diagnostics`

## Responsibility

These Python tools summarize character behavior and data available in the checkout. Their reports describe observed or parsed data at a specific time.

## Where to start

Use combat_report.py to locate the combat inputs. Compare inventory.py with the remaster audit before combining totals from different reports.

## What to check

Trace one reported attack back to its actor and timing data. For an inventory total, establish whether a row counts a file, an embedded occurrence or unique content.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/diagnostics)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [combat_report.py](../../../../../../../../scripts/diagnostics/combat_report.py) | `finish` · `seconds` |
| [inventory.py](../../../../../../../../scripts/diagnostics/inventory.py) | 2,739 bytes |
