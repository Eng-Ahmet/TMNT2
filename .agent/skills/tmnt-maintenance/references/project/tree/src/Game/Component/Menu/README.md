# Shared dialogs and message windows

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/TRAINING_UI_REPORT.md)

`src/Game/Component/Menu`

## Responsibility

Dialog, MessageWindow, UnlockMessageWindow and WindowObject provide reusable menu elements. The active sequence chooses when to open them.

## Where to start

Start with the calling sequence. Identify the message ID, which input closes the window and the event the parent receives afterward.

## What to check

Open and dismiss a normal dialog and an unlock message. Hold a confirm button across the transition and check that the next screen receives no unintended action.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/Component/Menu)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [Dialog.cpp](../../../../../../../../../../src/Game/Component/Menu/Dialog.cpp) | `CDialog::~CDialog` · `CDialog::SetSprite` · `CDialog::DrawInWindow` |
| [Dialog.hpp](../../../../../../../../../../src/Game/Component/Menu/Dialog.hpp) | `CDialog` · `STATUS` |
| [MessageWindow.cpp](../../../../../../../../../../src/Game/Component/Menu/MessageWindow.cpp) | `CMessageWindow::Initialize` · `CMessageWindow::Terminate` · `CMessageWindow::DrawNormal` |
| [MessageWindow.hpp](../../../../../../../../../../src/Game/Component/Menu/MessageWindow.hpp) | `CMessageWindow` · `PRIORITY` · `COLOR` |
| [UnlockMessageWindow.cpp](../../../../../../../../../../src/Game/Component/Menu/UnlockMessageWindow.cpp) | `CUnlockMessage::SetTexture` · `CUnlockMessage::~CUnlockMessage` · `CUnlockMessage::SetSprite` |
| [UnlockMessageWindow.hpp](../../../../../../../../../../src/Game/Component/Menu/UnlockMessageWindow.hpp) | `CUnlockMessage` |
| [WindowObject.cpp](../../../../../../../../../../src/Game/Component/Menu/WindowObject.cpp) | `CMessageText::~CMessageText` · `CMessageText::SetText` · `CMessageText::Draw` |
| [WindowObject.hpp](../../../../../../../../../../src/Game/Component/Menu/WindowObject.hpp) | `CWindowObject` · `PHASE` · `CMessageText` |
