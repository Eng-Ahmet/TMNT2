# Phase one audit | TMNT 2 Battle Nexus

23 December 2026 • Local Windows build • main at b1091f9 with local edits

This historical report records the paths, tools and approval status of that session. Consult the current [Windows guide](../../../rules/windows.md) before reusing commands. Phase1 ZIP backups now reside inside archives/previews.zip.

## Executive decision

**VERIFIED.** The installed expansion ran. Hun appeared in selection and Shredder carried his sword inside TCRI. After the user took control, observation continued through the window and log without interfering. P1 motions appeared for all four fighters. The recommendation was to retain the engine and compare Shredder’s edges with identical lighting and camera before changing textures. No graphical enhancement had yet been applied.

[Session evidence](../../../../Phase1/session.txt) · [Inventory](../../../../Phase1/inventory.csv) · [Inventory tool](../../../../Phase1/inventory.py) · Backup entry `Phase1/baseline.zip`

## 1. Working state and protection

- **VERIFIED.** The checkout was C:/Users/ahahm/Desktop/TMNT/tmnt2. Known references were main, origin/main and upstream/master. No network fetch took place. Read-only Git commands used a path exception because the folder owner differed from the executing account.
- **VERIFIED.** There were 39 modified files plus untracked ExpansionAIController.hpp and ExpansionCombatSystem.hpp. Recovery requires both headers. The audit counted 1,371 src files including 632 cpp and 680 hpp files and reviewed .agent documentation and relevant loader, rendering and player paths.
- **VERIFIED.** baseline.zip stored 1,947 working files including game, saves, sources, vendor and documentation. Every copy matched the source by SHA-256. It excluded .git, build and bin and included the runtime matching Release. Extract to a separate empty directory and compare selected files before restoration. A same-disk backup cannot protect against disk failure.
- **VERIFIED.** TMNT.DAT SHA-256 was `CADAE3CEA3AD60A1F61ACF4984F47ADB15EFCCC880FE82C254B332196CAA04B2`. The game files matched the backup during testing. TMNT2_original.exe differed from the active executable and lacked independent provenance verification.

## 2. Launch test

**VERIFIED.** Phase1/test/TMNT2.exe ran with `-wnd -noeval -dbg` and isolated saves and settings at 1280×720. Original settings stayed at 2560×1440, 32-bit color. A black screen at OP_TMNT2.sfd preceded the menu, TCRI and combat. TMNT2V00 through TMNT2V05 were empty and optional streaming audio was absent. **UNVERIFIED.** The wait could not be attributed to the empty files.

| Fighter | ID | Common/Stage source | AFS index from zero | Texture | Sample P1 motions |
|---|---|---|---:|---|---|
| Shredder | enemy090 | ST58OB1.lpac | 88 | s_shr | Walk, A, AA, C, Nage1 |
| Usagi | enemy085 | ST60X_D09.lpac | 128 | usagi_tx | J1, J2, J3, JAttack |
| Elite Guard | enemy076 | ST52FB.lpac | 79 | foot_elt | Run, AAC, G1 |
| Hun | enemy083 | ST56NB.lpac | 86 | hun | Run, C, Idle |

**PARTIALLY VERIFIED.** Logs confirm loading and motion changes. Damage accuracy, full abilities, simultaneous four-player play, ride stages and ending scenes remained untested. Visible motion alone cannot validate collision.

## 3. Architecture and dependencies

**VERIFIED.** CMake used Visual Studio 18 2026, Win32, RenderWare 3.7 and D3D9. dumpbin identified x86. Debug, Release, cri, rwsdk37, sdl3 and gl4es directories existed. Presets covered VS2015 through VS2022 and Web. win_vs2026 was locally configured. game/TMNT2.exe matched bin/win/d3d9/release/TMNT2.exe. **UNVERIFIED.** There was no fresh build. The proposed isolated build command was `cmake --build build/win_vs2026 --config Release --target TMNT2`. The launcher was skipped because it copies into game.

**VERIFIED.** PlayerID.hpp declared twelve fighters. PlayerCharacter.cpp constructed the four additions from separate ConcretePlayerCharacter files. Shredder retained ID_HOMELANDER. GameLoader.cpp called CDataLoader::RegistEntityOnly and DataLoaderFromBinary.cpp filtered character and effect resources without replacing the active map with the boss map. Guard included enemy092 and a common_ef dependency. The rendering experiment should leave Character.cpp, motion mapping, CarryConfig.hpp, Magic.cpp, EnemyCharacter.cpp and energy logic unchanged.

## 4. Assets and stages

**VERIFIED.** TMNT.DAT measured about 502,067,200 bytes. The AFS signature and 237 entries were read. Signature and alignment checks confirmed boundaries for 228 LPAC packages. One font and eight data files remained. The index contained 15,858 records, including 1,018 texture dictionaries, 1,002 additional dictionaries, 1,000 regular models, 344 Toon models, 8,664 motions and 711 MAP_MODEL entries. Counts include duplicates.

**VERIFIED.** Each listed texture was 256×256, 8-bit indexed with 256 colors. Guard and clone textures in ST52FB matched. CSV dimensions refer to the first image when the dictionary header is readable. Empty cells indicate unread dimensions. Paths came from fname_na_common.txt. The AFS:chunk key distinguishes repeated names. Indexing did not decode every model or establish repacking support.

