# Profile persistence in the browser

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/web.md)

`src/System/Web/SaveLoad`

## Responsibility

WebSaveLoad, WebSaveLoadFlow and WebSaveLoadManager bridge the shared profile format to browser storage. Persistent data may require an asynchronous flush.

## Where to start

Follow a save from the flow into the web manager, then verify the storage adapter responsible for persisting the result before the next page load.

## What to check

Use a separate test profile and origin. Save, reload and verify the same record. Check that missing storage permission or a write error does not report success.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Web/SaveLoad)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [WebSaveLoad.cpp](../../../../../../../../../../src/System/Web/SaveLoad/WebSaveLoad.cpp) | `CWebSaveLoadBaseFlow::~CWebSaveLoadBaseFlow` · `CWebStartCheckFlow::CWebStartCheckFlow` · `CWebStartCheckFlow::~CWebStartCheckFlow` |
| [WebSaveLoad.hpp](../../../../../../../../../../src/System/Web/SaveLoad/WebSaveLoad.hpp) | `CWebSaveManager` · `CWebLoadManager` · `CWebQuestManager` |
| [WebSaveLoadFlow.cpp](../../../../../../../../../../src/System/Web/SaveLoad/WebSaveLoadFlow.cpp) | `CWebSaveLoadFlow::~CWebSaveLoadFlow` · `CWebSaveLoadFlow::Initialize` · `CWebSaveLoadFlow::Terminate` |
| [WebSaveLoadFlow.hpp](../../../../../../../../../../src/System/Web/SaveLoad/WebSaveLoadFlow.hpp) | `CWebSaveLoadBaseFlow` · `CWebSaveLoadFlow` |
| [WebSaveLoadManager.cpp](../../../../../../../../../../src/System/Web/SaveLoad/WebSaveLoadManager.cpp) | `CWebSaveLoadManager::Initialize` · `CWebSaveLoadManager::Terminate` · `CWebSaveLoadManager::SetMsg` |
| [WebSaveLoadManager.hpp](../../../../../../../../../../src/System/Web/SaveLoad/WebSaveLoadManager.hpp) | `CSaveLoadFrameBase` · `CSaveLoadDataBase` · `CWebSaveLoadManager` |
