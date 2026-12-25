# Training and fighter parity

[Roadmap](../README.md) · [Project handbook](../../README.md) · [Design brief](../../../EXPANDED_EDITION_DESIGN.md)

**Proposed work** · [src/Game/Component/Player/ConcretePlayerCharacter](../../tree/src/Game/Component/Player/ConcretePlayerCharacter/README.md) · [scripts/qa](../../tree/scripts/qa/README.md)

## Starting point

The roster has playable slots, stage-owned variants and shared families. A displayed attack can still lack a valid target or contact frame.

## Proposed change

For one fighter family, build a matrix of rig, move name, command, timing, effect, allowed environment, hit category and recovery. Trace the condition that awards a campaign unlock separately from practice availability.

## Trial

Exercise a hit, miss, block and interruption. Include duplicate family selection, controller reconnect and returning after a win. Compare a restricted move in a supporting stage with the intended behavior elsewhere.

## Evidence for completion

The replay log identifies the actual motion, effect and resulting contact where required. No test leaves the actor stuck. The solo and co-op campaign files remain unchanged after practice.
