# Asset identity and coverage

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [remaster](../../tree/remaster/README.md) · [scripts/assets](../../tree/scripts/assets/README.md)

## Starting point

The workshop maps images and models to archive byte ranges. Some names repeat in different dictionaries, and a single stage can contain several actors.

## Proposed change

Pick one player, one stage-owned fighter and one map. Record an immutable source tuple for each resource using archive, package, chunk type, set, offset and hash. Add dependency edges for the skeleton, materials, motion set and effects. Record any unknown join as unresolved.

## Trial

Start with the Leonardo and enemy002 folders and a stage containing the latter. Follow each model to its actual texture references, including shared effects. Check a second occurrence of a repeated image to demonstrate that edits can target one use.

## Evidence for completion

Each sampled record resolves back to the same bytes. An ambiguous reference is visible in the report. An edited copy leaves the input package and every unrelated occurrence unchanged.
