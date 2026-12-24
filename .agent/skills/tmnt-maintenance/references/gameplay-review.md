# Engine, rounds and character switching review

Expanded Windows build • 23 December 2026 • Sample from 21:57:08.973 to 22:14:45.230 on the game log clock

## Decision

Test Hun’s attack in the newer build first, then record switch requests and collisions before tuning combat balance. No evidence required engine migration. This analysis changed no game files, installed no tools and published nothing. Architectural changes were left for a separate decision.

## Observations

Live views showed HOME and Shredder fighting near a crate, laser barrier and two enemies. Scenery obscured part of his arm in another view. Usagi ran through the corridor, Guard faced an opponent and Hun appeared near the camera. P1 changed between purple, blue, orange and red. Hun’s shoulder emblem looked softer than his arm markings. Some interface and map edges looked blurred. One frame cannot establish clipping or collision failure. No continuous replay of earlier rounds was available.

[Fixed log](../../../../Phase1/observed-session.log) · [Switches](../../../../Phase1/switches.csv) · [Attacks](../../../../Phase1/attacks.csv)

**36 observed P1 switches** formed nine cycles of Shredder → Usagi → Guard → Hun → Shredder. The longest gap between adjacent P1 messages showing the old and new names was 32 ms. Button latency was unmeasured. Five switches occurred between 21:59:17.813 and 21:59:19.293, about 1.5 seconds. The final cycle showed Usagi at 22:13:43.618, Guard at 22:14:01.158, Hun at 22:14:19.101 and Shredder at 22:14:39.934. Character resource load counts cannot determine round counts.

| Fighter | Attack or charge entries | Moving attacks | States ending with logged damage |
|---|---:|---:|---:|
| Guard | 462 | 130 | 33 |
| Usagi | 76 | 19 | 6 |
| Shredder | 62 | 6 | 6 |
| Hun | 34 | 3 | 2 |

States 19–32 include charging, release and chained steps. The 634 entries count states rather than individual strikes or presses. Forty-seven states matched a damage message for the same fighter and destination state within 100 ms before transition. hit_messages counts observed hits during the fighter’s state and tracks clip changes within it. It cannot distinguish opponents or confirm HP loss. Attribution cannot safely cover two players using the same fighter. Both CSVs use line numbers from the fixed log.

## Event timeline

| Time | Evidence | Interpretation |
|---|---|---|
| 21:57:58.007 | Usagi took 20 during JAttack and entered a fall reaction | Hit interruption |
| 21:58:05.414, 07.029, 08.353, 09.299 | Hun left JAttack2 for J2 after 65, 65, 65 and 66 ms at height about 1.4 | Repeated without evident damage or landing. enemy083 uses PLAYMODE_STOP. IsMotionEnd checks stopping. Only the newer build had PlayMotion. Live testing was pending. |
| 21:59:57.989 | Running Guard used AAC, restarted AAC, then B. Both first steps logged a hit. | Clip reuse succeeded here. |
| 22:06:13.767 | Usagi went DAttack1 → DAttack2 and took 5 at 22:06:14.207 | R interrupted before step three |
| 22:10:54.261 | Shredder spent 30 energy. E ended at 0.04 of 1.27 with damage 5. | Thunder fires at motion end. Decide interruption cost before changing it. |
| 22:11:12.898 | B1 → B2 → B3 → B4 through 22:11:14.361 | All four Shredder R trials completed all four steps. Contact unproven. |
| 22:13:43.554–43.716 | Shredder stopped and Usagi appeared around (4.31, 0, 1.86) | Successful position transfer example |
| 22:14:26–38 | Hun used D levels 0, 1, 1, 2, 3 | Clips D, B, B, C, D. Compare effects and damage before treating equal endpoint names as charge failure. |

**Limits.** The running executable hash began EE7352E5 and the newer build began 81EBE409. This sample predates Hun’s latest fix. No synchronized retail comparison was available. These records cannot distinguish a rejected switch from absent input or establish a geometric weapon miss.

## Implementation map

The historical launch chain below predates deployment to game/TMNT2_HD.exe.

