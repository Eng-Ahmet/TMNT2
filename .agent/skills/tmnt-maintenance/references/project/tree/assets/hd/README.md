# HD sprite replacements

[Handbook](../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../.agent/rules/items-hud.md)

`assets/hd`

## Responsibility

Each subdirectory names a texture dictionary. The same image name can occur in more than one set, so loading by basename alone can replace unrelated artwork.

## Where to start

Match the set and key in HDSprites.inc. Inspect the cache path for the matching decoded raster and check the package task that ships PNG and cache data together.

## What to check

Test one replaced sprite and an unrelated sprite that shares a similar name. Verify transparency against both dark and bright backgrounds.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../assets/hd)

## Inside this directory

- [Enemy health display](gg_e_guage/README.md) · `gg_e_guage`
- [Player meter layers](gg_guage/README.md) · `gg_guage`
- [Status icons and counters](gg_status/README.md) · `gg_status`
- [Pickup artwork](item/README.md) · `item`
