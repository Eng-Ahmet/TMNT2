# Windows setup and GitHub Releases

## Public installation

Download [Setup.exe](https://github.com/Eng-Ahmet/TMNT2/releases/latest/download/Setup.exe) on Windows x64. For a new installation, keep the suggested destination and choose Install. Internet setup retrieves the latest verified code update, the pinned [data release](https://github.com/Eng-Ahmet/TMNT2/releases/tag/data-v1) and the image archive at the stable code tag. The initial download requires an internet connection. No original folder or separate ZIP is required. The Play button and the default desktop shortcut start the installed `TMNT2.exe`.

The data release is separate from stable code tags. Keep it marked as a prerelease so it stays out of the startup update feed. [OnlineSetup.cs](../../scripts/installer/OnlineSetup.cs) pins its tag, size and digest. Use a new data tag for a new payload and review distribution permission before publication. Include only the exact game data allowlist. Keep personal files, logs, saves, other executables and credentials out. The current payload has six empty movie volumes and lacks optional voice and music packs.

## Local packaging and diagnostics

- Copy only `build/Installer/TMNT2-Setup.exe` to a second Windows x64 PC. This personal file contains the selected private build. It checks GitHub when the box is selected and can install its embedded copy when no public release is available. Clear the box to keep both LAN machines on the same offline build. Open the installed game from the English or Arabic setup window, the optional Desktop shortcut, the installed `TMNT2.exe` or `run_tmnt2.bat`. Keep this installer private.
- The [portable ZIP](portable.md) is another complete private distribution. Its included `Setup.exe` verifies the original offline manifest. Do not mix its files with a different build.
- For a headless clean installation use `Setup.exe --online "D:\Games\New Game"`. An optional second argument imports data from an existing retail folder or a ZIP with one folder containing TMNT.DAT. This diagnostic path keeps local movies. The public form has only a destination field. Headless checks do not change the user's Desktop.
- All three setup windows default to the Windows display language when Arabic and otherwise use English. The language selector changes only setup. Keep the game in English. [SetupImages.cs](../../scripts/installer/SetupImages.cs) recovers missing or invalid image archives during folder installation. The public installer downloads the bundle from the release tag. The portable installer uses the repository main branch if recovery is needed. Both verify the compiled SHA-256 digest before publishing the installation. Verify-only mode reports missing files without changing the source.

The [public project page](../../README.md) includes English and Arabic setup instructions. Keep the mod credit separate from the original rights holders. [EditionBrand.cs](../../scripts/installer/EditionBrand.cs) provides the cover and project link in all three setup windows. The [Windows title](../../src/Game/Sequence/Menu/EditionTitle.inl) reads its mark from the executable, so older launchers can install it with the existing nine-file update. Run `powershell -NoProfile -ExecutionPolicy Bypass -File scripts/assets/branding.ps1` after replacing the [source artwork](../../docs/branding). Review the generated icons, RGBA resource and setup cover before packaging. Use numeric resource IDs without parentheses.

The online import requires the five North American PC data files listed in [base.sha256](../../scripts/installer/base.sha256). Only these and the image bundle have fixed public hashes. [SetupFiles.cs](../../scripts/installer/SetupFiles.cs) creates QHD settings and lists the six optional movie volumes. Copy available volumes byte for byte, allowing up to 2 GiB each. Absent volumes produce empty placeholders in the new folder. Never use the empty volume digest as a retail version check. Private embedded packages still verify their original file hashes. Keep user executables and saves out of the import.

The private installers require a new directory. A new copy starts without personal saves, logs or credentials. Allow 1.2 GiB free plus space for any extra movies, the x64 .NET Framework and a writable local folder. Online installation expands verified images before publishing the installation. Startup recovers missing images.

## In-place updates

Close the game. Run the current public Setup.exe beside `run_tmnt2.bat` or browse to the existing Expanded Edition installation. The public form also checks the last successful interactive destination under `HKCU\Software\Eng-Ahmet\TMNT2`, the default folder and the desktop shortcut. The action changes to Update. The command `Setup.exe --online "D:\Games\TMNT2-QHD"` uses the same upgrade logic without writing desktop shortcuts or preferences.

[Upgrade.cs](../../scripts/installer/Upgrade.cs) recognizes the installed layout and rejects unrelated destinations, source checkouts and linked paths. It locks the startup updater, verifies installed core data, retrieves missing data when needed and leaves incompatible originals untouched. It stages the release, preserves settings, saves and optional media, and backs up only replaced files under `build/updates/backup-*`. A failed move triggers rollback. The release stamp is written last. The launcher prefers that installation over an older cached update even offline. Keep the backup if a rollback error is reported.

## Local previews and publisher signing

The stable release feed can supersede an unpublished build. For a local test, use a fresh output folder and run the preview checks.

```powershell
powershell -NoProfile -File scripts/pack-online.ps1 -Preview -Output build/preview-check
powershell -NoProfile -STA -File scripts/qa/clean-install.ps1 -Folder build/preview-check -Preview
```

The preview bundles the nine local program files, requires internet for the verified data and images, and defaults to `TMNT2-Preview`. It keeps its own shortcut and records the last stable GitHub tag in `build/updates/preview.txt`. A later stable release can update it. Keep preview installers local. Once the regular installer writes `base.txt`, the stable stamp takes precedence.

For a signed production package, use a publicly trusted code signing certificate in the current user's Windows personal store. A token or supported cloud key adapter can hold the private key. Use the certificate provider's own identity verification and setup process. Keep credentials, token PINs, signing keys and identity documents outside the repository.

```powershell
Get-ChildItem Cert:\CurrentUser\My -CodeSigningCert | Select-Object Subject,Thumbprint,NotAfter
powershell -NoProfile -File scripts/pack-online.ps1 -Output build/signed-release -SigningThumbprint $env:TMNT2_SIGNING_THUMBPRINT
powershell -NoProfile -File scripts/qa/updates.ps1 -Folder build/signed-release
```

Set the thumbprint variable to the verified signer before packaging. The [signing helper](../../scripts/installer/signing.ps1) uses Windows SDK [SignTool](https://learn.microsoft.com/en-us/windows/win32/seccrypto/signtool), SHA-256 and a timestamp. It signs staged game and helper executables, PowerShell scripts, the embedded launcher before compilation, and the installer before checksums. The Microsoft runtime keeps its vendor signature. Batch files remain outside Authenticode signing. A request to sign fails if the key, signature or timestamp is unavailable. The default GitHub-hosted job has no access to the local key and still builds unsigned files. Keep release tags on hold until a signed publishing path is authorized and tested. Check the installed binaries on a Windows machine with Smart App Control enabled. New files can still trigger [download reputation warnings](https://learn.microsoft.com/en-us/windows/apps/package-and-deploy/smartscreen-reputation).

## Prepare a release

Run in Windows PowerShell from the repository root with fresh output names. To build the public installer and [test a real download](../../scripts/qa/clean-install.ps1) after compiling the game and helpers, use the following commands.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/pack-online.ps1 -Output build/ci-release
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/qa/clean-install.ps1 -Folder build/ci-release
```

For private offline packages, use the workflow below. Build Windows Release and the LAN helpers first. The [full packer](../../scripts/pack-full.ps1) checks the executables and bundled images. The [online packer](../../scripts/pack-online.ps1) reads that ZIP, compiles the [installer](../../scripts/installer/OnlineSetup.cs) twice, and extracts the nine code files for publication. It makes no network requests.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/pack-full.ps1 -Output build/TMNT2-Skills-QHD.zip
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/pack-online.ps1 -Seed build/TMNT2-Skills-QHD.zip -Output build/Installer -Repository Eng-Ahmet/TMNT2
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/qa/legacy.ps1 -Folder build/Installer
powershell -STA -NoProfile -ExecutionPolicy Bypass -File scripts/qa/setup-ui.ps1 -Folder build/Installer -Seed build/TMNT2-Skills-QHD.zip -Preview
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/qa/installer.ps1 -Folder build/Installer -Seed build/TMNT2-Skills-QHD.zip -Network
```

[Legacy import checks](../../scripts/qa/legacy.ps1) build a separate synthetic test fixture and exercise old settings, missing files, nonempty movies, nested ZIPs, protected source files, a damaged core file, the installed launcher, same-folder updates, locked files, rollback and save preservation. They run in CI without retail data.

[Installer checks](../../scripts/qa/installer.ps1) run in new test folders. They verify offline installation and local overlay files, compare SHA-256 values and reject existing private-install targets, modified files and unexpected paths. The optional network run uses the real latest-release endpoint and verifies automatic image retrieval from a folder with only game data. [Language checks](../../scripts/qa/setup-ui.ps1) switch both ways and verify that paths are preserved. A successful offline fallback alone cannot prove a live download.

## Automated releases and startup checks

[Windows game and update](../../.github/workflows/windows-release.yml) runs on pushes to main, pull requests to main, manual builds and version tags. It compiles the Win32 game, runs training assertions, tests the Rust helpers, compiles the online installer and checks the public ZIP. The CI path omits `-Seed` and reads [base hashes](../../scripts/installer/base.sha256) for compatible data. Build artifacts contain exactly `Setup.exe`, `TMNT2-Update.zip` and `SHA256SUMS.txt`. Retail game data and saves stay off the runner. Run [update checks](../../scripts/qa/updates.ps1) after packaging.

Only push a version tag when the owner authorizes a release. Tag the tested commit with a new stable three-part version such as `v1.0.1` and push that tag. A separate write-enabled job checks the downloaded artifact and creates a [GitHub Release](https://github.com/Eng-Ahmet/TMNT2/releases). A main build alone does not change the live client. Use increasing versions. Never change the bytes behind an existing version. Keep the nine paths of the original bootstrapper compatible. A change to the base images or retail data needs an updated private package and matching base hashes.

[The launcher](../../run_tmnt2.bat) uses [the network script](../../scripts/lan.ps1) before deployment in all launch modes. It checks the [latest stable release](https://docs.github.com/en/rest/releases/releases#get-the-latest-release), skips an installed or older version, and verifies the expected asset URL, HTTPS redirects, byte count, SHA-256 digest and exact set of paths. The trust boundary is the release account. No separate publisher signature is present. The launcher never asks players for credentials.

Update files are staged under `build/updates`. After validation the launcher activates `current` and preserves the previous version for recovery. The root game folder, user progress and artwork are shared. If GitHub is unavailable the current verified copy or original installation remains playable. Set `TMNT2_LOCAL_BUILD=1` in a developer shell to run the local build directly for testing. Clear that variable before checking automatic updates. Use the current public installer to add startup checks to recognized older installations. Keep any unrecognized old folder for existing progress.
