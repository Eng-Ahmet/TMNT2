# Windows setup and GitHub Releases

## Choose a file

- Copy only `build/Installer/TMNT2-Setup.exe` to a second Windows x64 PC. This personal file contains the selected private build. It checks GitHub when the box is selected and can install its embedded copy when no public release is available. Clear the box to keep both LAN machines on the same offline build. Open the installed game from the English or Arabic setup window, the optional Desktop shortcut or `run_tmnt2.bat`. Keep this installer private.
- The [portable ZIP](portable.md) is another complete private distribution. Its included `Setup.exe` verifies the original offline manifest. Do not mix its files with a different build.
- `Setup-Online.exe` uses the retail folder containing `TMNT.DAT` or its parent. It detects data beside the installer or in the default installation locations. A single adjacent private game ZIP remains supported for compatibility. No manual ZIP download is required. On an empty PC use the private full installer.
- All three setup windows default to the Windows display language when Arabic and otherwise use English. The language selector changes only setup. Keep the game in English. [SetupImages.cs](../../scripts/installer/SetupImages.cs) recovers missing or invalid image archives during folder installation. The public installer downloads the bundle from the release tag. The portable installer uses the repository main branch if recovery is needed. Both verify the compiled SHA-256 digest before publishing the installation. Verify-only mode reports missing files without changing the source.

The [public project page](../../README.md) includes English and Arabic setup instructions. Keep the mod credit separate from the original rights holders. [EditionBrand.cs](../../scripts/installer/EditionBrand.cs) provides the cover and project link in all three setup windows. The [Windows title](../../src/Game/Sequence/Menu/EditionTitle.inl) reads its mark from the executable, so older launchers can install it with the existing nine-file update. Run `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/branding.ps1` after replacing the [source artwork](../../docs/branding). Review the generated icons, RGBA resource and setup cover before packaging. Use numeric resource IDs without parentheses.

Both new installers create a fresh directory, preserve existing copies and exclude progress, logs and network credentials. They do not import personal saves. Installation requires 1 GiB free, the x64 .NET Framework and a writable local folder. The first launch restores the image archive.

## Prepare a release

Run in Windows PowerShell from the repository root with fresh output names. Build Windows Release and the LAN helpers first. The [full packer](../../scripts/pack-full.ps1) checks the executables and bundled images. The [online packer](../../scripts/pack-online.ps1) reads that ZIP, compiles the [installer](../../scripts/installer/OnlineSetup.cs) twice, and extracts the nine code files for publication. It makes no network requests.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/pack-full.ps1 -Output build/TMNT2-Skills-QHD.zip
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/pack-online.ps1 -Seed build/TMNT2-Skills-QHD.zip -Output build/Installer -Repository Eng-Ahmet/TMNT2
powershell -STA -NoProfile -ExecutionPolicy Bypass -File scripts/qa/setup-ui.ps1 -Folder build/Installer -Seed build/TMNT2-Skills-QHD.zip -Preview
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/qa/installer.ps1 -Folder build/Installer -Seed build/TMNT2-Skills-QHD.zip -Network
```

[Installer checks](../../scripts/qa/installer.ps1) run in new test folders. They verify offline installation and local overlay files, compare SHA-256 values and reject existing targets, modified files and unexpected paths. The optional network run uses the real latest-release endpoint and verifies automatic image retrieval from a folder with only game data. [Language checks](../../scripts/qa/setup-ui.ps1) switch both ways and verify that paths are preserved. A successful offline fallback alone cannot prove a live download.

## Automated releases and startup checks

[Windows game and update](../../.github/workflows/windows-release.yml) runs on pushes to main, pull requests to main, manual builds and version tags. It compiles the Win32 game, runs training assertions, tests the Rust helpers, compiles the online installer and checks the public ZIP. The CI path omits `-Seed` and reads [base hashes](../../scripts/installer/base.sha256) for compatible data. Build artifacts contain exactly `Setup-Online.exe`, `TMNT2-Update.zip` and `SHA256SUMS.txt`. Retail game data and saves stay off the runner. Run [update checks](../../scripts/qa/updates.ps1) after packaging.

Only push a version tag when the owner authorizes a release. Tag the tested commit with a new stable three-part version such as `v1.0.1` and push that tag. A separate write-enabled job checks the downloaded artifact and creates a [GitHub Release](https://github.com/Eng-Ahmet/TMNT2/releases). A main build alone does not change the live client. Use increasing versions. Never change the bytes behind an existing version. Keep the nine paths of the original bootstrapper compatible. A change to the base images or retail data needs an updated private package and matching base hashes.

[The launcher](../../run_tmnt2.bat) uses [the network script](../../scripts/lan.ps1) before deployment in all launch modes. It checks the [latest stable release](https://docs.github.com/en/rest/releases/releases#get-the-latest-release), skips an installed or older version, and verifies the expected asset URL, HTTPS redirects, byte count, SHA-256 digest and exact set of paths. The trust boundary is the release account. No separate publisher signature is present. The launcher never asks players for credentials.

Update files are staged under `build/updates`. After validation the launcher activates `current` and preserves the previous version for recovery. The root game folder, user progress and artwork are shared. If GitHub is unavailable the current verified copy or original installation remains playable. Set `TMNT2_LOCAL_BUILD=1` in a developer shell to run the local build directly for testing. Clear that variable before checking automatic updates. A client installed from an older ZIP without the startup check can use the current online installer once to import its compatible base data into a fresh folder. Keep the old folder for existing progress.
