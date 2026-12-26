# Expanded Edition visual style

Use this reference for new Windows selection cards and material adjustments. The twelve [edition portraits](../../assets/portraits/edition/) and five [material sheets](../../assets/materials/edition/) are the current examples. The original source sheets remain available for the web renderer and comparison.

## Character selection

| Feature | Edition convention |
| --- | --- |
| Canvas | 512 × 896, RGBA PNG, straight alpha, sRGB artwork, transparent outer margin |
| Subject | One full figure, original anatomy and equipment, readable face and feet, no baked label |
| Framing | Center the visible silhouette horizontally. Fit within 474 × 830 without stretching. Align feet 33 pixels above the lower edge. |
| Linework | Tapered dark contours, crisp cel shadows and restrained highlights |
| Background | Fully transparent around the character. The menu draws the bamboo, colored backdrop and shadow once. Keep panels, stripes, halftone, keylines and glows out of the PNG. |
| Color | Use the character's signature mask, costume colors and skin markings. |
| Lighting | Consistent upper-side light and a restrained highlight response. Preserve the source expression. |
| Naming | Two-digit player slot followed by a lowercase English slug. Keep stable source IDs separate from the display name. |

For a new drawing, use a full-body three-quarter view with a compact silhouette, the original outfit and equipment, tapered ink and two or three distinct shadow tones. Keep the head, feet, hands, tail and weapons inside the safe area. Use a straight-alpha background without text, decorative panels or ground shadows. Leave a fully transparent gutter between adjacent figures.

The [four-figure source](../../assets/portraits/cards_turtles.png) was redrawn from the supplied selection screenshot in Leonardo, Raphael, Michelangelo and Donatello order. The other eight use the existing two-figure sources. The Blender exporter finds the transparent gutters and resamples premultiplied colors before saving straight alpha. Run the command below with `--portraits-only` after the output directory to pack just the twelve portraits. Compare the rendered CPU fighter screen against the artwork. Keep the v1.0.6 workshop snapshot available for comparison.

## Materials and package changes

Keep the five sheets at 1254 × 1254 with four 627 × 627 regions each. Maintain the [quadrant assignment](../skills/tmnt-maintenance/references/materials.md), five-pixel edge guard, original UV layout and alpha. Inspect highlights and seams on the actual mesh. The release adjusts local detail in each quadrant and uses twenty RGB curves. Native indexed images receive palette changes. True-color images receive RGB changes at visible texels. The source LPAC layout, dimensions, geometry, animations, offsets, alpha and payload length stay intact.

The package table contains source SHA-256 values, region offsets, counts and curve indices. Enhanced Windows loading applies it only to matching package bytes in memory. A padded ADX read can include the rest of a final 2048-byte sector. The digest covers the exact AFS member length. The original game archives remain unchanged. The native and safe display paths skip these package adjustments.

## Reproduce and inspect

1. For portraits, use the five transparent source sheets in [assets/portraits](../../assets/portraits/). A full export also needs the [local workshop](asset-workshop.md) with its DFF records, texture tables and matching source LPACs. Preserve its verified original files.
2. Run the following in PowerShell from the project root using the installed Blender executable and a fresh output directory.

```powershell
& 'E:\blender\blender.exe' --background --factory-startup --disable-autoexec --python-exit-code 1 --python scripts/assets/edition-studio.py -- build/ArtReview
```

3. Inspect Portraits, Materials, LPAC/Changes.csv and Blender/Character-Study.blend in that directory. The study contains the largest geometry of each main clump in bind space, source UVs and its first matched texture. It is an inspection scene. Keep original bone weights, attachments, extra submeshes and animation data in the DFF and LPAC sources.
4. Review the selection and gameplay captures before promoting new files. The Windows resource script references the edition subfolders. Keep the resource IDs, filenames and slot order synchronized. Reconfigure CMake after adding sources and rebuild Windows Release. The hosted base image ZIP retains its existing digest.
5. Run `node scripts/qa/edition.cjs` to check the compiled resources. On this audited PC, `node scripts/qa/edition.cjs --local` additionally checks the versioned LPAC output under `AssetWorkshop/07-Edition-v1.0.6/LPAC` byte for byte. Run the portrait layout test and an isolated selection replay. Verify a normal scene and a Training scene, including the LPAC load messages.

The additional 75 Training entries use a separate roster sheet. The loader removes only pure black connected to each cell border, leaving enclosed ink and dark shadow costumes intact. Inspect the [Training replays](windows.md#cpu-jumps-and-portrait-replay) before replacing this sheet or changing the menu. Keep the map sheet independent.

For the next material pass, record the affected region, source hash, unchanged alpha, before and after frames, and any unverified mesh or lighting conditions.
