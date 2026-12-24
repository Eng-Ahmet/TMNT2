# Items and HUD release

The project root is tmnt2. run_tmnt2.bat deploys bin/win/d3d9/release/TMNT2.exe to game/TMNT2_HD.exe. The launcher accepts native to disable HD texture replacement. The isolated UltraAudit/scripts/PlayPreview.bat uses the snapshot under UltraAudit/game with a separate save.

- Runtime sources are assets/hd, assets/materials and assets/portraits. UltraAudit/Images holds decoded originals after recovery. Phase1 is historical data.
- 11 pickups, 10 meter images, 15 player status images and 2 enemy HUD images are mapped by set, name and dimensions. They appear in 141 archive entries. The combined decoded size is 29,835,264 bytes for a single copy of each. The 128 MiB raster budget is shared with world textures.
- The pickup stars, ammo symbol, meter arc, damage and ammo digits are procedural. The other sheets use premultiplied cubic interpolation. Their content is inherited from the original artwork.
- Additional solid props use the existing world filter. Transparent effects and font sheets are excluded.

## Rebuild and verify

1. Check for local edits to assets and HDSprites.inc before regeneration. Follow [image recovery](project-overview.md) to restore the UltraAudit/Images/ prefix if needed. The catalog UltraAudit/images.js and preview archive are local prerequisites.
2. Run `node scripts/remaster/build-sprites.cjs` and `node scripts/remaster/items-gallery.cjs` from the project root. Inspect generated files before refreshing the runtime ZIP with Pack.
3. For local tests, inspect `UltraAudit/scripts/test.cmd` first. Its final build command assumes an existing build/win_vs2026 cache. Use the [Windows guide](windows.md) if that cache points elsewhere. The local portrait preview helper is `UltraAudit/portrait-fix/preview.cmd`. Refresh the isolated snapshot after a new build while preserving its separate save.
4. Check the new session log for `[HD]` messages and compare pickups and HUD rendering with native mode.

The earlier standalone GDI+ test used mock rasters and passed all 38 images, including duplicate handling and removal. Its logs were recorded under UltraAudit/items-v1. That run did not verify a Direct3D scene. Record fresh results for the current build.
