# Project handbook

[Project home](../../../../../README.md) · [Agent instructions](../../../../../AGENTS.md) · [Future plans](roadmap/README.md) · [Local asset guide](../../../../rules/asset-workshop.md)

This handbook mirrors the source tree. Its 136 directory chapters explain ownership, entry points and checks. The file indexes cover 2,199 project files outside this handbook. Ignored builds, retail archives, local artwork and saves have separate location notes.

## Start with a task

- [Open the offline art library](tree/AssetWorkshop/README.md) · `AssetWorkshop`
- [Trace character selection](tree/src/Game/Sequence/Menu/README.md) · `src/Game/Sequence/Menu`
- [Find fighter code](tree/src/Game/Component/Player/ConcretePlayerCharacter/README.md) · `src/Game/Component/Player/ConcretePlayerCharacter`
- [Identify an enemy](tree/src/Game/Component/Enemy/ConcreteEnemyCharacter/README.md) · `src/Game/Component/Enemy/ConcreteEnemyCharacter`
- [Trace a hit](tree/src/Game/System/Hit/README.md) · `src/Game/System/Hit`
- [Find a map](tree/src/Game/System/Map/README.md) · `src/Game/System/Map`
- [Check save paths](tree/src/System/PC/SaveLoad/README.md) · `src/System/PC/SaveLoad`
- [Debug LAN rooms](tree/online/src/README.md) · `online/src`
- [Diagnose setup](tree/scripts/installer/README.md) · `scripts/installer`
- [Choose a test](tree/scripts/qa/README.md) · `scripts/qa`

## Local file locations

| What you need | From the project root |
| --- | --- |
| Searchable local library | `assets/index.html` or `AssetWorkshop/index.html` |
| Actor, rig, portrait and model views | `AssetWorkshop/01-Characters/<role>/<slot-name>/` |
| Stage preview, models and script-specific resources | `AssetWorkshop/02-Maps/<stage-name>/` |
| Original package copies | `AssetWorkshop/03-Packages/` |
| Distinct extracted PNGs | `AssetWorkshop/04-Images/` |
| Copies of active image sources | `AssetWorkshop/05-Overrides/` |
| File hashes and archive offsets | `AssetWorkshop/06-Reference/` |
| Runtime replacement art and source portraits | `assets/` and `data/portraits/` |
| Game data and saved profiles | `game/` |

## How the parts fit

1. The installer verifies the payload and prepares a local shortcut. The Windows launcher checks for updates and starts the deployed executable.
2. Platform services open the game directory, initialize display, input and sound, then dispatch the active sequence.
3. The selected character and stage determine resource requests. The loader registers models, textures and motions before gameplay consumes them.
4. Actor states, action parameters and collision determine contact. Effects, sound and the HUD present the result.
5. Stage completion updates the applicable records. Training, campaign and LAN checkpoints have distinct persistence rules.

## Planned work

- [Asset identity and coverage](roadmap/01-asset-catalog/README.md)
- [Model, skeleton and motion inspection](roadmap/02-models-motion/README.md)
- [Training and fighter parity](roadmap/03-training/README.md)
- [World Builder prototype](roadmap/04-world-builder/README.md)
- [NYC Underground prototype](roadmap/05-nyc-underground/README.md)
- [Missions, awards and narrative](roadmap/06-missions/README.md)
- [Cooperative story and challenges](roadmap/07-lan/README.md)
- [Connecting additional regions](roadmap/08-world-expansion/README.md)
- [Compatibility, packaging and future release](roadmap/09-release/README.md)

## Directory chapters

### .agent

- [Project instructions and evidence](tree/.agent/README.md) · `.agent`
- [Engineering guides](tree/.agent/rules/README.md) · `.agent/rules`
- [Maintenance workflows](tree/.agent/skills/README.md) · `.agent/skills`
- [Selecting a maintenance procedure](tree/.agent/skills/tmnt-maintenance/README.md) · `.agent/skills/tmnt-maintenance`
- [Skill discovery metadata](tree/.agent/skills/tmnt-maintenance/agents/README.md) · `.agent/skills/tmnt-maintenance/agents`
- [Reports and design records](tree/.agent/skills/tmnt-maintenance/references/README.md) · `.agent/skills/tmnt-maintenance/references`

### .github

- [Repository automation](tree/.github/README.md) · `.github`
- [Windows build and release jobs](tree/.github/workflows/README.md) · `.github/workflows`

### Local working folders

- [Editable asset library](tree/AssetWorkshop/README.md) · `AssetWorkshop`
- [Historical local baseline](tree/Phase1/README.md) · `Phase1`
- [Built game outputs](tree/bin/README.md) · `bin`
- [Generated files and isolated tests](tree/build/README.md) · `build`
- [Local game installation](tree/game/README.md) · `game`

