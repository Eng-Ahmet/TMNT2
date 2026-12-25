# Texture loading and detail routing

[Handbook](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/project/README.md) · [Related guide](../../../../../../../../../../.agent/skills/tmnt-maintenance/references/materials.md)

`src/Game/System/Texture`

## Responsibility

TextureManager handles resource dictionaries. SkinRouting, MaterialDetail, SpriteCache and the detail filters select replacements, scaling and surface treatments.

## Where to start

Match the package, texture set, native key and raster dimensions before following a replacement. Distinguish shared atlas art from surface detail and character material tiles.

## What to check

Compare the same frame with and without enhancements. Check transparent edges, atlas boundaries, shared keys and texture memory after a scene reload.

<!-- DIRECTORY INDEX -->

[Parent chapter](../README.md) · [Source directory](../../../../../../../../../../src/Game/System/Texture)

## File index

The links open source files. Symbols are a selection of names found in the file.

| File | Symbols, dimensions or size |
| --- | --- |
| [DetailFilter.hpp](../../../../../../../../../../src/Game/System/Texture/DetailFilter.hpp) | `DetailFilter` |
| [HDSprites.inc](../../../../../../../../../../src/Game/System/Texture/HDSprites.inc) | 3,305 bytes |
| [MaterialDetail.inl](../../../../../../../../../../src/Game/System/Texture/MaterialDetail.inl) | `MaterialDetail` · `Layer` |
| [Presentation.inl](../../../../../../../../../../src/Game/System/Texture/Presentation.inl) | `Presentation` · `Style` |
| [SkinDetail.inl](../../../../../../../../../../src/Game/System/Texture/SkinDetail.inl) | `SkinDetail` · `Point` · `Ink` |
| [SkinRouting.hpp](../../../../../../../../../../src/Game/System/Texture/SkinRouting.hpp) | `SkinTier` · `Key` |
| [SpriteCache.hpp](../../../../../../../../../../src/Game/System/Texture/SpriteCache.hpp) | `SpriteCache` |
| [SurfaceLighting.inl](../../../../../../../../../../src/Game/System/Texture/SurfaceLighting.inl) | `SurfaceLighting` · `MaterialDetail` |
| [SurfacePalette.hpp](../../../../../../../../../../src/Game/System/Texture/SurfacePalette.hpp) | `SurfacePalette` · `Finish` · `Effect` |
| [TextureDetail.inl](../../../../../../../../../../src/Game/System/Texture/TextureDetail.inl) | `TextureDetail` · `MaterialDetail` |
| [TextureManager.cpp](../../../../../../../../../../src/Game/System/Texture/TextureManager.cpp) | `CTextureSet::SetLinearFilterCallback` · `CTextureSet::TexDictionaryAddTextureCallback` · `CTextureSet::~CTextureSet` |
| [TextureManager.hpp](../../../../../../../../../../src/Game/System/Texture/TextureManager.hpp) | `CTextureManager` |
| [TextureScale.hpp](../../../../../../../../../../src/Game/System/Texture/TextureScale.hpp) | `HD` · `Sprite` · `DetailKind` |