```text
run_tmnt2.bat → game/TMNT2.exe → _tWinMain → CPCFramework
  ├─ PCInputsDevice → IGamepad → CPlayer → CManipulator → PlayerStateMachine
  │    └─ PlayerCharacter → Character → MotionController + MotionParameter
  │         └─ Body / Wall / Ground → HitAttackManager → Damage → HP
  ├─ Sequence → GameLoader → LoadInfo → DataLoaderFromBinary
  │    └─ Map / Gimmick / Enemy / Model / Texture / Motion / Effect / Sound
  ├─ GameStageCameraUpdater → MapCamera → RenderWare 3.7 → D3D9 → HUD
  └─ GameData → PCSaveLoadManager → tmntsave.dat
```

- **Startup.** C++, CMake, MSVC and Win32 x86. The launcher copied the build to game and enabled windowed logging. src/System/PC/main.cpp initialized settings and started the framework. Windows was checked. Web remained untested.
- **Control.** Player.cpp reads FUNCTION_SWITCH_CHR only when IsEnableCharacterChanging permits it. PlayerCharacter.cpp requires Idle without confusion. No switch queue was evident. The old fighter and controller deactivate and the replacement wakes. OnAttach transfers position, facing, status durations and ground object reference. Test a press on the last attack frame before changing this rule.
- **Motion and combat.** ConcretePlayerStatus holds states and ConcretePlayerCharacter holds abilities. Character.cpp maps clips, checks body, walls and floor and updates attack regions. HitAttackManager compares body identity, attack number and motion name with current and previous hit records. Test two identical clips on one target before changing deduplication. OnMessageReceivedDamage subtracts HP. ExpansionCombatSystem.hpp stores energy by player slot, so balances may persist across switches.
- **Enemies and interaction.** EliteGuard.cpp sets enemy092 clones’ allegiance and lifespan. Summon logs report the requested count and the loop may skip spawns. Count successful creations separately. Trace CarryConfig, PlayerStatusThrow and ThrowingGimmick near walls and at different object heights.
- **Stages and camera.** GameLoader separates LoadStage, LoadMap and LoadPlayer. RegistEntityOnly loads boss resources while retaining the arena. The shared camera calculates player center and zoom. The boss camera includes eligible enemies and excludes allies. Check obstructions and corridor bounds before changing zoom or character dimensions.
- **Rendering.** Confirmed 2560×1440 and MSAA_type=4. Four inspected textures were indexed 256×256 and embedded selection images were 128×256. Separate UI resolution, texture resolution, mesh detail and camera angle. Touchdown accounted for 50,205 of 62,707 lines, including idle messages. The newer build throttled logs. Performance impact remained unmeasured.
- **Saves and audio.** PCSaveLoadManager.cpp reads tmntsave.dat and writes through FileSave. Startup progress checks passed. No experimental save/reload cycle occurred. Core sound files existed and six video files were empty. Optional audio and clip coverage require separate inspection.
- **Inventory limits.** [Runtime hashes](../../../../Phase1/runtime-inventory.csv), [language package](../../../../Phase1/language.csv), [archive records](../../../../build/reports/inventory.csv) and [stage packages](../../../../build/reports/stages.csv). Boundaries were checked for 228 packages and 15,858 main archive records including 8,664 motions, 1,260 effects, 711 map entries, 181 interactive entries and 107 camera records. The 111 stage packages can share resources. Individual models and audio samples remain incompletely validated.

## Proposed stages and acceptance criteria

