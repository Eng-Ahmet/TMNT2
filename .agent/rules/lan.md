# Direct LAN play on Windows

## On each computer

The [complete portable ZIP](portable.md) includes the data available on the source PC. Extract it and run `run_tmnt2.bat` or use its optional installer. The following manual file list applies only to the smaller update package.

Install matching builds and the same retail region. Each computer needs the full game data under `game`. The update package includes both compiled programs and image recovery files. It excludes the original game archives and saves. When setting up a separate folder, copy your local game's `TMNT.DAT`, `TMNTE.DAT`, `TMNT2V00.DAT` through `TMNT2V05.DAT`, `WaveData.bin`, `SeData.bin` and `TrSeData.bin` into `game`. Use a private, trusted network. Standard LAN play needs no internet service.

1. On each of two to four PCs run [the usual launcher](../../run_tmnt2.bat) and choose **Multiplayer**. [run_tmnt2_lan.bat](../../run_tmnt2_lan.bat) and [run_tmnt2_online.bat](../../run_tmnt2_online.bat) open the in-game list directly. Keep the launcher open. Switching between single player and multiplayer restarts the Windows process to isolate saves and input.
2. One player selects **Create Room** with Enter. Guests use the arrows and Enter to join the matching automatically discovered room. R refreshes the list. The six digits identify the room. Anyone on the same local subnet can request an open seat without a PIN.
3. Check all occupied seats before starting. F toggles readiness. With two to four players ready, the host presses Enter. Starting shares the host's LAN campaign record with every guest. Each PC renders locally at its own desktop resolution. The headless QA cases keep their fixed QHD reference. Esc leaves a waiting room or returns from the list to single player.
4. The host operates the menus. On a guest selection turn that guest can also browse and confirm a pick. Use the default bindings on each computer. The arrows move, F confirms or attacks, D performs a heavy attack, Space jumps, R shoots, E dashes, S guards and left Shift switches characters.
5. Tab toggles a local panel with player slots, ping, synchronized frame, local FPS and save status. F10 leaves the match and reopens multiplayer. A lost connection or a detected mismatch stops the match. Close the game normally to exit the launcher.

## Controllers on Windows

The game checks XInput and DirectInput on startup, after Windows device notifications and every three seconds. Keep the game window focused. Look for `[Pad]` in `game/tmnt2_debug.log` to see connection and disconnect events. DirectInput uses the PlayStation button layout for Sony devices. If a translation tool presents another controller to Windows, the game sees its exposed layout.

| Action | Xbox | PlayStation | Generic USB default |
| --- | --- | --- | --- |
| Select | D-pad or left stick | D-pad or left stick | D-pad or left stick |
| Confirm / toggle ready / light attack | A | Cross | 1 |
| Back in rooms / jump in combat | B | Circle | 3 |
| Create directly / heavy attack | X | Square | 2 |
| Refresh / shoot | Y | Triangle | 4 |
| Start when everyone is ready | Start / Menu | Options | 10 |
| Toggle local network panel | Right stick click | R3 | 12 |

[`PCPhysicalController.cpp`](../../src/System/PC/PCPhysicalController.cpp) keeps physical ports separate in local play. In LAN the keyboard and attached pads supply the single local seat on each PC. Additional controllers do not claim remote seats. [Button mappings](../../src/System/PC/PCPad.hpp) feed [the synchronized input path](../../src/System/PC/PCLan.cpp) before the guest mask. Preserve the existing wire format. A held confirm must never toggle Ready twice or carry through to a match. Keep the network panel local. Gamepad and keyboard actions remain available together in the lobby.

[Device mapping tests](../../tests/PCPad.cpp) run in Windows CI. The isolated LAN replay uses simulated Xbox and PlayStation input for the lobby and movement and attacks for the guest. The log marker `[Pad] QA guest attack` indicates simulated input. Also check real USB and Bluetooth devices, focus loss and reconnection on a Windows machine with controllers available.

## Story and progress

Choose **New Game** or **Continue** from the host's campaign. Each occupied seat is already connected at character select. Select four characters in total, with at least one per player. With two or three players, choose extra characters from a controller with space for them. Story uses the game's original stage rules and rewards. The four expansion characters use the original rider model in the corresponding roster column during board and ship stages. Their campaign IDs stay unchanged.

