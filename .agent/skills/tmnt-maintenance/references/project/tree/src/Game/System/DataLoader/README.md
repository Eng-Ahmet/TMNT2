# Package requests and selective loading

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/rules/game-architecture.md)

`src/Game/System/DataLoader`

## Responsibility

DataLoader accepts resource requests. The binary and list implementations interpret different input paths. Selective loading allows a stage-owned rig to appear in another arena.

## Where to start

Trace RegistEntityOnly through the open request and DataLoaderFromBinary. Inspect the selected entity, related effects and texture dictionary while excluding unrelated map data.

## What to check

Load a borrowed boss on two arenas and check the active camera and collisions. Confirm that shared effects are present and a second load releases previous resources.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/DataLoader)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [DataLoader.cpp](../../../../../../../../../../src/Game/System/DataLoader/DataLoader.cpp) | `COpenRequest::~COpenRequest` · `COpenRequest::SetFname` · `COpenRequest::SetFid` |
| [DataLoader.hpp](../../../../../../../../../../src/Game/System/DataLoader/DataLoader.hpp) | `CDataLoader` |
| [DataLoaderFromBinary.cpp](../../../../../../../../../../src/Game/System/DataLoader/DataLoaderFromBinary.cpp) | `CItemModelReader::Eval` · `CItemModelToonReader::Eval` · `CItemMotionSetReader::Eval` |
| [DataLoaderFromList.cpp](../../../../../../../../../../src/Game/System/DataLoader/DataLoaderFromList.cpp) | `CDataLoaderFromList::~CDataLoaderFromList` · `CDataLoaderFromList::Eval` · `CDataLoaderFromList::ReadFile` |
| [DataLoaderImpl.hpp](../../../../../../../../../../src/Game/System/DataLoader/DataLoaderImpl.hpp) | `IDataLoaderImpl` |
| [ListFile.cpp](../../../../../../../../../../src/Game/System/DataLoader/ListFile.cpp) | `CParam::Dummy` · `CParam::~CParam` · `CParam::Parse` |
| [ListFile.hpp](../../../../../../../../../../src/Game/System/DataLoader/ListFile.hpp) | `CListFile` · `CParam` · `TYPE` |
