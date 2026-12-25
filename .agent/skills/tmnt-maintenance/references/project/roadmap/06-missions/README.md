# Missions, awards and narrative

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [src/Game/Component/GameData/Record](../../tree/src/Game/Component/GameData/Record/README.md) · [src/Game/System/SaveLoad](../../tree/src/Game/System/SaveLoad/README.md)

## Starting point

The proposed campaign adds investigation, rescue, collection and branching outcomes. Existing area records already affect unlocks.

## Proposed change

Prototype The Hidden Signal using a stable mission ID, objective IDs and explicit completion events. Separate a clue, ten valid enemy defeats and activation of a device. Version the new data independently of retail arrays.

## Trial

Repeat a completion event and reload after each objective. Define how the mission resumes, how rewards are granted once and what happens if a required actor is unavailable. Cover an older profile with no mission data.

## Evidence for completion

The objective order is deterministic, repeated completion cannot duplicate a reward and the next supported load preserves prior progress. Practice and race results cannot grant story credit accidentally.
