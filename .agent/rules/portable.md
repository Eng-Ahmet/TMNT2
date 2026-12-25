# Windows portable build and optional installation

Use [pack-full.ps1](../../scripts/pack-full.ps1) to prepare a private copy for another Windows x64 PC. Keep the ZIP and its extracted files out of source control. The older [LAN update](../../scripts/pack-lan.ps1) omits retail assets and cannot install the game by itself.

For a single personal EXE or the code update for GitHub Releases, use [GitHub setup](github-setup.md).

## Play or install

Extract the entire ZIP into a writable folder. Run `run_tmnt2.bat` there or open `Setup.exe` to install a separate copy. The English and Arabic setup program uses the Windows .NET Framework, verifies the embedded file list, offers a new folder under the current user's local application data and optionally adds Desktop and Start menu shortcuts. It runs without elevation. A fresh destination is required to avoid overwriting local progress. The installation has no dependency on the extracted copy. During installation, a missing or damaged image bundle is fetched from GitHub and verified in the new folder. The launcher restores missing images from its bundled archive. Keep the game folder, both launchers and their relative paths together.

Once installed, [the launcher](../../scripts/installer/Play.cs) is available as `TMNT2.exe` beside `run_tmnt2.bat`. The desktop shortcut and Play button start that launcher. Setup also deploys the verified game executable to `game/TMNT2_HD.exe`. Launch from the installation root so the normal startup check, image recovery, desktop fullscreen and multiplayer options apply. Installation prepares QHD defaults for manual video mode selection and copies available movies. The separate `--verify` command still checks every packaged file against its original digest.

All players need matching builds. See [LAN](lan.md) for automatic discovery and [online](online.md) for optional streaming. No firewall rules are installed. The installer skips personal saves and logs. A separate copy starts with fresh progress. LAN shares the host's story record and writes checkpoints under `game/coop` on each PC.

## Build a package

1. Rebuild [Windows Release](windows.md) and [the two network helpers](../../scripts/build-online.ps1). Check that the release directory contains both `tmnt-lan.exe` and `tmnt-session.exe`. Check [the region](regions.md). This package uses the NA data set.
2. Keep the runtime image bundle in sync with the current art. The packer checks each image against the archive. Follow the [archive workflow](project-overview.md) when rebuilding images.
3. Run the following in Windows PowerShell from the repository root. The optional `-RuntimeDll` takes the x64 Visual C++ redistributable version of vcruntime140.dll. By default the script looks in the installed Visual Studio redistributable tree. The game itself uses the x86 static runtime.

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File scripts/pack-full.ps1
```

The script compiles [GameSetup.cs](../../scripts/installer/GameSetup.cs) with an [asInvoker manifest](../../scripts/installer/Setup.manifest) and an embedded SHA-256 list. The list checks file integrity and does not authenticate the publisher. The packer verifies the ZIP before publishing it under `build/TMNT2-Full-QHD.zip`. Use a new relative `-Output` path to retain prior packages.

The payload includes the active Release executable, network helpers, the x64 runtime DLL, launch scripts, settings, images and available game data. This installation has six empty video DAT volumes. The optional music and voice files are absent. Packaging retains those limitations. The packer does not include backup executables, source, personal saves, logs, audit archives or material outside the runtime list.

## Verify the ZIP

On a clean extraction, run `Setup.exe --verify` and inspect the exit code. Use `Setup.exe --install "D:\path to a new folder"` for a test installation without shortcuts. Wait for the process to finish. Exit code 0 indicates success. A repeat at an existing target should fail without changing its contents. Open the regular launcher in each copy to deploy the game. Check that the screen and framebuffer match the selected desktop and the main menu loads.

For an isolated two-player replay, use separate test roots at `build/full-qa/Portable copy/UltraAudit` and `build/full-qa/Installed copy/UltraAudit`. The [test](../../scripts/qa/lan.mjs) uses each packaged helper and the same installation fingerprint as the regular launcher. Close both games before the replay. Run `node scripts/qa/lan.mjs --full` and `node scripts/qa/lan.mjs --full --story`. For the co-op package, use the same structure under `build/coop-qa` and run the following checks on clean test installations.

```powershell
node scripts/qa/lan.mjs --bundle --story --fresh
node scripts/qa/lan.mjs --bundle --story --resume --swap
node scripts/qa/lan.mjs --bundle
node scripts/qa/lan.mjs --bundle --roster
node scripts/qa/lan.mjs --bundle --race
```

The second run changes the host to the previous guest. Set `TMNT_QA_BUNDLE_ROOT` to the parent of the Portable copy and Installed copy folders to check a different pair. Roster mode first attempts a duplicate, then selects a different ninja using the guest controller. These checks use loopback and cannot measure physical LAN performance.