| Goal | Scope | Test and acceptance | Risk |
|---|---|---|---|
| 1. Reproduce and fix Hun | BossAbilityUtil.hpp, CombatTiming.hpp and enemy083 in two isolated builds | Ten flat-ground jumps per build, then landing and damage. Clip time advances without unexplained early return. Natural interruptions remain. | Altered timing or duplicate damage |
| 2. Switching | Player.cpp, PlayerCharacter.cpp, Manipulator. Log request, acceptance, rejection and frame first. | Nine observed cycles, then running, blocking, attacking and confusion. Account for each request and preserve position and facing. | Accidental cancel changes |
| 3. Timing and contact | MotionParameter, HitAttackManager, Magic and EnemyCharacter. Assign diagnostic strike and target IDs. | Repeat AAC twice on stationary and moving targets. Check dash, clones and guard. Compare native contact and damage timing where available. | Repeated hits after deduplication changes |
| 4. Quality and camera | TextureManager, CharacterSelectSequence, GameStageCameraUpdater. Hun’s shoulder and one corridor. | Match pose, distance and resolution. Inspect wrapping, occlusion and UI. Compare median and p95 frame time over three 30-second runs. | Distortion or memory growth |
| 5. Saves and resources | SaveLoad, LoadInfo, sound, isolated saves | Reload and compare fighters and stages, then measure memory and resource counts over ten transitions. | Progress loss or leaks |
| 6. Separate responsibilities after approval | Player, fighter, input origin, map description and round rules | Preserve health, positions and victory conditions. Test two local controllers before expanding. | Camera, energy and UI coupled to a single slot |

## Future expansion boundaries

GameTypes.hpp sets separate limits of four players and four characters. Four fighters do not imply four connected sessions. Inspect GamePlayParam, Player, camera, UI, controller and save arrays before increasing limits. Some diagnostic and energy paths map invalid indices to slot zero. P0 appears outside a player slot and was excluded from P1 counts.

The proposal assigns session, player and frame IDs to commands and feeds gameplay a common input format from controllers or replay. Fighter identity, owner and input source remain separate. Map descriptions cover geometry, collision, cameras and spawns. Round rules define teams, enemies and victory. Rendering reads world state without changing it. A future network design would give the server authority over damage and state and order commands and results chronologically. Rooms, invitations, synchronization and split screen remain outside this implementation.

**Change control.** Preserve local state, both untracked headers and the save before experiments. Separate changes by test and record them without bundling unrelated user edits. Review provenance and separability before publishing assets, embedded headers or RenderWare and CRI dependencies. No public release, new maps or modes were created.

## Later appendix outside the sample | Shredder jumps

**Joint highest priority with Hun.** The [jump excerpt](../../../../Phase1/shredder-jumps.txt) from 22:16:40 to 22:17:12 showed 13 aerial attack exits. Six went directly to F3 with WindPress and seven went to J2. Attack timing and height help explain the difference.

- At 22:16:50.155 F2 began and landed at 50.385 after 230 ms, triggering the strike.
- At 22:16:52.175 F2 began and returned to J2 at 52.582 after 407 ms. Landing at 52.680 another 98 ms later triggered normal J3.
- Shredder::CTouchdown::OnAttach in Shredder.cpp requires the immediately preceding STATUS_ATTACK_JUMP. CExpansionAttackJump in BossAbilityUtil.hpp ends an airborne attack at clip end. At 1.15 speed, 0.47 s lasts about 0.41 s. Landing loses its attack association during the same jump. A timeout change alone misses this case.
- Local boss code 090UltimateShredder.cpp drives playback by vertical speed and starts landing within 0.7 world units of the ground while descending. The retail executable was not tested for comparison.
- Proposed test after approval. Keep landing intent through visual clip completion until the first valid contact. Cancel on interrupting damage, fighter switch or stage change. Preserve sword damage duration and vulnerability. Test regular and double jumps, slopes and moving platforms. Expect one wave per valid attack and none for ordinary jumps. A platform screenshot showed P1 without a clear body. Distinguish temporary repositioning flicker from camera occlusion before diagnosing rendering.

## Build 02065939 via run_tmnt2

- At 22:25:40 Hun’s aerial attack lasted 650 ms. JAttack2 reached 0.467 of 0.467, then transitioned to JAttack3 and returned to idle after 1.247 s.
- At 22:26:35 Shredder’s attack lasted 500 ms beyond the old cutoff. Landing emitted one wave and F3 lasted about 666 ms.
- At 22:26:15 and 22:26:21 Shredder performed two manual backward throws. BackThrow records throws from carrying. Automatic throws from behind an enemy remain separate.
- AllyStrike records shadow attack initiation after line-of-sight, distance, height and facing checks. The target can move before impact, so confirm contact separately.