### Repository root

- [Repository entry points](tree/README.md) · `.`

### UltraAudit

- [Historical visual audit](tree/UltraAudit/README.md) · `UltraAudit`

### archives

- [Runtime image bundle](tree/archives/README.md) · `archives`

### assets

- [Runtime artwork](tree/assets/README.md) · `assets`
- [HD sprite replacements](tree/assets/hd/README.md) · `assets/hd`
- [Enemy health display](tree/assets/hd/gg_e_guage/README.md) · `assets/hd/gg_e_guage`
- [Player meter layers](tree/assets/hd/gg_guage/README.md) · `assets/hd/gg_guage`
- [Status icons and counters](tree/assets/hd/gg_status/README.md) · `assets/hd/gg_status`
- [Pickup artwork](tree/assets/hd/item/README.md) · `assets/hd/item`
- [Material sheets and quadrants](tree/assets/materials/README.md) · `assets/materials`
- [Edition texture detail and LPAC curves](tree/assets/materials/edition/README.md) · `assets/materials/edition`
- [Character selection images](tree/assets/portraits/README.md) · `assets/portraits`
- [Windows edition cards](tree/assets/portraits/edition/README.md) · `assets/portraits/edition`
- [Training selection atlases](tree/assets/training/README.md) · `assets/training`

### cmake

- [Platform and SDK selection](tree/cmake/README.md) · `cmake`

### data

- [Regional font metadata](tree/data/Common/Fonts/README.md) · `data/Common/Fonts`
- [Startup logo package](tree/data/Common/Menu/Logo/README.md) · `data/Common/Menu/Logo`
- [Auxiliary menu assets](tree/data/Common/Menu/README.md) · `data/Common/Menu`
- [Shared auxiliary resources](tree/data/Common/README.md) · `data/Common`
- [Touch interface package](tree/data/Common/Touch/README.md) · `data/Common/Touch`
- [Trial resource package](tree/data/Common/Trial/README.md) · `data/Common/Trial`
- [Source art and auxiliary game data](tree/data/README.md) · `data`
- [Expansion portrait sources](tree/data/portraits/README.md) · `data/portraits`

### docs

- [Public visuals and usage evidence](tree/docs/README.md) · `docs`
- [Edition artwork](tree/docs/branding/README.md) · `docs/branding`
- [Screenshots and installer examples](tree/docs/screenshots/README.md) · `docs/screenshots`

### online

- [Two multiplayer programs](tree/online/README.md) · `online`
- [Rooms, transport and remote play](tree/online/src/README.md) · `online/src`

### remaster

- [Inventory and cross references](tree/remaster/README.md) · `remaster`

### scripts

- [Build and packaging entry points](tree/scripts/README.md) · `scripts`
- [AFS archive lists](tree/scripts/afsview/README.md) · `scripts/afsview`
- [Image recovery and workshop export](tree/scripts/assets/README.md) · `scripts/assets`
- [Trial and web build wrappers](tree/scripts/build/README.md) · `scripts/build`
- [Combat and inventory diagnostics](tree/scripts/diagnostics/README.md) · `scripts/diagnostics`
- [Handbook maintenance](tree/scripts/docs/README.md) · `scripts/docs`
- [Installer, launcher and upgrading](tree/scripts/installer/README.md) · `scripts/installer`
- [LPAC chunk inspection](tree/scripts/lpacview/README.md) · `scripts/lpacview`
- [Automated scenario checks](tree/scripts/qa/README.md) · `scripts/qa`
- [Asset audits and generated reports](tree/scripts/remaster/README.md) · `scripts/remaster`
- [Trial sound metadata](tree/scripts/sdcut/README.md) · `scripts/sdcut`
- [Local web serving](tree/scripts/web/README.md) · `scripts/web`

### src/Game/Component

