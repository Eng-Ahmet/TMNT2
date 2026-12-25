# World selection and transitions

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/BOSS_UNLOCK_SYSTEM.md)

`src/Game/Sequence/Area`

## Responsibility

AreaMenu, AreaPlaySequence and AreaSequence connect the area choice to playable content. One world area can lead to different stages.

## Where to start

Look up the selected area and its progress record, then trace the chosen stage ID into StageInfo. Keep the area ID separate from the preview index.

## What to check

Compare a newly available area with a replayed area. Check cursor position after cancel, stage load and the recorded completion.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Area)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AreaMenu.cpp](../../../../../../../../../../src/Game/Sequence/Area/AreaMenu.cpp) | `CAreaMenu_Container::~CAreaMenu_Container` · `CAreaMenu_Container::AreaMenuInit_Sub` · `CAreaInfo::GetWorldNo` |
| [AreaMenu.hpp](../../../../../../../../../../src/Game/Sequence/Area/AreaMenu.hpp) | `CAreaMenu` |
| [AreaPlaySequence.cpp](../../../../../../../../../../src/Game/Sequence/Area/AreaPlaySequence.cpp) | `CAreaPlaySequence::Instance` · `CAreaPlaySequence::~CAreaPlaySequence` · `CAreaPlaySequence::OnAttach` |
| [AreaPlaySequence.hpp](../../../../../../../../../../src/Game/Sequence/Area/AreaPlaySequence.hpp) | `CAreaPlaySequence` · `STEP` |
| [AreaSequence.cpp](../../../../../../../../../../src/Game/Sequence/Area/AreaSequence.cpp) | `CAreaWorkPool::~CAreaWorkPool` · `CAreaWorkPool::Attach` · `CAreaWorkPool::Detach` |
| [AreaSequence.hpp](../../../../../../../../../../src/Game/Sequence/Area/AreaSequence.hpp) | `CDialog` · `CAreaWorkPool` · `CAreaSequence` |
| [AreaTypes.hpp](../../../../../../../../../../src/Game/Sequence/Area/AreaTypes.hpp) | `AREATYPES` · `NEXTSEQUENCE` |
