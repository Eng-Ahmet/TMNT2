# TMNT 2: Battle Nexus — Game Architecture

## High-Level Layers
- **`src/System/`** — Platform abstraction, RenderWare 3.7 D3D9 graphics device, Win32 input, CRIWARE ADX/AFS file & sound drivers (`SdLoader.cpp`, `SdCallback.cpp`), and debug console/file logging (`PCDebug.cpp`, `main.cpp`).
- **`src/Game/System/`** — Core engine managers:
  - `DataLoader/` — Reads `.lpac` binary packages from `TMNT.DAT` (AFS archive, 237 entries in NA PC build).
  - `Texture/TextureManager.cpp` — Manages RenderWare texture dictionaries (`TEXTURE_SET_NUM = 256`).
  - `Model/ModelManager.cpp` — Manages normal & toon clumps (`MODEL_CLUMP_NUM = 256`).
  - `Motion/MotionManager.cpp` & `MotionParameter/MotionParameterManager.cpp` — Manages animation sets (`32` sets, `768` animations) and motion hit/timing parameters (`MOTION_PACKAGE_NUM = 256`).
  - `Character/Character.cpp` — Base character entity: motion playback, hit-sphere dispatch (`UpdateCollisionParameterForAttack`), collision, and motion-name remapping.
  - `Hit/` — `CHitAttackData`, `CHitCatchData`, and `CHitAttackManager` for player/enemy/gimmick collision & damage.
- **`src/Game/Component/`** — Gameplay systems:
  - `Player/` — Playable character classes, state machine, statuses, and input manipulators.
  - `Enemy/` — Enemy/boss implementations (`ConcreteEnemyCharacter/`) and AI moderators (`ConcreteAIModerator/`).
  - `Effect/` — Particle effects (`EffectManager`) and combat magics (`MagicManager`, `MagicSetup`, `Magic`).
  - `GameMain/` — Stage/player/enemy loading (`GameLoader`, `LoadInfo/`), game state (`GameProperty`).
  - `Module/` — Reusable character modules (`AccumulateModule`, `CircleShadowModule`, `FootprintsModule`, `BandanaModule`, etc.).
- **`src/Game/Sequence/`** — Game flow state machines (`TitleSequence`, `CharacterSelectSequence`, `NormalStageSequence`, `RideStageSequence`, `EnbuSequence`, `ResultSequence`).

## Selective Entity Loading (`RegistEntityOnly`)
Original boss models and animations live inside stage `.lpac` files in `TMNT.DAT`. Loading a full stage `.lpac` during player loading would overwrite the active stage's map, camera, and gimmicks.

To solve this cleanly without modifying `TMNT.DAT`:
1. `CDataLoader::RegistEntityOnly(const char* fname, const char* pszEntityName)` tags a `COpenRequest` with an entity filter (e.g. `"enemy090"`).
2. `CDataLoaderFromBinary::Eval()` evaluates only:
   - `TEXTURE_DICTIONARY`, `MODEL_TOON`, `MODEL`, `MOTION_SET`, `MOTION`, and `MOTION_PARAMETER` chunks matching `pszEntityName` (plus `"enemy092"` when loading `"enemy076"` for Elite Guard's Bunshin clones).
   - Whitelisted boss `EFFECT` chunks and their paired `ADD_TEXTURE_DICTIONARY` (`common_ef`) chunks.
3. All `MAP_MODEL`, `MAP_INFO`, `GIMMICK`, `CAMERA`, and `ENEMY_PARAMETER` chunks are skipped.

## Sound & Missing-Stream Safety
- `SdLoader.cpp` guards `SdGetVoxFileLSN` / `SdGetVagFileLSN` and `SdGet*Position` / `SdGet*Size` against `nullptr` so the game runs cleanly even when optional streaming files (`strbgm.vas`, `voice0.bin`–`voice3.bin`) are absent from `Game Files/`.
