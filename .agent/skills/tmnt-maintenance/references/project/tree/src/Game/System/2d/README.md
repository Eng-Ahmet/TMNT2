# Animated menus and fonts

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/regions.md)

`src/Game/System/2d`

## Responsibility

Animation2D, GameFont and MenuController support screen-space animation, text and input. MenuSound supplies feedback for changes in focus or confirmation.

## Where to start

Locate the sequence issuing the draw request, then identify the animation key, text ID, coordinate system and menu action used on that frame.

## What to check

Inspect the longest visible label and a moving selection at two resolutions. Check that changing selection produces one sound and one cursor move.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/2d)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Anim2DBaseSequence.cpp](../../../../../../../../../../src/Game/System/2d/Anim2DBaseSequence.cpp) | `CAnim2DSequence::~CAnim2DSequence` · `CAnim2DSequence::OnDetach` · `CAnim2DSequence::OnMove` |
| [Anim2DBaseSequence.hpp](../../../../../../../../../../src/Game/System/2d/Anim2DBaseSequence.hpp) | `CAnimation2D` · `CAnim2DSequence` · `ANIMSTEP` |
| [Animation2D.cpp](../../../../../../../../../../src/Game/System/2d/Animation2D.cpp) | `CAnimation2DLoader::Open` · `CAnimation2DLoader::Close` · `std::strcmp` |
| [Animation2D.hpp](../../../../../../../../../../src/Game/System/2d/Animation2D.hpp) | `CAnimation2D` · `CAnimation2DLoader` · `LoadAnimationData` |
| [GameFont.cpp](../../../../../../../../../../src/Game/System/2d/GameFont.cpp) | `CGameFont::Initialize` · `CGameFont::Terminate` · `CGameFont::Open` |
| [GameFont.hpp](../../../../../../../../../../src/Game/System/2d/GameFont.hpp) | `CUnicodeFont` · `CGameFont` |
| [MenuController.cpp](../../../../../../../../../../src/Game/System/2d/MenuController.cpp) | `CMenuController::Initialize` · `CMenuController::Terminate` · `CMenuController::KeyLock` |
| [MenuController.hpp](../../../../../../../../../../src/Game/System/2d/MenuController.hpp) | `CMenuController` · `CONTROLLER_ID` · `BUTTON_ID` |
| [MenuSound.cpp](../../../../../../../../../../src/Game/System/2d/MenuSound.cpp) | `CMenuSound::PlaySE` · `CMenuSound::CMenuSound` · `CMenuSound::~CMenuSound` |
| [MenuSound.hpp](../../../../../../../../../../src/Game/System/2d/MenuSound.hpp) | `CMenuSound` · `MENUSOUND_ID` |
