# Build, Debugging, Portraits & Remaining Notes

## Build & Run Workflow
- **CMake Build Directory:** `c:\Users\ahahm\Desktop\TMNT\tmnt2\build\win_vs2026`
- **Build Command (Release):**
  ```powershell
  cmake --build "c:\Users\ahahm\Desktop\TMNT\tmnt2\build\win_vs2026" --config Release --target TMNT2
  ```
- **Output Binary:** `c:\Users\ahahm\Desktop\TMNT\tmnt2\bin\win\d3d9\release\TMNT2.exe`
- **Launch Script:** `c:\Users\ahahm\Desktop\TMNT\tmnt2\run_tmnt2.bat`
  - Backs up original `TMNT2.exe` once to `TMNT2_original.exe`.
  - Copies newly built `TMNT2.exe` into `Game Files\`.
  - Launches `TMNT2.exe -wnd -noeval -dbg`.

## Live Debug Console & Log File (`-dbg`)
- Passing `-dbg` enables `CPCDebug::Initialize()` even in `Release` builds (`src/System/PC/main.cpp`).
- Opens a live Win32 console window alongside the game AND tees all `OUTPUT(...)` logs to `Game Files\tmnt2_debug.log` using `_fsopen(..., "w", _SH_DENYNO)` (`src/System/PC/PCDebug.cpp`) so the log can be inspected while the game is running.
- Key runtime diagnostics logged:
  - `[DBG][GameLoader]` — Confirms which custom boss `.lpac` and entity ID were queued.
  - `[DBG][MagicManager]` — Reports immediately if a requested magic name is missing from the loaded magic pool.
- **Crash Triage:** If a crash occurs, inspect Windows Event Viewer (`Application` log, Event ID `1000`) for `Fault offset`, add ImageBase `0x00400000`, and disassemble with MSVC `dumpbin /DISASM /RANGE:... TMNT2.exe`.

## Character Portrait Assets
- **Source Portraits:** `c:\Users\ahahm\Desktop\TMNT\tmnt2\data\portraits\`
  - `shredder.jpg`
  - `usagi.jpg`
  - `elite_guard.jpg`
  - `hun.jpg`
- **Embedded Runtime Texture Data:** `src/Game/Sequence/Menu/ShredderPortraitData.hpp`
  - Contains `s_auCustomPortraitsBGRA[4][128 * 256]` (D3D9 `rwRASTERFORMAT8888`, outer black background flood-filled to alpha `0`).
  - Loaded via `RwRasterCreate` + `RwTextureCreate` in `CPlayerSelectWorkPool::Setting()` and destroyed cleanly in `Detach()`.

## Known Limitations
- **Ride Stages & Enbu Cinematics:** Enemy boss rigs do not have dedicated `ride/*.lpac` or `enbu/*.lpac` archives in `TMNT.DAT`; `RidePlayerLoadInfo.cpp`, `EnbuLoadInfo.cpp`, and `EnbuProc.cpp` safely fall back to base player assets so these sequences never crash.
- **Missing Audio Streams:** If `strbgm.vas` or `voice0.bin`–`voice3.bin` are not present in `Game Files/`, `SdLoader.cpp` safely returns `0` instead of crashing (music/voice playback requires those original files).
