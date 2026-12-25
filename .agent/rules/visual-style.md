# Expanded Edition visual style

Use this reference for new Windows selection cards and material adjustments. The twelve [edition portraits](../../assets/portraits/edition/) and five [material sheets](../../assets/materials/edition/) are the current examples. The original source sheets remain available for the web renderer and comparison.

## Character selection

| Feature | Edition convention |
| --- | --- |
| Canvas | 512 × 896, RGBA PNG, straight alpha, sRGB artwork, transparent outer margin |
| Subject | One full figure, original anatomy and equipment, readable face and feet, no baked label |
| Framing | Center the visible silhouette. Fit within 474 × 830 without stretching. Correct the database texel aspect once. |
| Linework | Strong dark ink with a single narrow edge accent. Hard-edged cel shadows and restrained highlights. |
| Background | Cut corners, deep navy ink, two diagonal accents, restrained halftone and vertical edge marks |
| Color | Use the assigned signature color for the trim. Keep local costume colors and skin markings. |
| Lighting | Consistent upper-side light and a restrained highlight response. Preserve the source expression. |
| Naming | Two-digit player slot followed by a lowercase English slug. Keep stable source IDs separate from the display name. |

The reusable brief for a new drawing is a full-body three-quarter view on transparent paper, a compact readable silhouette, the original outfit and equipment, tapered ink and clear two- or three-step shadows. Keep the head, feet, visible hands, tail and weapons inside the safe area. Supply the figure without text, decorative panels or shadows on a floor. The studio template applies the border, background and accent after the art is approved.

The current set is a coordinated presentation of source drawings. The first four use smaller database cells and face details from the original selection dictionary. Paired card sources supply the other eight. Do not equate equal canvas size with equal source detail. Original images and separate gallery captures remain available in the workshop.

## Materials and package changes

Keep the five sheets at 1254 × 1254 with four 627 × 627 regions each. Maintain the [quadrant assignment](../skills/tmnt-maintenance/references/materials.md), five-pixel edge guard, original UV layout and alpha. Inspect highlights and seams on the actual mesh. The release adjusts local detail in each quadrant and uses twenty RGB curves. Native indexed images receive palette changes. True-color images receive RGB changes at visible texels. The source LPAC layout, dimensions, geometry, animations, offsets, alpha and payload length stay intact.

The package table contains source SHA-256 values, region offsets, counts and curve indices. Enhanced Windows loading applies it only to matching package bytes in memory. A padded ADX read can include the rest of a final 2048-byte sector. The digest covers the exact AFS member length. The original game archives remain unchanged. The native and safe display paths skip these package adjustments.

## Reproduce and inspect

1. Use the [local workshop](asset-workshop.md). Preserve its verified original files. The Blender exporter needs the original selection cells, DFF records, texture tables and matching source LPACs.
2. Run the following in PowerShell from the project root using the installed Blender executable and a fresh output directory.

```powershell
& 'E:\blender\blender.exe' --background --factory-startup --disable-autoexec --python-exit-code 1 --python scripts/assets/edition-studio.py -- build/ArtReview
```

3. Inspect Portraits, Materials, LPAC/Changes.csv and Blender/Character-Study.blend in that directory. The study contains the largest geometry of each main clump in bind space, source UVs and its first matched texture. It is an inspection scene. Keep original bone weights, attachments, extra submeshes and animation data in the DFF and LPAC sources.
4. Review the selection and gameplay captures before promoting new files. The Windows resource script references the edition subfolders. Keep the resource IDs, filenames and slot order synchronized. Reconfigure CMake after adding sources and rebuild Windows Release. The hosted base image ZIP retains its existing digest.
5. Run `node scripts/qa/edition.cjs` to check the compiled resources. On this audited PC, `node scripts/qa/edition.cjs --local` additionally checks the versioned LPAC output under `AssetWorkshop/07-Edition-v1.0.6/LPAC` byte for byte. Run the portrait layout test and an isolated selection replay. Verify a normal scene and a Training scene, including the LPAC load messages.

For the next material pass, record the affected region, source hash, unchanged alpha, before and after frames, and any unverified mesh or lighting conditions.
