# Title, roster and profile screens

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/TRAINING_UI_REPORT.md)

`src/Game/Sequence/Menu`

## Responsibility

The title, options, character selection, database, antique shop and unlock screens share this directory. Training and other modes can reuse selection code with different rules.

## Where to start

Trace TitleSequence to CharacterSelectSequence. For artwork compare PortraitFrame and SelectionArt. For duplicate picks, inspect the character family and menu state before changing controls.

## What to check

Choose a character, select CPU or partner, cancel and repeat. Check locked awards, duplicate choices and a return from Training with the correct cursor.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Sequence/Menu)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [AntiqueShopSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/AntiqueShopSequence.cpp) | `CAntiqueShop::~CAntiqueShop` · `CAntiqueShop::Attach` · `CAntiqueShop::Detach` |
| [AntiqueShopSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/AntiqueShopSequence.hpp) | `CAntiqueShopSequence` |
| [CharacterSelectSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/CharacterSelectSequence.cpp) | `CPlayerSelectWorkPool::~CPlayerSelectWorkPool` · `CPlayerSelectWorkPool::Attach` · `CPlayerSelectWorkPool::Detach` |
| [CharacterSelectSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/CharacterSelectSequence.hpp) | `CPlayerSelectWorkPool` · `CCharacterSelectSequence` |
| [ComingSoon.cpp](../../../../../../../../../../src/Game/Sequence/Menu/ComingSoon.cpp) | `CComingSoonSequence::Instance` · `CComingSoonSequence::CComingSoonSequence` · `CComingSoonSequence::~CComingSoonSequence` |
| [ComingSoon.hpp](../../../../../../../../../../src/Game/Sequence/Menu/ComingSoon.hpp) | `CComingSoonSequence` · `STEP` |
| [CustomCharSelectData.hpp](../../../../../../../../../../src/Game/Sequence/Menu/CustomCharSelectData.hpp) | 1,538,824 bytes |
| [Database.cpp](../../../../../../../../../../src/Game/Sequence/Menu/Database.cpp) | `CDatabase_Container::~CDatabase_Container` · `CDatabase_Container::GetDatabaseName` · `CDatabase_Container::DB_TextureSetting` |
| [Database.hpp](../../../../../../../../../../src/Game/Sequence/Menu/Database.hpp) | `CDatabase` |
| [DatabaseBounds.inc](../../../../../../../../../../src/Game/Sequence/Menu/DatabaseBounds.inc) | 6,242 bytes |
| [DatabaseSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/DatabaseSequence.cpp) | `CDatabaseSequence::SetDBViewerNo` · `CDatabaseSequence::GetDBViewerNo` · `CDatabaseSequence::Instance` |
| [DatabaseSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/DatabaseSequence.hpp) | `CDatabaseSequence` |
| [DatabaseViewer.cpp](../../../../../../../../../../src/Game/Sequence/Menu/DatabaseViewer.cpp) | `CDatabaseViewer_Container::~CDatabaseViewer_Container` · `CDatabaseViewer_Container::Initialize` · `CDatabaseViewer_Container::Setting` |
| [DatabaseViewer.hpp](../../../../../../../../../../src/Game/Sequence/Menu/DatabaseViewer.hpp) | `CDatabaseViewer` · `PHASE` |
| [EditionTitle.inl](../../../../../../../../../../src/Game/Sequence/Menu/EditionTitle.inl) | `Edition` |
| [LogoSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/LogoSequence.cpp) | `CLogoDisplaySequence::Instance` · `CLogoDisplaySequence::~CLogoDisplaySequence` · `CLogoDisplaySequence::OnAttach` |
| [LogoSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/LogoSequence.hpp) | `CLogoDisplaySequence` · `PHASE` · `FADETYPE` |
| [OptionsSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/OptionsSequence.cpp) | `COptions::~COptions` · `COptions::Attach` · `COptions::Detach` |
| [OptionsSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/OptionsSequence.hpp) | `COptionsSequence` |
| [PortraitFrame.hpp](../../../../../../../../../../src/Game/Sequence/Menu/PortraitFrame.hpp) | `PortraitFrame` · `Art` · `Layout` |
| [PreArcade.cpp](../../../../../../../../../../src/Game/Sequence/Menu/PreArcade.cpp) | `CPreArcadeSequence::Instance` · `CPreArcadeSequence::OnAttach` · `CPreArcadeSequence::OnDetach` |
| [PreArcade.hpp](../../../../../../../../../../src/Game/Sequence/Menu/PreArcade.hpp) | `CPreArcadeSequence` · `STEP` |
| [RingMatch.hpp](../../../../../../../../../../src/Game/Sequence/Menu/RingMatch.hpp) | `Ring` · `Mode` · `Phase` |
| [RingView.inl](../../../../../../../../../../src/Game/Sequence/Menu/RingView.inl) | `Ring` · `Canvas` |
| [SelectionArt.inl](../../../../../../../../../../src/Game/Sequence/Menu/SelectionArt.inl) | `SelectionArt` · `Cell` · `FaceUV` |
| [ShredderPortraitData.hpp](../../../../../../../../../../src/Game/Sequence/Menu/ShredderPortraitData.hpp) | 1,448,203 bytes |
| [TitleSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/TitleSequence.cpp) | `CTitleSequence::Instance` · `CTitleSequence::~CTitleSequence` · `CTitleSequence::OnAttach` |
| [TitleSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/TitleSequence.hpp) | `CTitleSequence` · `NEXT_SEQUENCE` · `PHASE` |
| [TrialWallpaperSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/TrialWallpaperSequence.cpp) | `CTrialWallpaperSequence::OnAttach` · `CTrialWallpaperSequence::OnDetach` · `CTrialWallpaperSequence::OnMove` |
| [TrialWallpaperSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/TrialWallpaperSequence.hpp) | `CTrialWallpaperSequence` · `STEP` · `FADETYPE` |
| [UnlockSequence.cpp](../../../../../../../../../../src/Game/Sequence/Menu/UnlockSequence.cpp) | `CUnlockSequence::Instance` · `CUnlockSequence::~CUnlockSequence` · `CUnlockSequence::OnAttach` |
| [UnlockSequence.hpp](../../../../../../../../../../src/Game/Sequence/Menu/UnlockSequence.hpp) | `CUnlockMessage` · `CUnlockSequence` · `PHASE` |
