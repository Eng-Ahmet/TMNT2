# World Builder prototype

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [src/Game/System/Map](../../tree/src/Game/System/Map/README.md) · [src/Game/Component/Gimmick](../../tree/src/Game/Component/Gimmick/README.md)

## Starting point

The project can inspect many original map records. The proposed editor needs its own versioned scene representation and a tested route into the runtime.

## Proposed change

Build a small scene containing a floor, two walls, a door, a spawn and a trigger. Reference assets from the catalog. Store transforms, collision, layer, stable object ID and event references. Separate editable scene files from original LPACs.

## Trial

Implement save and reopen first. Check duplicate IDs, missing assets and a trigger pointing to a removed object. Draw collision independently of visual geometry. Preview a valid scene in an isolated runtime once a loader contract is available.

## Evidence for completion

A valid scene survives two round trips without drift. Invalid references identify the object and block playtest. Closing the preview restores the previous game state.
