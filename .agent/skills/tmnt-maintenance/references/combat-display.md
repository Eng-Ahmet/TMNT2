# Combat and display workflow

## Start a session

Follow the [Windows build guide](../../../rules/windows.md). [run_tmnt2.bat](../../../../run_tmnt2.bat) copies Release from bin into game. Exit normally before relaunching. Preserve TMNT2_original.exe and TMNT.DAT. Save the current log before each repeat because the launcher starts a fresh log.

For a matching local build cache, use the following commands.

```powershell
cmake --build build/win_vs2026 --config Release --target TMNT2
.\run_tmnt2.bat
```

Default MSAA is 4× with a hardware fallback. Compare with `.\run_tmnt2.bat noaa`. Desktop resolution uses a borderless window and smaller resolutions use a regular window. Compare Screen, framebuffer and D3D9 backbuffer in Video logs. MSAA_type=4 confirms a four-sample surface. Antialiasing leaves armor and menu texture resolution unchanged.

## Where to edit

| Task | Source |
|---|---|
| Input and buffering | src/Game/Component/Player/Manipulator.cpp and PlayerCharacter.cpp |
| Strike order and branching | Player/ConcretePlayerStatus/PlayerStatusAttack.cpp |
| Chaining, timeout and landing | [CombatTiming.hpp](../../../../src/Game/Component/Player/ConcretePlayerCharacter/CombatTiming.hpp) |
| Aerial attacks and chains | ConcretePlayerCharacter/BossAbilityUtil.hpp |
| Energy and tiers | ConcretePlayerCharacter/ExpansionCombatSystem.hpp |
| Strike-to-rig mapping | src/Game/System/Character/Character.cpp |
| Final-frame advancement | src/Game/System/Motion/MotionController.cpp |
| Resolution and window size | src/System/PC/PCGraphicsDevice.cpp and src/System/Common/GraphicsDevice.cpp |
| Embedded menu art | src/Game/Sequence/Menu/CharacterSelectSequence.cpp and ShredderPortraitData.hpp |
| Boss asset filtering | GameLoader.cpp and DataLoaderFromBinary.cpp |

## After building

Run cl in a Visual Studio developer shell. Both reports use Python 3.12 and the standard library from the repository root.

```powershell
cl /nologo /Zs tests/CombatTiming.cpp
python -B scripts/diagnostics/combat_report.py
python -B scripts/diagnostics/inventory.py
```

Find results in build/reports. combat_report.py accepts a previous log path. combat.csv lists the next transition per attack. last_sample is periodic and may precede motion end. hit_events counts observed messages independently of damage. Ambiguous player identity prevents attribution. Missing messages alone cannot establish failure. events.txt records video, timing and strike events. The NA inventory checks package boundaries. inventory.csv gives records and the first readable image size. stages.csv groups contents by stage package. Package counts can differ from playable stage counts.

| Test | Expected observation in this revision |
|---|---|
| Moving Guard F → F → F | AAC → restarted AAC → B. Combo appears on clip reuse. |
| Shredder F → F → F | A → AA → C → Idle unless hit or continued |
| Hun jumps and presses F while rising away from enemies | JAttack2 advances from the start. Duration 0.47 s normally or about 0.41 s at 1.15 speed. Inspect Air end and transition cause. |
| Usagi aerial attack with falling room | Clip ends, lands or receives damage. No fixed 0.75 s timeout for the long motion. |
| One base character followed by all four additions | Check damage, energy, carrying, throwing, switching and multiplayer separately from timing. |

The initial HD test showed Hun leaving state 30 for 11 in 65 ms four times. enemy083 sets JAttack2 to PLAYMODE_STOP. Only playable Hun explicitly resumes this motion. Avoid applying the resume to J2 or damage reactions. F and D assume default bindings. Progression and energy can restrict chains.

## Organization and possible public release

Preserve src layout for includes and builds. Put inventory tools in scripts/diagnostics, tests in tests and outputs in build/reports. Keep separate local copies of raw assets and saves. Test alternate textures in an isolated path keyed by package, item index and name. Verify both enemy076 and enemy092.

At the time of this report the project was unpublished and unlicensed. The tree contained RenderWare and CRI dependencies, embedded C++ image data, data files and repository images. Excluding game alone leaves those components. Before publication, document origins and terms, separate external dependencies, support local paths and test a clean standalone build. Keep game files and SDKs out of public distributions during review. Preserve engine and rig structure during organization.
