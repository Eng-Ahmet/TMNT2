# Clumps, skinning and toon rendering

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/remaster-asset-mapping.md)

`src/Game/System/Model`

## Responsibility

ModelManager acquires model resources. Model, ModelToon and ToonManager handle drawing, and CharacterNormals supplies character normal handling for applicable builds.

## Where to start

Match the DFF record to the model key and texture set. Check the skin, skeleton and animation bindings before treating an apparent pose error as a texture error.

## What to check

Inspect rest pose, a moving limb, a weapon attachment and the silhouette at more than one distance. Check normal and toon paths when applicable.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Model)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [CharacterNormals.hpp](../../../../../../../../../../src/Game/System/Model/CharacterNormals.hpp) | `CharacterNormals` |
| [Model.cpp](../../../../../../../../../../src/Game/System/Model/Model.cpp) | `CCalcBoundingSphereFunctor::operator` · `CGetAtomicFromIndexFunctor::operator` · `CGetRootAtomicFunctor::operator` |
| [Model.hpp](../../../../../../../../../../src/Game/System/Model/Model.hpp) | `CModel` · `IAtomicCallbackFunctor` · `IFrameCallbackFunctor` |
| [ModelManager.cpp](../../../../../../../../../../src/Game/System/Model/ModelManager.cpp) | `CClump::~CClump` · `CClump::Cleanup` · `CClump::Clone` |
| [ModelManager.hpp](../../../../../../../../../../src/Game/System/Model/ModelManager.hpp) | `CModel` · `CModelManager` · `MODELTYPE` |
| [ModelToon.cpp](../../../../../../../../../../src/Game/System/Model/ModelToon.cpp) | `CSetToonObjectFunctor::operator` · `CModelToon::~CModelToon` · `CModelToon::Draw` |
| [ModelToon.hpp](../../../../../../../../../../src/Game/System/Model/ModelToon.hpp) | `RpToonInk` · `RpToonPaint` · `CModelToon` |
| [ToonManager.cpp](../../../../../../../../../../src/Game/System/Model/ToonManager.cpp) | `CToonManagerImplement::~CToonManagerImplement` · `CToonManagerImplement::RegistModel` · `CToonManagerImplement::RemoveMode` |
| [ToonManager.hpp](../../../../../../../../../../src/Game/System/Model/ToonManager.hpp) | `CModelToon` · `CToonManager` · `PATTERN` |
