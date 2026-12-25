# Game services

[Handbook](../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/System`

## Responsibility

These managers bridge gameplay and platform services. A single actor can depend on package requests, models, textures, motions, timing parameters, collision and audio.

## Where to start

Follow one load request from DataLoader into a resource manager. Trace how the consumer retrieves the resource and which teardown path releases it.

## What to check

Exercise one complete load, use and release cycle twice. Compare missing resource messages with the actual package and set names.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../src/Game/System)

## Inside this directory

- [Animated menus and fonts](2d/README.md) · `2d`
- [Base character and attack dispatch](Character/README.md) · `Character`
- [Package requests and selective loading](DataLoader/README.md) · `DataLoader`
- [Registration and object lifetime](GameObject/README.md) · `GameObject`
- [Collision categories and combat contact](Hit/README.md) · `Hit`
- [World geometry, camera and collision](Map/README.md) · `Map`
- [Shared input, rendering and transition helpers](Misc/README.md) · `Misc`
- [Clumps, skinning and toon rendering](Model/README.md) · `Model`
- [Animation playback](Motion/README.md) · `Motion`
- [Animation event data](MotionParameter/README.md) · `MotionParameter`
- [Cutscene data and fallback](Movie/README.md) · `Movie`
- [Trails, cloth and particles](Particle/README.md) · `Particle`
- [Game profile format and flow](SaveLoad/README.md) · `SaveLoad`
- [Game sound and voice selection](Sound/README.md) · `Sound`
- [Game string identifiers](Text/README.md) · `Text`
- [Texture loading and detail routing](Texture/README.md) · `Texture`
- [Game utility primitives](Utils/README.md) · `Utils`
