# Build, Debugging, Portraits & Remaining Notes

## Build & Run Workflow
- Follow the [Windows guide](windows.md) to validate the cache and build Release.
- **Output Binary:** `bin\win\d3d9\release\TMNT2.exe`
- **Runtime Game Directory (gitignored):** `game\` (holds the original PC `TMNT.DAT`, `TMNTE.DAT`, `WaveData.bin`, `SeData.bin`, `TrSeData.bin`, `TMNT2V00..05.DAT`, `TMNT2.ini`, `tmntsave.dat`, and `TMNT2_original.exe`).
- **Launch Script:** `run_tmnt2.bat`
  - Uses relative paths from the repository root (`%~dp0`).
  - Backs up original `TMNT2.exe` once to `game\TMNT2_original.exe`.
  - Copies newly built `bin\win\d3d9\release\TMNT2.exe` into `game\TMNT2_HD.exe`.
  - Launches `game\TMNT2_HD.exe -wnd -noeval -dbg -desktop -msaa4 -detail2x -sharp`. Use [LAN](lan.md) for two local renderers. Use `run_tmnt2.bat noaa` to skip MSAA. Desktop-sized windows are borderless. Check [DBG][Video] for the actual D3D9 surface.

## Live Debug Console & Log File (`-dbg`)
- Passing `-dbg` enables `CPCDebug::Initialize()` even in `Release` builds (`src/System/PC/main.cpp`).
- Opens a live Win32 console window alongside the game AND tees all `OUTPUT(...)` logs to `game\tmnt2_debug.log` using `_fsopen(..., "w", _SH_DENYNO)` (`src/System/PC/PCDebug.cpp`) so the log can be inspected while the game is running.
- Key runtime diagnostics logged:
  - `[DBG][GameLoader]` — Confirms which custom boss `.lpac` and entity ID were queued.
  - `[DBG][MagicManager]` — Reports immediately if a requested magic name is missing from the loaded magic pool.
- **Crash Triage:** If a crash occurs, inspect Windows Event Viewer (`Application` log, Event ID `1000`) for `Fault offset`, add ImageBase `0x00400000`, and disassemble with MSVC `dumpbin /DISASM /RANGE:... TMNT2.exe`.

## Character Select & Portrait Assets
- **Source Portraits:** `data\portraits\`
  - `shredder.jpg`
  - `usagi.jpg`
  - `elite_guard.jpg`
  - `hun.jpg`
- **Embedded Runtime Texture Data:**
  - `src/Game/Sequence/Menu/ShredderPortraitData.hpp` — `s_auCustomPortraitsBGRA[4][128 * 256]` (D3D9 `rwRASTERFORMAT8888`, flood-filled alpha background).
  - `src/Game/Sequence/Menu/CustomCharSelectData.hpp` — `s_auCustomTurnBGRA[4][128 * 256]` (colored tilted turn ribbons 1–4) and `s_auCustomNameBGRA[4][128 * 16]` (stylized top name plates).
  - `src/Game/Sequence/Result/ResultFaceData.hpp` — result screen face icons.
  - Loaded via `RwRasterCreate` + `RwTextureCreate` in `CPlayerSelectWorkPool::Setting()` and destroyed cleanly in `Detach()`.

## Known Limitations
- **Ride Stages & Enbu Cinematics:** Enemy boss rigs do not have dedicated `ride/*.lpac` or `enbu/*.lpac` archives in `TMNT.DAT`; `RidePlayerLoadInfo.cpp`, `EnbuLoadInfo.cpp`, and `EnbuProc.cpp` safely fall back to base player assets so these sequences never crash.
- **Missing Audio Streams:** If `strbgm.vas` or `voice0.bin`–`voice3.bin` are not present in `game/`, `SdLoader.cpp` safely returns `0` instead of crashing (music/voice playback requires those original files).
