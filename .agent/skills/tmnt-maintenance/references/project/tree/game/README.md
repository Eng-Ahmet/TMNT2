# Local game installation

[Handbook](../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../.agent/rules/portable.md)

`game`

## Responsibility

This ignored directory holds the required data volumes, settings, game executable and personal progress. It may be absent from a source-only checkout.

## Where to start

Use scripts/installer/base.sha256 to identify expected data. The modified executable is TMNT2_HD.exe. Keep TMNT2_original.exe and original archives unchanged. Solo progress lives in tmntsave.dat and the LAN checkpoint in coop/tmntlan.dat.

## What to check

Compare installed data hashes before diagnosing a version mismatch. Preserve both profiles. Use a disposable installation for a new-save test.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md)