**VERIFIED.** ST58OB1 held 93 records including 7 MAP_MODEL, 3 MODEL_BSP, a camera, MAP_INFO, two GIMMICK and 32 motions. Shredder came from this package while the visible scene was TCRI. Distinguish the source package from the active stage.

## 5. Tools and integration

| Status | Tool | Evidence and limits |
|---|---|---|
| VERIFIED | Codex, Computer Use, PowerShell 7.7.0 | Local reads, isolated launch and window observation. Subscription unchecked. |
| VERIFIED | Git 2.56.1, CMake 4.4.4 | Status, branches and presets |
| PARTIALLY VERIFIED | VS Community 2026, MSVC 14.44 and 14.52 | Compilers present, cl executed and dumpbin inspected headers. Linking untested. |
| VERIFIED | Bundled Codex Python 3.12.16 | afsview.py --print, lpacview types and JPG sizes via Pillow. NumPy visible. PATH python pointed to WindowsApps. |
| PARTIALLY VERIFIED | scripts/afsview, lpacview and sdcut | Extraction, repacking and sound commands available. Round-trip equivalence and skeleton export untested. |
| PARTIALLY VERIFIED | Ghidra 12.2, OpenJDK 25.0.5.1 | C:/ghidra/ghidra_12.2_PUBLIC/support/analyzeHeadless.bat existed. Only version and java -version checked. No project analysis. |
| VERIFIED | NVIDIA RTX 5070 Ti | nvidia-smi reported 16,303 MiB, driver 610.88, Compute Capability 12.0 and driver-level CUDA 13.3 support |
| NOT AVAILABLE | nvcc, torch, cv2, sam3, sam2, ultralytics, bpy | Absent from inspected paths or Python environment. PyTorch CUDA untested. |
| NOT AVAILABLE | Blender, Unity Hub/Editor, RenderDoc | Absent from checked locations, registry and paths. Portable installs elsewhere remained possible. |

**VERIFIED in the audit.** The [RenderDoc support table](https://github.com/baldurk/renderdoc#api-support) did not list direct D3D9 capture. Start with engine measurements and matched screenshots. **UNVERIFIED.** No successful Blender Toon/UV import or animated round trip. The first test could use the existing engine.

## 6. Clarity and proposed work

1. **VERIFIED.** Sword diagonals and armor edges showed aliasing. TextureManager.cpp selected linear filtering. At that revision PCGraphicsDevice.cpp did not explicitly request windowed MSAA. GraphicsDevice.cpp might restrict actual dimensions. Settings alone cannot confirm them.
2. **UNVERIFIED, low effort.** Repeat TCRI at 2560×1440 in isolation and log the actual framebuffer. Match pose, distance and display size. Measure mean and 95th percentile frame times across three 30-second runs. If aliasing persists, try 2× then 4× MSAA with capability checks and automatic fallback.
3. **UNVERIFIED, medium effort.** Embedded portraits measured 128×256. Shredder and Hun sources were 756×1344, Usagi and Guard 864×1152. Test one 256×512 portrait from the higher-resolution source with correct crop, alpha and label. Test armor separately at 512×512 and inspect UV seams and moving lines. Upscaling alone cannot guarantee detail.
4. **UNVERIFIED, high effort.** Separate extracted, generated and modified data from game. Extend the index using SQLite with source hash, dependencies, state, preview and revision. Read through Python and inspect with OpenCV. Restrict SAM to 2D masks. Verify scale, bones and UV preservation before adopting Blender. Test switching, carrying, throwing, camera, collision and enemy092 before generalizing.
5. **Rollback.** Keep experiments isolated. Disable them on interface or motion defects or performance regression. Restart from the matching baseline and preserve the original archive.

## 7. Historical optional commands

**Approval status at the time.** No applications were installed. Free space was about 13.1 GiB. Reindexing needed no installation. These examples originally ran from the TMNT parent directory. The first two lines refresh the CSV. Subsequent lines were optional proposals for a later phase.

```powershell
$python = 'C:/Users/ahahm/.cache/codex-runtimes/codex-primary-runtime/dependencies/python/python.exe'
& $python -B Phase1/inventory.py
& $python -m venv Phase1/vision
& ./Phase1/vision/Scripts/python.exe -m pip install opencv-python
& ./Phase1/vision/Scripts/python.exe -c "import cv2; print(cv2.__version__)"
```

The report proposed checking free space and obtaining approval before an isolated GPU test with a pair from the [PyTorch version guide](https://pytorch.org/get-started/previous-versions/). This was separate from SAM requirements.

```powershell
& $python -m venv Phase1/gpu
& ./Phase1/gpu/Scripts/python.exe -m pip install torch==2.7.1 torchvision==0.22.1 --index-url https://download.pytorch.org/whl/cu128
& ./Phase1/gpu/Scripts/python.exe -c "import torch; print(torch.cuda.get_device_name(0), torch.ones(4,device='cuda').sum().item())"
```

Model and Blender downloads were deferred pending need, capacity and compatibility with Windows 10 Pro 22H2 build 19045. The immediate priority was comparing Shredder in one scene with combat behavior held constant.
