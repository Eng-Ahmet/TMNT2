# TEXTURE REPORT | Steel Ring build

Run scripts/remaster/qhd-check.cmd with the existing local audit inputs and Visual Studio 18 x86 tools. It compiles tests/OfflineTextures.cpp with the production filter and simulated raster storage. The 3,470 jobs yielded 90 at original size, 3,030 at 2x, 338 at 4x and 12 at 8x. The loader still caps resident replacement rasters at 128 MiB. Isolated checks do not model simultaneous scene loads. Soft additive falloff stays untouched while ink and electrical effects recover stronger source colour.

## Earlier build records

# TEXTURE REPORT • 2026-12-24

Eligibility depends on set and texture name. Protect technical lookups, existing mip chains and original font metrics. Character material detail is constrained to corresponding UV quadrants. Alpha-aware interpolation, limited edge contrast, stronger interface contours and softer additive effects. Renderer limits replacement resources to 128 MiB and retains originals on allocation failure. No universal 2048/4096 reconstruction. Material and lighting work remains.

[QHD gallery](live/QHD.html) · [Ledger](live/QHD-assets.csv) · [Game log](live/QHD4/roster.log) · [Frame times](live/QHD4/roster.csv) · [Build](live/fixes/build7.log) · [Seam comparison](live/Tiles.html)

