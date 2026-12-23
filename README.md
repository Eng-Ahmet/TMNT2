# TMNT 2: Battle Nexus — Expanded Edition (PC)

<p float="left">
<img src="scr1.png" width="250"/>
<img src="scr3.png" width="250"/>
<img src="scr2.png" width="250"/>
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
│   ├── TMNT2.exe         # Copied automatically by run_tmnt2.bat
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

### 2. Build (Windows / Visual Studio)
```powershell
cmake --build build\win_vs2026 --config Release --target TMNT2
```
*(See [README-build-win.md](README-build-win.md) for initial CMake preset generation and [README-build-web.md](README-build-web.md) for Web/Emscripten builds.)*

### 3. Run
Double-click or run:
```powershell
.\run_tmnt2.bat
```
This automatically copies `bin\win\d3d9\release\TMNT2.exe` into `game\TMNT2.exe` and launches the game in windowed mode with live debug logging (`-wnd -noeval -dbg`, written to `game\tmnt2_debug.log`).

---

## 3rd Party Solutions Used
* RenderWare v3.7 — [rw37sdk](https://github.com/sigmaco/rwsdk-v3.7.0.2) / [rw37src](https://github.com/sigmaco/rwsrc-v37-pc/tree/28d591e92a75a2367ce1f1789eb6798035afd53c)
* Dwarf explorer — [dwex](https://github.com/sevaa/dwex)
* CRIWARE SDK — [crisdk](https://archive.org/details/cri-sdk)
* GL4ES — [gl4es](https://github.com/ptitseb/gl4es)
* SDL3 — [sdl](https://github.com/libsdl-org/SDL)
