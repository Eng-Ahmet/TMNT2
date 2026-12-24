# Gameplay materials in DC539A74

`run_tmnt2.bat` enables enhanced rendering. `run_tmnt2.bat native` skips texture doubling and the new surface detail. The game runs from game/ and expects assets/materials at the project root. Original DAT files stayed intact.

## Sheets

| File | Top left | Top right | Bottom left | Bottom right |
|---|---|---|---|---|
| guard.png | Elite Guard | Shredder | Leonardo | Hun |
| turtles.png | Donatello | Michelangelo | Raphael | Usagi |
| allies.png | Casey | Slashuur | Splinter | Karai |
| surfaces.png | Metal | Concrete | Fabric | Leather |
| nature.png | Wood | Rock | Grass | Snow |

Each sheet measured 1254×1254. MaterialDetail.inl uses local luminance differences from the new art, attenuating changes near edges and ignoring large differences. The engine retains original color, alpha and layout. Successful loading increases a 256×256 character texture to 512×512. Alternate costumes and other enemies use shared detail. Polygon counts and scene lighting remain unchanged.

## Verification

- Twelve names matched original texture sizes. tests/MaterialRouting.cpp checks routing, sample bounds and alpha using mock data. Phase1/verify-materials.py checks the real archive and writes material-coverage.csv.
- Of 4,459 map entries including repeats across 107 packages, 4,342 qualified for doubling and 2,778 for detail. Runtime memory limits apply. Surface classification by name may need per-map corrections.
- The 2560×1440 session loaded guard, turtles, surfaces and 52 enhanced map textures. MainFont, Title and charselect were excluded. The enhanced counter cannot prove every texture received another layer. Check Material and Portrait logs for sheet loading.
- Phase1/pre-materials.zip preserved the previous version. Visual coverage did not include every stage or outfit.
