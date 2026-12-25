# Animation playback

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/combat-display.md)

`src/Game/System/Motion`

## Responsibility

MotionManager stores animation resources. Motion and MotionController track playback. Event, timing and contact data are handled in MotionParameter.

## Where to start

Resolve a motion name against its rig and inspect duration, looping and the state waiting for completion. Look for an alias or fallback when a name is missing.

## What to check

Compare a short action, a loop and an interrupted move. Verify that returning to idle does not depend on reaching the end of a loop.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Motion)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Motion.cpp](../../../../../../../../../../src/Game/System/Motion/Motion.cpp) | `CMotion::GetName` · `CMotion::GetAnimation` · `CMotion::GetEndTime` |
| [Motion.hpp](../../../../../../../../../../src/Game/System/Motion/Motion.hpp) | `CMotion` |
| [MotionController.cpp](../../../../../../../../../../src/Game/System/Motion/MotionController.cpp) | `CMotionController::~CMotionController` · `CMotionController::AddMotion` · `CMotionController::SetCurrentMotion` |
| [MotionController.hpp](../../../../../../../../../../src/Game/System/Motion/MotionController.hpp) | `CModel` · `CMotion` · `CMotionController` |
| [MotionManager.cpp](../../../../../../../../../../src/Game/System/Motion/MotionManager.cpp) | `CHAnimation::~CHAnimation` · `CHAnimation::Read` · `CHAnimation::Cleanup` |
| [MotionManager.hpp](../../../../../../../../../../src/Game/System/Motion/MotionManager.hpp) | `CMotion` · `CMotionManager` |
