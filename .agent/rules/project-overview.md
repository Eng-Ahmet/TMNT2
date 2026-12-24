# TMNT 2: Battle Nexus — Expanded Edition (PC)

<p float="left">
<img src="../../docs/screenshots/gameplay-1.png" width="250"/>
<img src="../../docs/screenshots/gameplay-3.png" width="250"/>
<img src="../../docs/screenshots/gameplay-2.png" width="250"/>
</p>

PC reimplementation and playable-character expansion of **Teenage Mutant Ninja Turtles 2: Battle Nexus (2004)**, built with C++11, CMake, and RenderWare 3.7 (Direct3D 9).

## Playable Expansion Characters
In addition to the 8 original playable characters (Leonardo, Raphael, Michelangelo, Donatello, Slashuur, Casey, Karai, Splinter), Page 3 of Character Select adds 4 playable boss/ally characters powered by their authentic models, skeletons, animations, and abilities loaded selectively from `TMNT.DAT`:

| Character | Rig (`TMNT.DAT`) | Specialization | Theme Color |
|---|---|---|---|
| **Shredder** | `enemy090` (`ST58OB1.lpac`) | Tech / Console hacking | Purple |
| **Miyamoto Usagi** | `enemy085` (`ST60X_D09.lpac`) | Samurai / Sword combos | Blue |
| **Elite Guard** | `enemy076` (`ST52FB.lpac`) | Agile Ninja / Bunshin clones & warp | Orange |
| **Hun** | `enemy083` (`ST56NB.lpac`) | Power / Heavy rock pushing & Wind Press | Red |

---

## Repository Structure
```text
tmnt2/
├── src/                  # C++ source code (engine, gameplay, menus, characters)
├── data/                 # Custom source portraits and auxiliary assets
├── cmake/                # CMake modules & macros
├── vendor/               # RenderWare 3.7 SDK, CRIWARE SDK, SDL3, GL4ES
├── scripts/              # Asset inspection and audio/AFS helper scripts
├── archives/             # Runtime image bundle and local preview archive
├── docs/screenshots/     # Project screenshots
├── build/                # CMake/Visual Studio build outputs (gitignored)
├── bin/                  # Compiled executables (gitignored)
├── game/                 # Unified runtime game directory (gitignored)
│   ├── TMNT.DAT          # Original PC game archive (read-only)
│   ├── TMNTE.DAT         # Original PC language archive (read-only)
│   ├── WaveData.bin      # Original sound banks (read-only)
│   ├── SeData.bin / TrSeData.bin
│   ├── TMNT2V00..05.DAT  # Original data volumes
│   ├── TMNT2.ini         # Game settings
│   ├── tmntsave.dat      # Save data
│   ├── TMNT2_original.exe# Backup of original executable
│   ├── TMNT2_HD.exe      # Copied automatically by run_tmnt2.bat
│   └── tmnt2_debug.log   # Live debug telemetry when launched with -dbg
├── .agent/               # Architecture notes, combat audit, and modding rules
├── run_tmnt2.bat         # One-click deploy & launch script (uses .\game\)
├── CMakeLists.txt
└── CMakePresets.json
```

---

## Quick Start (Build & Run from One Folder)

### 1. Place Original Game Assets (One Time)
Copy the original PC version assets (`TMNT.DAT`, `TMNTE.DAT`, `WaveData.bin`, `SeData.bin`, `TrSeData.bin`, `TMNT2V00.DAT`–`TMNT2V05.DAT`, `TMNT2.ini`) into `tmnt2\game\`.
> `game/` is listed in `.gitignore` so proprietary game archives and save files are never committed to Git.

### 2. Build

Follow the [Windows build guide](windows.md) or the [Web build guide](web.md). Confirm the [region](regions.md) and verify that the build directory belongs to this checkout.

### 3. Run on Windows
Double-click or run:
```powershell
.\run_tmnt2.bat
```
This automatically copies `bin\win\d3d9\release\TMNT2.exe` into `game\TMNT2_HD.exe` and launches the game in windowed mode with live debug logging (`-wnd -noeval -dbg`, written to `game\tmnt2_debug.log`).

---

## Image recovery and maintenance

`run_tmnt2.bat` checks `archives/runtime-images.zip` before launch. It restores missing files only. Existing artwork, even if edited, stays untouched. The ZIP includes the runtime images, raw RGBA files, HD manifest and source portraits. Keep the original game data in `game/`.

Run these commands from the repository root in Windows PowerShell.

```powershell
# Restore missing images without starting the game
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/images.ps1 Ensure
# Refresh the bundle after editing art. The previous ZIP stays in a local .bak file.
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/images.ps1 Pack
# Restore only the source images needed by build-sprites.cjs
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/images.ps1 Previews -Prefix UltraAudit/Images/
# Restore the full local audit snapshot, including old ZIP backups (about 10.7 GB)
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/images.ps1 Previews
```

Keep `archives/previews.zip` and its checksum list `archives/previews.csv` together. Both are local and excluded from Git. Back them up before cleaning ignored files. Preview recovery skips existing files. Use a project-relative prefix with forward slashes to select a folder or filename.

Build utilities live in [scripts/build](../../scripts/build), the web server launcher in [scripts/web](../../scripts/web), and local audit launchers in `UltraAudit/scripts/`.

## 3rd Party Solutions Used
* RenderWare v3.7 — [rw37sdk](https://github.com/sigmaco/rwsdk-v3.7.0.2) / [rw37src](https://github.com/sigmaco/rwsrc-v37-pc/tree/28d591e92a75a2367ce1f1789eb6798035afd53c)
* Dwarf explorer — [dwex](https://github.com/sevaa/dwex)
* CRIWARE SDK — [crisdk](https://archive.org/details/cri-sdk)
* GL4ES — [gl4es](https://github.com/ptitseb/gl4es)
* SDL3 — [sdl](https://github.com/libsdl-org/SDL)
