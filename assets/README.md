# Project artwork and editable library

[Project home](../README.md) · [Local browser](index.html) · [Asset workflow](../.agent/rules/asset-workshop.md) · [Source handbook](../.agent/skills/tmnt-maintenance/references/project/tree/assets/README.md)

Open `assets/index.html` directly from the project folder. Use the tabs to browse characters, model views, stages, packages and distinct textures without starting the game or a server. Select an image for a larger view, **Gallery** for the files, **README** for the local record or **Folder** for the directory. Search one category at a time. Try `enemy002`, `ST01T` or `stage/st60x_a01`.

## Where each file lives

All paths below start at the project root. The full local workshop stays alongside `assets`. The library browser points to the same working files from inside the project.

| Task | Local path |
| --- | --- |
| Browse all working folders | `AssetWorkshop/README.md` |
| Find Leonardo's source sheets and views | `AssetWorkshop/01-Characters/Player/00-LEONARDO/` |
| Find the sword ninja's model, textures and package copies | `AssetWorkshop/01-Characters/Enemy/13-FOOT_NINJA_SWORD/` |
| Find the Warehouse stage | `AssetWorkshop/02-Maps/ST01T-WAREHOUSE/` |
| Inspect the Warehouse package with all its resources | `AssetWorkshop/03-Packages/stage/st01t/` |
| Find the 2,982 distinct PNGs | `AssetWorkshop/04-Images/` |
| Review loose project image copies | `AssetWorkshop/05-Overrides/` |
| Match the 10,322 texture uses to their original offsets | `AssetWorkshop/06-Reference/Textures.csv` |

A character or stage can reference a shared package. Follow the local README to its **LPAC** source, **Models** for RenderWare DFF and BSP records, and **Textures** for extracted PNGs. The **Views** folder contains captures of a rendered character. A screenshot cannot replace a rig or an animation. Motion names in a character record help locate native package content.

## Runtime art

Windows v1.0.6 embeds [twelve cards](portraits/edition/) and [five material sheets and the LPAC table](materials/edition/) in the executable. The [studio guide](../.agent/rules/visual-style.md) describes the template, Blender project and package verification. Open `AssetWorkshop/07-Edition-v1.0.6/` on the development PC for the separately versioned edition files. Older loose originals remain available as sources and fallbacks.

| Folder | What the game reads |
| --- | --- |
| [Training sheets](training/) | Arena and fighter atlas cells indexed in Training order |
| [Portraits](portraits/) | Selection drawings, paired cards and expansion portraits |
| [Materials](materials/) | Shared character and world surface sheets |
| [HD sprites](hd/) | Replacement meters, counters, icons and pickups |
| [Source portraits](../data/portraits/) | Source JPEGs used when preparing expansion artwork |

## Example change

1. Open the **Characters** tab and search for `enemy002`. Inspect the rig, stage list and motion keys in its folder README.
2. Select a texture link and follow its shared reference. Check the texture set, source package and pixel dimensions.
3. Save a separate editable version. Files inside the workshop have independent copies. A change to one occurrence does not propagate automatically.
4. Before integration, identify the appropriate loading route in the [texture system](../.agent/skills/tmnt-maintenance/references/project/tree/src/Game/System/Texture/README.md). Check a live render and another actor sharing the resource.

The local library is excluded from Git, the setup payload and the runtime image bundle. A source-only checkout contains the guides and browser page. Generating the full library requires the audited local inputs listed in the [workshop guide](../.agent/rules/asset-workshop.md).
