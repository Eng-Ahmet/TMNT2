# Browser filesystem adapters

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/web.md)

`src/System/Web/File`

## Responsibility

WebFileManager and WebRwFS connect game requests to several web filesystem adapters. Local source files, remote ranges and persistent browser data have different lifetimes.

## Where to start

Identify the active provider before inspecting WebRwIDBFS, WebRwRFS, WebRwStdFS or WebRwWFS. Match the requested path and region to the provider root.

## What to check

Test an ordinary file, a nonzero offset and a missing file. For remote resources check partial responses. For persistent data reload the page before reading back.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/System/Web/File)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [WebFileManager.cpp](../../../../../../../../../../src/System/Web/File/WebFileManager.cpp) | `CWebFileManager::Instance` · `CWebFileManager::MakePath` · `CWebFileManager::~CWebFileManager` |
| [WebFileManager.hpp](../../../../../../../../../../src/System/Web/File/WebFileManager.hpp) | `CWebFileManager` |
| [WebRwFS.cpp](../../../../../../../../../../src/System/Web/File/WebRwFS.cpp) | `CWebRwFS::~CWebRwFS` · `CWebRwFS::Initialize` · `CWebRwFS::Terminate` |
| [WebRwFS.hpp](../../../../../../../../../../src/System/Web/File/WebRwFS.hpp) | `CWebRwFS` · `RtFileSystemEx` |
| [WebRwIDBFS.cpp](../../../../../../../../../../src/System/Web/File/WebRwIDBFS.cpp) | `CWebRwIDBFS::~CWebRwIDBFS` · `CWebRwIDBFS::Initialize` · `CWebRwIDBFS::Terminate` |
| [WebRwIDBFS.hpp](../../../../../../../../../../src/System/Web/File/WebRwIDBFS.hpp) | `CWebRwIDBFS` |
| [WebRwRFS.cpp](../../../../../../../../../../src/System/Web/File/WebRwRFS.cpp) | `CWebRwRFS::~CWebRwRFS` · `CWebRwRFS::Initialize` · `CWebRwFS::Initialize` |
| [WebRwRFS.hpp](../../../../../../../../../../src/System/Web/File/WebRwRFS.hpp) | `CWebRwRFS` · `RtFileX` |
| [WebRwStdFS.cpp](../../../../../../../../../../src/System/Web/File/WebRwStdFS.cpp) | `CWebRwStdFS::~CWebRwStdFS` · `CWebRwStdFS::Initialize` · `CWebRwStdFS::Terminate` |
| [WebRwStdFS.hpp](../../../../../../../../../../src/System/Web/File/WebRwStdFS.hpp) | `CWebRwStdFS` · `RtFileX` |
| [WebRwWFS.cpp](../../../../../../../../../../src/System/Web/File/WebRwWFS.cpp) | `CWebRwWFS::~CWebRwWFS` · `CWebRwWFS::Initialize` · `CWebRwFS::Initialize` |
| [WebRwWFS.hpp](../../../../../../../../../../src/System/Web/File/WebRwWFS.hpp) | `CWebRwWFS` · `RtFileX` |
