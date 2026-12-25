# Game string identifiers

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/regions.md)

`src/Game/System/Text`

## Responsibility

GameTextID gives names to game messages and GameText resolves their content. The installer uses a separate localization path.

## Where to start

Find the text ID used by the active sequence. Check its mapping and the font metadata for the chosen game region. Leave public installer strings in the setup layer.

## What to check

Compare the message in its actual layout and verify surrounding IDs after an edit. Switching the installer language should leave the English game text intact.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Text)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [GameText.cpp](../../../../../../../../../../src/Game/System/Text/GameText.cpp) | `CGameText::Initialize` · `CGameText::Terminate` · `CGameText::Read` |
| [GameText.hpp](../../../../../../../../../../src/Game/System/Text/GameText.hpp) | `CGameText` |
| [GameTextID.hpp](../../../../../../../../../../src/Game/System/Text/GameTextID.hpp) | `GAMETEXT` |