- [Combat and environmental effects](tree/src/Game/Component/Effect/README.md) · `src/Game/Component/Effect`
- [AI families and special cases](tree/src/Game/Component/Enemy/ConcreteAIModerator/README.md) · `src/Game/Component/Enemy/ConcreteAIModerator`
- [Numbered enemy implementations](tree/src/Game/Component/Enemy/ConcreteEnemyCharacter/README.md) · `src/Game/Component/Enemy/ConcreteEnemyCharacter`
- [Enemy actors and observers](tree/src/Game/Component/Enemy/README.md) · `src/Game/Component/Enemy`
- [Display, input and sound preferences](tree/src/Game/Component/GameData/Option/README.md) · `src/Game/Component/GameData/Option`
- [Game state and results](tree/src/Game/Component/GameData/README.md) · `src/Game/Component/GameData`
- [Persistent record families](tree/src/Game/Component/GameData/Record/README.md) · `src/Game/Component/GameData/Record`
- [Per-scene resource requests](tree/src/Game/Component/GameMain/LoadInfo/README.md) · `src/Game/Component/GameMain/LoadInfo`
- [Stage orchestration and Training](tree/src/Game/Component/GameMain/README.md) · `src/Game/Component/GameMain`
- [During-play HUD](tree/src/Game/Component/Gauge/README.md) · `src/Game/Component/Gauge`
- [Doors, hazards and interactive props](tree/src/Game/Component/Gimmick/ConcreteGimmick/README.md) · `src/Game/Component/Gimmick/ConcreteGimmick`
- [Prop movement and trajectories](tree/src/Game/Component/Gimmick/MoveStrategy/README.md) · `src/Game/Component/Gimmick/MoveStrategy`
- [Interactive world objects](tree/src/Game/Component/Gimmick/README.md) · `src/Game/Component/Gimmick`
- [Shared object helpers](tree/src/Game/Component/Gimmick/Utils/README.md) · `src/Game/Component/Gimmick/Utils`
- [Shared dialogs and message windows](tree/src/Game/Component/Menu/README.md) · `src/Game/Component/Menu`
- [Reusable character attachments](tree/src/Game/Component/Module/README.md) · `src/Game/Component/Module`
- [Character input translation](tree/src/Game/Component/Player/ConcreteManipulator/README.md) · `src/Game/Component/Player/ConcreteManipulator`
- [Fighter implementations and borrowing rigs](tree/src/Game/Component/Player/ConcretePlayerCharacter/README.md) · `src/Game/Component/Player/ConcretePlayerCharacter`
- [Attack, defense and movement states](tree/src/Game/Component/Player/ConcretePlayerStatus/README.md) · `src/Game/Component/Player/ConcretePlayerStatus`
- [Playable actors and state transitions](tree/src/Game/Component/Player/README.md) · `src/Game/Component/Player`
- [Gameplay components](tree/src/Game/Component/README.md) · `src/Game/Component`
- [Projectile identity and lifetime](tree/src/Game/Component/Shot/README.md) · `src/Game/Component/Shot`

### src/Game

- [Game registration and organization](tree/src/Game/README.md) · `src/Game`

### src/Game/Sequence

- [World selection and transitions](tree/src/Game/Sequence/Area/README.md) · `src/Game/Sequence/Area`
- [Home screen and hub state](tree/src/Game/Sequence/Home/README.md) · `src/Game/Sequence/Home`
- [Title, roster and profile screens](tree/src/Game/Sequence/Menu/README.md) · `src/Game/Sequence/Menu`
- [Tournament progression](tree/src/Game/Sequence/Nexus/README.md) · `src/Game/Sequence/Nexus`
- [Routing between scenes](tree/src/Game/Sequence/README.md) · `src/Game/Sequence`
- [Results, celebrations and ending screens](tree/src/Game/Sequence/Result/README.md) · `src/Game/Sequence/Result`
- [Vehicle courses and coin races](tree/src/Game/Sequence/Ride/README.md) · `src/Game/Sequence/Ride`
- [Save and load screen transitions](tree/src/Game/Sequence/SaveLoad/README.md) · `src/Game/Sequence/SaveLoad`
- [Normal stages and practice sessions](tree/src/Game/Sequence/Stage/README.md) · `src/Game/Sequence/Stage`
- [Developer-only scene probes](tree/src/Game/Sequence/Test/README.md) · `src/Game/Sequence/Test`

### src/Game/System

- [Animated menus and fonts](tree/src/Game/System/2d/README.md) · `src/Game/System/2d`
- [Base character and attack dispatch](tree/src/Game/System/Character/README.md) · `src/Game/System/Character`
- [Package requests and selective loading](tree/src/Game/System/DataLoader/README.md) · `src/Game/System/DataLoader`
- [Registration and object lifetime](tree/src/Game/System/GameObject/README.md) · `src/Game/System/GameObject`
- [Collision categories and combat contact](tree/src/Game/System/Hit/README.md) · `src/Game/System/Hit`
- [World geometry, camera and collision](tree/src/Game/System/Map/README.md) · `src/Game/System/Map`
- [Shared input, rendering and transition helpers](tree/src/Game/System/Misc/README.md) · `src/Game/System/Misc`
- [Clumps, skinning and toon rendering](tree/src/Game/System/Model/README.md) · `src/Game/System/Model`
- [Animation playback](tree/src/Game/System/Motion/README.md) · `src/Game/System/Motion`
- [Animation event data](tree/src/Game/System/MotionParameter/README.md) · `src/Game/System/MotionParameter`
- [Cutscene data and fallback](tree/src/Game/System/Movie/README.md) · `src/Game/System/Movie`
- [Trails, cloth and particles](tree/src/Game/System/Particle/README.md) · `src/Game/System/Particle`
- [Game services](tree/src/Game/System/README.md) · `src/Game/System`
- [Game profile format and flow](tree/src/Game/System/SaveLoad/README.md) · `src/Game/System/SaveLoad`
- [Game sound and voice selection](tree/src/Game/System/Sound/README.md) · `src/Game/System/Sound`
- [Game string identifiers](tree/src/Game/System/Text/README.md) · `src/Game/System/Text`
- [Texture loading and detail routing](tree/src/Game/System/Texture/README.md) · `src/Game/System/Texture`
- [Game utility primitives](tree/src/Game/System/Utils/README.md) · `src/Game/System/Utils`

