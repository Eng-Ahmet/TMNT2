# Windows resource access

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/windows.md)

`src/System/PC/File`

## Responsibility

PCFileManager initializes the native archive layer. PCRwFileSystem connects the RenderWare path to the process working drive. The startup path is chosen before both services.

## Where to start

Inspect PCPaths::EnterGameDirectory, the working directory and the requested relative filename. Keep the Windows path wide when handling non-Latin characters.

## What to check

Use a local folder with spaces and mixed scripts. Check a DAT read, a loose texture and a missing optional resource. Compare an ordinary launch with a separate asset path.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/PC/File)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [PCFileManager.cpp](../../../../../../../../../../src/System/PC/File/PCFileManager.cpp) | `CPCFileManager::~CPCFileManager` · `CPCFileManager::Start` · `CPCFileManager::Stop` |
| [PCFileManager.hpp](../../../../../../../../../../src/System/PC/File/PCFileManager.hpp) | `CPCFileManager` |
| [PCRwFileSystem.cpp](../../../../../../../../../../src/System/PC/File/PCRwFileSystem.cpp) | `CPCRwFileSystem::Initialize` · `CPCRwFileSystem::Terminate` |
| [PCRwFileSystem.hpp](../../../../../../../../../../src/System/PC/File/PCRwFileSystem.hpp) | `CPCRwFileSystem` |
| [rtfsystwin32.h](../../../../../../../../../../src/System/PC/File/rtfsystwin32.h) | 2,357 bytes |
