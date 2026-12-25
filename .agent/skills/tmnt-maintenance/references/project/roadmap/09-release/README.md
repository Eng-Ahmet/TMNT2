# Compatibility, packaging and future release

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [scripts/installer](../../tree/scripts/installer/README.md) · [.github/workflows](../../tree/.github/workflows/README.md)

## Starting point

A local preview, a public build and a signed installer represent separate states. The public version can lag behind a locally tested executable.

## Proposed change

Prepare clean-install and upgrade fixtures with multilingual paths, different displays, missing optional videos and old settings. Check the code bundle, runtime image manifest, shortcut, installed game and updater together.

## Trial

Measure actual display bounds, minimize and restore, controllers and launch through the shortcut. Verify the expected publisher identity on each executable intended for distribution. Keep credentials and user data outside artifacts.

## Evidence for completion

Record build and file hashes, the machines tested and unresolved issues. The v1.0.6 build is unsigned. Track publisher signing separately and verify the identity on the installer, launcher and game before describing a future build as signed.
