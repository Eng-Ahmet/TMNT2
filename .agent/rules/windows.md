# Windows build and launch

Use the PC game files and a Win32 (x86) build. Install CMake 3.26 or newer, Visual Studio with C++11 and x86 tools, and the DirectX 9 SDK. Check that DXSDK_DIR points to the SDK. Use a CMake version that recognizes the installed Visual Studio generator.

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

After a successful build, confirm the new binary at `bin/win/d3d9/release/TMNT2.exe`. Follow the [runtime setup](project-overview.md). Run `.\run_tmnt2.bat` and inspect the new session in `game/tmnt2_debug.log`. Verify the affected behavior in the game. The launcher deploys to `game/TMNT2_HD.exe` and accepts one optional argument, `native` for original texture rendering or `noaa` to omit MSAA.

For direct execution, run from the game directory or supply the asset location with `-afspath=PATH`. Use `-wnd` for windowed mode, `-noeval` to hide the evaluation logo, and `-lang=LOCALE` for an EU language (en, fr, de, es or it).
