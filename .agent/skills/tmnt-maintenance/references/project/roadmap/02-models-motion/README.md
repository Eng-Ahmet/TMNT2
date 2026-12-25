# Model, skeleton and motion inspection

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [src/Game/System/Model](../../tree/src/Game/System/Model/README.md) · [src/Game/System/MotionParameter](../../tree/src/Game/System/MotionParameter/README.md)

## Starting point

The exported DFF files preserve RenderWare clumps. The current gallery provides static views. Motion sets and timing records remain in their parent packages.

## Proposed change

Prototype a read-only inspector for one clump with a known rig. Display the frame hierarchy, bone names or indices, skin weights, material assignments and texture dictionary. Reject missing bones with the actor and animation identifiers in the message.

## Trial

Compare the idle pose, one weapon motion and one impact against captured gameplay. Inspect the root transform, handedness, bone attachments, neutral pose, playback speed and return to idle. Record which import tool and version read the original data.

## Evidence for completion

The sample retains its orientation and attachments. Playback reaches the expected event frames and handles a missing animation safely. No source package is overwritten.
