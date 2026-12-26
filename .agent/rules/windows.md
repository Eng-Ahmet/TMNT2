# Windows build and launch

Use the PC game files and a Win32 (x86) build. Install CMake 3.26 or newer, Visual Studio with C++11 and x86 tools, and the DirectX 9 SDK. Check that DXSDK_DIR points to the SDK. Use a CMake version that recognizes the installed Visual Studio generator.

## Multilingual installation paths

Keep paths supplied by Windows in UTF-16. The installer uses IShellLinkW for the shortcut path, working directory, launcher and icon. The game selects its working directory before starting the logger and middleware. Use PCPaths.hpp for module and command-line paths, wide profile and save APIs for files, and relative ASCII resource names for legacy middleware. Preserve the game manifest and quote paths in the batch launchers. Use literal paths for PowerShell filesystem operations.

Run the clean-install test from the GitHub setup guide with the matching package flavor. It uses a mixed Arabic, Japanese, Cyrillic and Latin installation name and a disposable desktop. Verify the shortcut target, working directory and repeated creation. The legacy test also includes a supplementary Unicode character during upgrade. From the isolated shortcut, check a fresh title log, resolution, minimize and restore. Keep existing folder length and reserved-character checks in the installer. Test a new save only in an isolated copy.

## Select the build directory

Run these checks from the repository root in PowerShell.

```powershell
Get-Location
cmake --list-presets
cmake --help | Select-String 'Visual Studio'
Get-ChildItem build/win_*/CMakeCache.txt | Select-String '^(CMAKE_HOME_DIRECTORY|CMAKE_GENERATOR|CMAKE_GENERATOR_PLATFORM|OPT_EU_BUILD):'
```

Reuse a cache only when its source path matches this checkout, its generator is installed, its platform is Win32 and its [region](regions.md) matches the assets. A copied build tree can refer to an older checkout. Leave that tree intact and configure in an unused directory. The following example uses Visual Studio 2026 and North American assets. Change OFF to ON for EU.

```powershell
cmake -S . -B build/win_vs2026_local -G "Visual Studio 18 2026" -A Win32 -DOPT_EU_BUILD=OFF
cmake --build build/win_vs2026_local --config Release --target TMNT2
```

For a matching existing build/win_vs2026 cache, use the build command with that directory. The project also provides vs2015, vs2017, vs2019 and vs2022 presets. For example, with Visual Studio 2022 installed and a clean or matching build/win_vs2022 directory, run the following.

```powershell
cmake --preset vs2022 -DOPT_EU_BUILD=OFF
cmake --build --preset vs2022-release
```

## Verify deployment

After a successful build, confirm the new binary at `bin/win/d3d9/release/TMNT2.exe`. Follow the [runtime setup](project-overview.md). Run `.\run_tmnt2.bat` and inspect the new session in `game/tmnt2_debug.log`. Verify the affected behavior in the game. The launcher deploys to `game/TMNT2_HD.exe` and enables native-resolution [GPU sharpening](../../src/System/PC/SharpPass.inl) with `-sharp`. Check `[Video] Rendering adapter` and `[Video] GPU native sharpening`. Use `soft` to bypass sharpening, `native` for original texture rendering without sharpening or `noaa` to omit MSAA. The spatial shader uses Direct3D 9 and does not implement DLSS.

The launcher also supports [direct LAN play](lan.md) through Multiplayer or the lan and online arguments. Use the stream argument for [streaming](online.md). Standard launches use `-desktop` for borderless fullscreen on the monitor under the pointer at startup. The primary monitor is the fallback. Monitor positions can be negative. Desktop mode uses one native resolution for that session and leaves INI settings untouched. Use `run_tmnt2.bat safe` or `TMNT2.exe --safe` without MSAA, sharpening or extra texture detail. The LAN helper inherits safe mode. Use `run_tmnt2.bat windowed` for the older INI mode selection or `run_tmnt2.bat qhd` for fixed 2560×1440 QA on a compatible display. Verify both the framebuffer and the D3D9 backbuffer in the new log. Texture detail and MSAA are separate from display resolution.

[Movie data checks](../../src/Game/System/Movie/MovieDataManager.cpp) skip a confirmed zero-byte movie volume when a loose movie file is unavailable. If an opening movie from a nonempty local archive produces no frames for five seconds, the PC build logs `[Video] Opening movie produced no frames` and continues to the title. This timeout applies to the preloaded intro only. It does not repair missing footage or skip story cutscenes.

For direct execution, run from the game directory or supply the asset location with `-afspath=PATH`. Use `-wnd` for windowed mode, `-noeval` to hide the evaluation logo, and `-lang=LOCALE` for an EU language (en, fr, de, es or it).

## Training replay

