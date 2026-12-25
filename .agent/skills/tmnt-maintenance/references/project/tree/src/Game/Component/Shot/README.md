# Projectile identity and lifetime

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-audit.md)

`src/Game/Component/Shot`

## Responsibility

ShotID, ShotManager and ShotTracer separate projectile type, active instances and references. Firing and hitting happen at different moments.

## Where to start

Start at the throwing or firing action. Follow creation to the projectile update and identify how it reports impact, expiry and owner removal.

## What to check

Compare a clear hit, a wall impact and a miss. Observe ammunition and damage exactly once and check that leaving a stage clears outstanding projectiles.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Shot)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Shot.cpp](../../../../../../../../../../src/Game/Component/Shot/Shot.cpp) | `CShotArrow::~CShotArrow` · `CShotArrow::SetModel` · `CShotGrenade::~CShotGrenade` |
| [Shot.hpp](../../../../../../../../../../src/Game/Component/Shot/Shot.hpp) | `CTracer` · `CModel` · `CLocus` |
| [ShotID.hpp](../../../../../../../../../../src/Game/Component/Shot/ShotID.hpp) | `SHOTID` · `VALUE` |
| [ShotManager.cpp](../../../../../../../../../../src/Game/Component/Shot/ShotManager.cpp) | `CShotList::CShotList` · `CShotList::~CShotList` · `CShotList::Run` |
| [ShotManager.hpp](../../../../../../../../../../src/Game/Component/Shot/ShotManager.hpp) | `CGameObject` · `CShotManager` |
| [ShotTracer.cpp](../../../../../../../../../../src/Game/Component/Shot/ShotTracer.cpp) | `CShotTracer::~CShotTracer` · `CShotTracer::GetDirection` · `CShotTracer::GetPosition` |
| [ShotTracer.hpp](../../../../../../../../../../src/Game/Component/Shot/ShotTracer.hpp) | `CShot` · `CShotTracer` |