[Story synchronization](../../src/System/PC/LanStory.inl) shares only the host's campaign record. Video and controls stay local. The host's progress takes precedence, with no merging of existing campaigns. The game loads `game/coop/tmntlan.dat` or reads the older `game/tmntlan.dat` on first use. A successful area clear or manual save writes a local checkpoint on every PC. Each PC keeps a backup of an existing checkpoint as `game/coop/tmntlan.before-*.dat` before the first replacement of the session. Single-player `game/tmntsave.dat` is separate. The game does not save positions mid-stage.

Each PC flushes a temporary file before the group commits. A failed prepare leaves the last saves intact. A disk or connection failure during replacement can leave different checkpoints. Check Tab, preserve the files and restart with the most up-to-date PC hosting. To restore a backup, close the game and preserve the current file before restoring the selected backup as `game/coop/tmntlan.dat`. Keep active checkpoints in a subdirectory because the game opens files in the root asset directory at startup.

## Challenge and coin races

In a two-player room select **Challenge**, a fighter, **LAN P2**, a second fighter and a map. Normal arenas use the two-fighter rules. **Tunnel Run**, **Ice Pass**, **Desert Run**, **Space Run** and **Sewer Run** launch the original board or ship sequence. With three or four players the menu offers **Coin Race** and cycles only through those tracks. Pick a different original rider from pages one and two for each seat. Two-seat Challenge also supports the [extended training catalog](../skills/tmnt-maintenance/references/TRAINING_MODE_ALL_ENTITIES.md) in fighting arenas. The [scoreboard](../../src/Game/Sequence/Ride/CoinRaceHUD.inl) counts each collected gold or silver medal once. A shared top score is a tie. Leaving or finishing the race restores the campaign.

## Local network

The [discovery service](../../online/src/rooms.rs) sends IPv4 discovery requests to the local broadcast addresses of eligible Ethernet and Wi-Fi adapters every 900 ms. Only a waiting host answers on UDP 7584. Replies must come from a local subnet and match the current request. The list shows up to 12 rooms and removes stale entries after about four seconds. The game connection uses TCP 7583. Both connections are unencrypted. The launcher leaves the firewall unchanged. If a room does not appear, check that the computers are on the same local subnet, client isolation is off and the firewall permits game traffic on the trusted network. Reopen multiplayer after changing adapters.

The [launcher](../../scripts/lan.ps1) checks a combined fingerprint of both executables and both main game archives. Every PC needs the same build and game data. Different campaign progress is allowed.

## Verification for developers

Run [the server build](../../scripts/build-online.ps1) after changing the Rust helper. The same build produces both the streaming and direct LAN programs. Follow [Windows build checks](windows.md) for the game. Run [the package script](../../scripts/pack-lan.ps1) from the repository root to bundle the LAN launcher for a second installation. The local [address and hash check](../../scripts/lan.ps1) supports `-CheckOnly`.

The [session process](../../online/src/lan.rs) connects a host and up to three guests and validates fixed-size input and load events. [The in-game lobby](../../src/System/PC/LanLobby.inl) renders through RenderWare, with the original game font. The normal launcher uses exit codes 42, 43 and 44 to enter LAN, return to single player or recover the room list. [The game bridge](../../src/System/PC/PCLan.cpp) uses a separate local named pipe on each computer. The game advances when all copies agree on the event sequence. Normal gameplay checks player positions, status and health. This is a partial check of simulation state. A slow peer can stall the group. LAN skips the intro and standalone movie sequences to avoid decoder timing differences.

Prepare one [replay directory](windows.md#training-replay) per PC under `build/training-test/lan1/UltraAudit/game` through `lan4/UltraAudit/game`. Give each its own assets, retail data, logs and a current Release executable named `TMNT2_HD.exe`. Run the [loopback checks](../../scripts/qa/lan.mjs) with Node 24.

```powershell
node scripts/qa/lan.mjs
node scripts/qa/lan.mjs --roster
node scripts/qa/lan.mjs --story --players=4
node scripts/qa/lan.mjs --story --players=4 --resume
node scripts/qa/lan.mjs --race --complete
node scripts/qa/lan.mjs --race --players=3 --course=3
node scripts/qa/lan.mjs --race --players=4 --course=5
```

Story replay starts at character select, enters the first stage, simulates a cleared area and checks two consecutive save operations. Resume checks the initial record. Race replay uses a timed finish unless `--complete` is set and compares scores and the winner across all seats. Course numbers 1 through 5 follow the order listed above. Review the room captures in `training-7-*.bmp`. Test normal story progression, complete races and physical Ethernet or Wi-Fi separately.
