# Asset audits and generated reports

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/skills/tmnt-maintenance/references/remaster-progress.md)

`scripts/remaster`

## Responsibility

audit.py indexes files and embedded content. Other tools build sprite sheets, derive roster data and convert replay evidence into reports.

## Where to start

Read the output paths before running a generator. Preserve manual notes in the progress report. Match the roster revision to the Training source before comparing pick numbers.

## What to check

Compare counts by record type, inspect errors.csv and sample any changed source hashes. A completed extraction does not establish that the image looks correct in play.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/remaster)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [audit.py](../../../../../../../../scripts/remaster/audit.py) | `load` · `write` · `category` |
| [build-sprites.cjs](../../../../../../../../scripts/remaster/build-sprites.cjs) | 6,283 bytes |
| [items-gallery.cjs](../../../../../../../../scripts/remaster/items-gallery.cjs) | 3,586 bytes |
| [qhd-check.cmd](../../../../../../../../scripts/remaster/qhd-check.cmd) | 469 bytes |
| [qhd-check.ps1](../../../../../../../../scripts/remaster/qhd-check.ps1) | 2,598 bytes |
| [review.py](../../../../../../../../scripts/remaster/review.py) | `read` · `report` |
| [roster-reports.py](../../../../../../../../scripts/remaster/roster-reports.py) | `save` |
| [roster.py](../../../../../../../../scripts/remaster/roster.py) | `table` · `read` · `attack_frames` |
| [strike-report.py](../../../../../../../../scripts/remaster/strike-report.py) | 5,375 bytes |
