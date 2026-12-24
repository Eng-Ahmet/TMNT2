# Windows remote play

For two PCs with full installations and local rendering on both, use [direct LAN play](lan.md). This guide covers the browser streaming option.

## Host and guest

For the separate streaming mode, use `.\run_tmnt2.bat stream` on the host. The standard multiplayer launchers open the in-game room list. Close the other instance of the game before launching. Choose the address of the adapter your partner can reach over a trusted LAN or private VPN. Pressing Enter without an address starts a loopback test. Keep the console open and share the full invite privately. The invite is valid while this host session is running.

For a noninteractive launch use the host's own private IPv4 address in place of the example below. The host always renders at QHD. The optional third argument reduces only the guest stream.

```powershell
.\run_tmnt2.bat stream 192.168.1.20
.\run_tmnt2.bat stream 192.168.1.20 compact
```

Open the invite in a desktop browser on the second device. The guest sees the game's video and controls Player 2. Sound stays on the host. Open the full invite again after a reload or use Reconnect. Use a private link you trust. The built-in endpoint uses HTTP and WebSocket on TCP 7582 without TLS. No port forwarding, firewall changes, public relay or automatic NAT traversal are included.

- Training uses **Training → your fighter → Online P2 → guest fighter → map**. The host picks both fighters.
- For a campaign, the host starts a game or continues, enters character select and joins first. The guest then presses Enter, picks an available character using the arrows and F, and fills the roster with the host. Move to a different character if the current choice is already taken. Story progress and saves belong to the host.
- The host uses the keyboard. In online sessions port 2 is reserved for the guest. The usual offline launcher keeps the normal joystick setup.
- Guest controls use arrows for movement, F for attack or OK, D for heavy attack, Space for jump or back, R for shot, S for guard, A for dash and Q to switch. The host controls the main menu. Keep the game focused.

## Build and verification

Run [the server build](../../scripts/build-online.ps1) from the repository root with Git, MSVC and a Rust 2024-capable toolchain. The script recognizes the isolated Rust installation under `build/kora-toolchain` or Cargo on PATH. It builds Kora 0.4.1 from the pinned [Kora repository](https://github.com/Kora-lang/kora-framework), tests and builds [the Rust host](../../online/src/main.rs) using the framework's `kora-realtime` crate. Packaging needs the host executable at `build/kora-target/release/tmnt-session.exe`. The guest page is embedded in the binary.

The host process uses Kora room membership and a controller channel. It sends a one-session pipe identifier to its child game. [The D3D9 bridge](../../src/System/PC/PCOnline.cpp) reads the game backbuffer, consumes only mapped controller bits and clears stale input after 400 ms. It sends no desktop pixels or operating-system input. The video stream is a sequence of JPEG frames, normally 2560×1440, or 960×540 in compact mode. The game has a single authoritative simulation.

Use the [isolated replay directory](windows.md#training-replay) with a separate copy of the game named `TMNT2_HD.exe` and Node 24. From the repository root run these tests separately. The client uses loopback. Keep the game active. The story check joins through regular character select and loads the first story stage directly. Verify distinct guest and host machines separately before claiming internet performance.

```powershell
.\scripts\build-online.ps1
$test = (Resolve-Path build/training-test/UltraAudit/game).Path
if (!(Test-Path -LiteralPath "$test/TMNT.DAT")) { Copy-Item -LiteralPath game/TMNT.DAT -Destination "$test/TMNT.DAT" }
Copy-Item bin/win/d3d9/release/TMNT2.exe "$test/TMNT2_HD.exe"
node scripts/qa/online.mjs --qhd
node scripts/qa/online.mjs --story --qhd
```

The tests check rejected invitations, a second simultaneous guest, delivered JPEG frames, movement and attack motions. The training replay also checks damage. Review the guest images and the session log before restarting.
