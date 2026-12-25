# AFS archive lists

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/regions.md)

`scripts/afsview`

## Responsibility

The AFS tooling associates archive member positions with names from the intended regional list. Common, language and trial lists serve different inputs.

## Where to start

Find the archive and region first. Read afsview.py before using the batch wrappers. Resolve the member offset before examining its LPAC payload.

## What to check

Compare a known member against inventory.csv. Keep any extraction separate from the retail volume and check that later entries still have the expected names.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../scripts/afsview)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [afsview.py](../../../../../../../../scripts/afsview/afsview.py) | `afs_print` · `afs_align_int` · `afs_align_adjust` |
| [afsview_eall.bat](../../../../../../../../scripts/afsview/afsview_eall.bat) | 122 bytes |
| [afsview_make_elist.bat](../../../../../../../../scripts/afsview/afsview_make_elist.bat) | 318 bytes |
| [fname_na_common.txt](../../../../../../../../scripts/afsview/fname_na_common.txt) | 7,713 bytes |
| [fname_na_language.txt](../../../../../../../../scripts/afsview/fname_na_language.txt) | 21 bytes |
| [trial_fname_common.txt](../../../../../../../../scripts/afsview/trial_fname_common.txt) | 742 bytes |
| [trial_fname_language.txt](../../../../../../../../scripts/afsview/trial_fname_language.txt) | 21 bytes |
| [trial_make_dat.bat](../../../../../../../../scripts/afsview/trial_make_dat.bat) | 3,045 bytes |
