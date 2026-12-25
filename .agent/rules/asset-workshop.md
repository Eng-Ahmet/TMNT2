# Local asset workshop

The [artwork index](../../assets/README.md) maps physical paths. Open `assets/index.html` in the project for a unified view of characters, model captures, maps, LPACs and textures. It reads `AssetWorkshop/library-data.js` locally. The library stores one set of working files for both browser entry points. Each owner and package folder has a README with links to the individual files.

Open `AssetWorkshop/index.html` in a browser. The gallery runs offline. Search by visible name, Training slot, native rig, stage ID or package. Each card opens a page with the local files and links to the complete package. In Explorer the same files are arranged by owner.

| Directory | Contents |
| --- | --- |
| 01-Characters | Training slots grouped by Player, Boss, Enemy and NPC. Additional/Utrom holds five stage models with a shared texture set. |
| 02-Maps | One folder per stage package. The 40 ST60X scripts share the Battle Nexus preview. STTEST has no independent package. |
| 03-Packages | Complete LPAC copies, individual RenderWare objects and every indexed texture occurrence in package order. Includes menus, database drawings, ride and Enbu variants, area maps and common resources. |
| 04-Images | One full PNG for each distinct indexed native image. |
| 05-Overrides | Current loose project sheets, artwork and HUD images under their original relative names. |
| 06-Reference | CSV indexes, checksums and design notes. ImageSources.json at the workshop root records archived frames and atlas coordinates. |
| 07-Edition-v1.0.6 | Separate Blender study, edition cards, five material sheets and 167 adjusted LPAC copies. See the [visual guide](visual-style.md) for reproduction. |

## Choosing an editable file

1. Open a character or map page and inspect Preview.png and any Views. A capture shows the model in a particular build. It does not contain geometry. A portrait sheet can contain multiple drawings. The first four portrait previews preserve the original database pixel dimensions before the game adjusts aspect ratio.
2. Use Models for RenderWare clumps (.dff) and worlds (.bsp). Some meshes describe collision or camera boundaries. Native materials, animation, effects and scripts can depend on other records in the LPAC or on shared packages. Use tools compatible with the original RenderWare format.
3. For an image change, work on a copy in Textures or 05-Overrides. Preserve dimensions, alpha, palette constraints and atlas boundaries. Find its package, set, original byte range and hash in Textures.csv. WorkingCopies.csv traces each owner copy back to its package copy. Models.csv records geometry offsets. The numeric prefix on owner files identifies the package in Packages.csv.
4. Player folders include the matching ride, Enbu and database packages where available. A stage-based fighter includes rig-specific objects and texture sets. Its complete stage LPAC also contains unrelated scenery and other actors. Use the complete package gallery for shared assets. Extra Utrom models have a texture sample in place of a Training portrait.
5. The workshop is separate from runtime data. Edits do not propagate between folders or appear in the game automatically. Keep the DATs, saves and source archives intact. Verify any later import against the relevant runtime loader and test in an isolated installation.

## Rebuilding from this local audit

Run from the repository root with Node.js 22.16 or later and Windows PowerShell 5.1. Use the matching PC DATs, three loose Common LPACs, remaster CSV and entity files, local UltraAudit/qhdart tables, archives/previews.zip and its CSV, build/roster-results BMPs, and current project images. These inputs are local and may be absent from another checkout. The exporter checks this specific audit layout and stops on mismatches.

```powershell
node scripts/assets/workshop.cjs
node scripts/assets/workshop.cjs --verify
node scripts/assets/workshop-guides.cjs --check
```

For a previous export that lacks local READMEs, run `node scripts/assets/workshop-guides.cjs`. It reads the existing CSVs and matching entity records. It adds missing guides and the local browser index, refusing to replace different content. New exports include this step automatically. The image and package snapshot remains independent of the generated documentation.

An optional argument to the first command names the original design text file to include. The exporter stages under build, verifies the files and links, then publishes locally to a new AssetWorkshop directory. It refuses to overwrite an existing workshop. Preserve edited copies elsewhere before rebuilding. Verification compares against the exported snapshot and will flag later edits. The generated library is excluded from Git and the runtime inventory.
