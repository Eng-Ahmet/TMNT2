# Trial sound metadata

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/game-architecture.md)

`scripts/sdcut`

## Responsibility

The helper and trial tables describe sound bank and stream identifiers used by the trial preparation workflow.

## Where to start

Inspect the table names and expected paths in the batch wrapper. Match a missing sound ID to the bank table and the runtime loader before changing any resource.

## What to check

Keep the original banks intact. Confirm that an absent optional stream is handled separately from a missing required file.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/sdcut)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [sdcut.py](../../../../../../../../scripts/sdcut/sdcut.py) | `sd_print` · `sd_align_int` · `sd_align_adjust` |
| [trial_banktable_se.txt](../../../../../../../../scripts/sdcut/trial_banktable_se.txt) | 40 bytes |
| [trial_codetable_str.txt](../../../../../../../../scripts/sdcut/trial_codetable_str.txt) | 1,310 bytes |
| [trial_make_sd.bat](../../../../../../../../scripts/sdcut/trial_make_sd.bat) | 1,061 bytes |