### src

- [Runtime source tree](tree/src/README.md) · `src`

### src/System

- [File queues, names and archive tables](tree/src/System/Common/File/README.md) · `src/System/Common/File`
- [Sequence dispatch and messages](tree/src/System/Common/Process/README.md) · `src/System/Common/Process`
- [Shared runtime services](tree/src/System/Common/README.md) · `src/System/Common`
- [Shared save abstractions](tree/src/System/Common/SaveLoad/README.md) · `src/System/Common/SaveLoad`
- [DirectSound playback](tree/src/System/Common/Sound/Backend/DSound/README.md) · `src/System/Common/Sound/Backend/DSound`
- [OpenAL playback](tree/src/System/Common/Sound/Backend/OpenAL/README.md) · `src/System/Common/Sound/Backend/OpenAL`
- [Playback backend selection](tree/src/System/Common/Sound/Backend/README.md) · `src/System/Common/Sound/Backend`
- [Scheduling and timer adapters](tree/src/System/Common/Sound/Os/README.md) · `src/System/Common/Sound/Os`
- [Browser sound scheduling](tree/src/System/Common/Sound/Os/Web/README.md) · `src/System/Common/Sound/Os/Web`
- [Windows sound scheduling](tree/src/System/Common/Sound/Os/Win/README.md) · `src/System/Common/Sound/Os/Win`
- [Shared playback services](tree/src/System/Common/Sound/README.md) · `src/System/Common/Sound`
- [Windows resource access](tree/src/System/PC/File/README.md) · `src/System/PC/File`
- [Windows startup, display and controllers](tree/src/System/PC/README.md) · `src/System/PC`
- [Save files on Windows](tree/src/System/PC/SaveLoad/README.md) · `src/System/PC/SaveLoad`
- [Platform boundary](tree/src/System/README.md) · `src/System`
- [Web archive compatibility](tree/src/System/Web/Cri/README.md) · `src/System/Web/Cri`
- [Web middleware declarations](tree/src/System/Web/Cri/inc/README.md) · `src/System/Web/Cri/inc`
- [Web middleware implementation](tree/src/System/Web/Cri/src/README.md) · `src/System/Web/Cri/src`
- [Browser filesystem adapters](tree/src/System/Web/File/README.md) · `src/System/Web/File`
- [Browser launch page](tree/src/System/Web/Page/README.md) · `src/System/Web/Page`
- [Browser identity images](tree/src/System/Web/Page/img/README.md) · `src/System/Web/Page/img`
- [Browser bootstrap scripts](tree/src/System/Web/Page/js/README.md) · `src/System/Web/Page/js`
- [WebAssembly runtime](tree/src/System/Web/README.md) · `src/System/Web`
- [Profile persistence in the browser](tree/src/System/Web/SaveLoad/README.md) · `src/System/Web/SaveLoad`

### tests

- [Small regression programs](tree/tests/README.md) · `tests`

### vendor

- [Third-party dependencies](tree/vendor/README.md) · `vendor`
- [Native middleware dependencies](tree/vendor/cri/README.md) · `vendor/cri`
- [Graphics compatibility library](tree/vendor/gl4es/README.md) · `vendor/gl4es`
- [RenderWare SDK integration](tree/vendor/rwsdk37/README.md) · `vendor/rwsdk37`
- [SDL platform dependency](tree/vendor/sdl3/README.md) · `vendor/sdl3`

## Maintaining this handbook

Edit a chapter above its directory marker. From the repository root run `node scripts/docs/handbook.cjs` to refresh links and file indexes. Run `node scripts/docs/handbook.cjs --check` to check for drift without rewriting files. Changes to the tracked and unignored source tree affect the generated index.
