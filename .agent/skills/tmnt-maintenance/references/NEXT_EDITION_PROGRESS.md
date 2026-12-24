# Training release evidence

## Training actions and Windows installer

The [command verification report](TRAINING_ATTACK_RESULTS.md) covers the current Release build. It checks all 87 slots, including the movement-only companion. The [controls](TRAINING_MODE_ALL_ENTITIES.md) describe technique selection. The report measures one opponent per command and leaves encounter-specific visual comparison open.

Use the [installer guide](../../../rules/github-setup.md) for private transfer and public update packaging. The new package has 23 entries. A portable copy and a separately installed copy restored 100 images each and matched the Release executable and training sheets. The local two-process roster test and timed coin race agreed on synchronized states. No physical network was involved.

| File in build | SHA-256 |
| --- | --- |
| `TMNT2-Skills-QHD.zip` | `14A7D1E9C01DE9C16DCE388B0F7977A9F0CB79DB2700ADD995562257C44CDFDF` |
| `Installer/TMNT2-Setup.exe` | `D2B83DA95A3AFDC68BC3F9865B19B9E3CB62C5EA94E1A0B834C52BE6FAD1B425` |
| `Installer/GitHub-Release/Setup-Online.exe` | `60E2F5EFD0357B3FA299164FB56E175256255167A9AC0B884709F8F9C89B4AB5` |
| `Installer/GitHub-Release/TMNT2-Update.zip` | `92087EA62AE4EB7444617B910187E58767D397CCAC848F6F51A3D36B9D576457` |

Both installer forms rendered off-screen. Tests covered a fresh install, an existing destination, a local update fixture, malformed contents, a path outside the allowed set and offline fallback. Both compiled installers parsed a release fixture and matched the update length and SHA-256. Anonymous access to the repository returned HTTP 404. Actual download from a published release remains untested.

The personal installer also passed a fresh launch through `run_tmnt2.bat`. The local launch log at `build/strike-results/installed-launch.log` recorded 2560×1440, MSAA 4x and native sharpening. The opening movie produced no frames for five seconds and the automatic fallback reached the title screen. After testing, 14 disposable copies of `TMNT.DAT` were removed from the QA folders after a path and SHA-256 comparison. Restage those folders before repeating the tests. The original source and transfer packages are intact.

## Earlier catalog release

The Windows Release build includes the extra catalog, native portraits, live motion viewer, practice controls, duplicate checks, campaign-derived Champions filter and the Ember Court challenge. Use [the controls](TRAINING_MODE_ALL_ENTITIES.md), [the test table](ENTITY_TEST_RESULTS.md) and [the outstanding work](KNOWN_ISSUES.md) together.

The private transfer archive is `build/TMNT2-Training-87-QHD.zip`. The package script verified 23 entries. A separate extraction and installation each recovered 100 image resources from the embedded archive. The executable and both training sheets matched the build. The ZIP contains 256,965,390 bytes. Its SHA-256 is `FDEE453E3576DF507A6C063FEF3614C47689954298145FD4C534E48B14B40770`. No solo save or cooperative progress was packed. The existing installation and historical ZIPs remain separate.

Tests used a Windows Release build, assertion-enabled Training.cpp, independent worker folders, the menu/preview/wave replays, and LAN loopback. A portable copy and an installed copy agreed on synchronized state for the extra roster and a timed coin race. Four local game processes agreed on a simulated story checkpoint and save data. This does not establish real network conditions between separate computers.

The full campaign loopback and simulated waves ran before the final presentation-only changes. The QHD actor sweep, portable-versus-installed roster challenge, timed race, thumbnail inspection and hero victory checks used the final executable or its exact build inputs.

After verification, 679 intermediate frames were archived and checked byte for byte under `build/roster-results/superseded-test-frames.zip`. Disposable test copies of TMNT.DAT were removed only after comparison with the source. Restage a fresh test directory or restore that file before repeating the worker or package replays. The transfer ZIP remains self-contained.

The source-only reports can be regenerated without staging them in the game ZIP. The [project index](../../../../AGENTS.md) links to the relevant workflows.