For the [QHD texture regression](../skills/tmnt-maintenance/references/remaster-progress.md#windows-qhd-lighting-and-material-pass), run the following in a Visual Studio x86 developer PowerShell at the repository root. The test reads the local NA archive using the inventory. Keep assertions enabled.

```powershell
New-Item -ItemType Directory -Force build/visual-pass | Out-Null
cl /nologo /std:c++17 /EHsc /O2 /Ivendor\rwsdk37\win\include\d3d9 /Isrc\Game\System\Texture /Fo:build\visual-pass\OfflineTextures.obj /Fe:build\visual-pass\OfflineTextures.exe tests\OfflineTextures.cpp gdiplus.lib
powershell.exe -NoProfile -ExecutionPolicy Bypass -File scripts/qa/roster-textures.ps1
```

Compile and run `tests/Training.cpp` with assertions enabled to check selection, cancellation, match damage, knockouts and resets. The game also supports an isolated Windows D3D9 replay. Use a disposable runtime with its own save under a path ending in `UltraAudit/game`, alongside a copy of the `assets` directory under `UltraAudit`. Keep the main runtime and its logs separate. If the test copy of `TMNT.DAT` has been removed after a run, restore that copy from the original as shown below. Leave existing test files intact.

From the repository root, for a prepared test directory, run the following command and keep the game window active.

```powershell
$test = (Resolve-Path build/training-test/UltraAudit/game).Path
if (!(Test-Path -LiteralPath "$test/TMNT.DAT")) { Copy-Item -LiteralPath game/TMNT.DAT -Destination "$test/TMNT.DAT" }
Copy-Item bin/win/d3d9/release/TMNT2.exe "$test/TMNT2_Test.exe"
Start-Process -FilePath "$test/TMNT2_Test.exe" -WorkingDirectory $test -ArgumentList "-wnd -noeval -dbg -qhd -msaa4 -detail2x -sceneqa -trainingqa" -Wait
```

Check `tmnt2_debug.log` and `training-*.bmp` in the test directory before the next run. The default replay selects Shredder against Hun. Append `-localqa` for Leonardo against a keyboard-controlled Raphael or `-thirdqa` for Elite Guard and his shadows against Usagi. Verify four menu steps, two fighters, the selected map, real attacks, reset and the return to title. Compare the save hashes before and after the replay.

The legacy automated replay exits through the title. In ordinary play, Esc returns to the training setup. Append `-catalogqa` to the isolated replay to inspect duplicate rejection, practice tools, a forced knockout and return to setup. Add `-viewerqa` for the motion viewer and `-heroqa` for the original fighter path. Use `-catalogqa -waveqa` for the isolated campaign gate and simulated 12-round challenge. The wave replay uses temporary progress and scripted KOs.

### CPU jumps and portrait replay

Append these switches to the isolated Training command above. Keep one log and capture directory per run. The switches require the existing `UltraAudit/game` path guard.

| Additional switches | Expected evidence |
| --- | --- |
| `-jumpqa -crateqa` | Select Leonardo and Raphael. Check the four transparent figures in `training-2-0268.bmp`. In Follow mode the CPU should stay grounded until the player jumps, follow a double jump and then climb the Warehouse crate. |
| `-jumpqa -crateqa -ninjaqa` | Inspect the sword ninja and the thumbnail row. Check for an unbroken silhouette and no black rectangle. The native rig should reach the crate using its own jump. |
| `-jumpqa -crateqa -bossqa -attackqa` | Shredder faces Hun in Attack mode. Check airborne attacks and the actual player hit log. |

Read the `[JumpQA]` lines to compare foot positions and vertical speed. At frame 300 the crate fixture places the player on the Warehouse crate and the CPU on the floor 4.1 units away. The fixture issues no CPU inputs. Inspect subsequent motion, height, contact and landing separately. Compare the save digest before and after each run. Run `-localqa` separately to check human control.

For a [full actor sweep](../../scripts/qa/entity-sweep.mjs), stage a disposable copy per worker under `build/roster-worker1/UltraAudit/game` through `build/roster-worker3/UltraAudit/game`. Name each test executable `TMNT_Roster.exe`. Use the same binary for every worker. Run from the repository root in PowerShell.

```powershell
New-Item -ItemType Directory -Force -Path build/roster-verified | Out-Null
Copy-Item -LiteralPath build/roster-worker1/UltraAudit/game/TMNT_Roster.exe -Destination build/roster-verified/TMNT2.exe
$env:TMNT_FULL_SWEEP='1'
node scripts/qa/entity-sweep.mjs
Remove-Item Env:TMNT_FULL_SWEEP
python scripts/remaster/roster-reports.py
```

Without the environment variable the sweep writes the extra-rig captures to `build/roster-results`. Use [the sheet workflow](../skills/tmnt-maintenance/references/CHARACTER_ARTWORK_AND_ANIMATION_REPORT.md) after inspecting those captures.

## Regenerate training previews

Prepare the isolated replay directory above. Run the test executable with `-wnd -noeval -dbg -native -sceneqa -trainingqa -mapqa` from that directory. Omit `-qhd` to capture 1280×720. The optional `map-start.txt` contains a zero-based resume index. Check for 68 distinct captures, two valid floor positions per map and a clean return. From the repository root run the following commands. Preserve any previous ZIP backup before running Pack.

```powershell
.\scripts\assets\training-maps.ps1
.\scripts\assets\images.ps1 Pack
.\scripts\assets\images.ps1 Ensure
```

Use `.\scripts\assets\training-maps.ps1 -RaceFrames build/coop-qa` after the arena sweep and before packing to refresh only the five race tiles. Supply one `track-<players>-<course>` directory per course with the host replay log named `game.log` and its QHD gameplay frame exported as `4-0430.png`. See [LAN replays](lan.md#verification-for-developers).

The [sheet builder](../../scripts/assets/training-maps.ps1) creates [one PNG](../../assets/training/maps.png) in catalog order. Keep the 8-column grid and tile size synchronized with the selection renderer. Test the menu with the sheet present and confirm that the normal campaign loader retains its stage modes.
