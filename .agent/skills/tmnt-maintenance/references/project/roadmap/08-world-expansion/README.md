# Connecting additional regions

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [src/Game/Sequence/Area](../../tree/src/Game/Sequence/Area/README.md) · [src/Game/System/DataLoader](../../tree/src/Game/System/DataLoader/README.md)

## Starting point

The proposal links New York, industrial areas, alien locations, temples and the Nexus. Repeated scenery and shared characters can create large dependency sets.

## Proposed change

Select a second region with a different environment and one return connection to the first. Declare entry points, required story flags, camera constraints and reusable materials. Record which resources are shared and which can unload.

## Trial

Traverse the connection repeatedly, vary the order of completed missions and restore an earlier checkpoint. Check collision at both ends, memory after each trip and whether world changes persist as intended.

## Evidence for completion

Repeated travel has bounded memory use, no dangling references and stable progress flags. New area content can be disabled without losing access to prior saves.
