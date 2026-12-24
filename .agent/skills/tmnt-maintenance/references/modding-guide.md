# Battle Nexus Expanded Edition modding guide

This reference describes an earlier implementation. Verify values in the current checkout before changing them. In particular, later [Elite Guard tests](elite-hd.md) document changes to R, ammunition, charge timing and shadows. Follow the [project rules](../../../rules/project-rules.md) for all changes.

## 1. Changes in this revision

1. **Hun and other strong characters, STATUS_PUSH.** ToGimmickMessageModule.cpp used stale bIsPushStatus after returning to STATUS_IDLE, leaving run speed 6.5 active without input. The fix corrected the check. Hun.cpp reduced BodyHit radius from 1.00 m to 0.60 m, matching Raphael and Casey so rock contact would not push Hun sideways. Hun::CPush locks perpendicular to the rock face within 29.88° and zeros velocity on release or turn.
2. **Character selection.** CustomCharSelectData.hpp stores `s_auCustomTurnBGRA[4][128*256]` for the four tilted ribbons and `s_auCustomNameBGRA[4][128*16]` for upper nameplates. The original ribbon templates use slanted black geometric lettering. Shredder, Usagi, Elite Guard and Hun use purple, blue, orange and red, at −12.1°, +0.3°, −4.1° and +1.7° respectively. Nameplates match the original gradients, borders and shadows. CharacterSelectSequence.cpp replaced plain CGameFont::Show text.
3. **Runtime layout.** Clean original files went into game/. Git ignores /game/ and *.log. The launcher uses %~dp0game instead of a long external path. PCSystem.cpp sets the window title to TMNT 2: Battle Nexus - Expanded Edition. The project overview and .agent guides were updated.

## 2. File map

```text
tmnt2/
├── game/                              # Ignored runtime
│   ├── TMNT.DAT / TMNTE.DAT           # Read-only archives
│   ├── WaveData.bin / SeData.bin      # Original sound banks
│   ├── TMNT2V00..05.DAT / TMNT2.ini   # Game data and settings
│   ├── tmntsave.dat                   # Save
│   ├── TMNT2_original.exe             # Original executable backup
│   ├── TMNT2_HD.exe                      # Launcher target
│   └── tmnt2_debug.log                # Live -dbg log
│
├── bin/win/d3d9/release/TMNT2.exe     # Release output
├── build/win_vs2026/                  # Local CMake and Visual Studio tree
├── run_tmnt2.bat                      # Deploy and run
├── data/portraits/                    # JPG portrait sources
│
├── src/
│   ├── System/PC/
│   │   ├── main.cpp                   # Entry and -wnd -noeval -dbg flags
│   │   ├── PCSystem.cpp               # Window, WND_NAME and WND_CLASS
│   │   └── PCDebug.cpp                # Console and debug log
│   │
│   ├── Game/System/
│   │   ├── Character/Character.cpp    # Physics, collision, playback and ChangeMotion mapping
│   │   ├── Hit/
│   │   │   ├── BodyHitManager.cpp     # Character and rock body collisions
│   │   │   ├── BodyHitData.hpp/.cpp   # Radius and position
│   │   │   └── HitAttackManager.cpp   # HitAttack and HitCatch damage
│   │   └── DataLoader/                # LPAC loading from TMNT.DAT and RegistEntityOnly
│   │
│   ├── Game/Component/Player/
│   │   ├── PlayerID.hpp/.cpp          # 12 fighter IDs and names at this revision
│   │   ├── PlayerTypes.hpp            # STATUS, FLAG and MOTIONNAMES
│   │   ├── PlayerCharacter.cpp        # Creation, CalcAttackPower, CheckAttackConnect and logs
│   │   ├── PlayerStateMachine.cpp     # State transitions and execution
│   │   ├── PlayerUtil.cpp             # Strength, consoles and sounds
│   │   ├── CarryConfig.hpp            # Head bones and carry height
│   │   ├── Manipulator.cpp            # Movement, attack, dash, jump, block and push input
│   │   ├── ConcretePlayerStatus/
│   │   │   ├── PlayerStatusBasic.cpp  # Idle, Walk, Run, Dash, DashCancel, DashFinish, Down, Tumbler
│   │   │   ├── PlayerStatusJump.cpp   # JumpReady, Jump, Jump2nd, JumpWall, Aerial, Touchdown
│   │   │   ├── PlayerStatusGuard.cpp  # GuardReady, Guard, GuardBack, GuardImpact, GuardFinish
│   │   │   ├── PlayerStatusAttack.cpp # Combos A..AABBC, AttackBCharge, AttackB, AttackRun, AttackKnife
│   │   │   ├── PlayerStatusThrow.cpp  # LiftChallenge, LiftSuccess, Lift, LiftWalk, Throw, ThrowBack
│   │   │   └── PlayerStatusDamage.cpp # Knock, Flyaway, CrashWall, Dindle, Stun, Sleep, Bind, Freeze
│   │   └── ConcretePlayerCharacter/
│   │       ├── BossAbilityUtil.hpp    # FireMagic, FindNearestEnemy, CBossChainAttack, HideChargeAura
│   │       ├── Shredder.hpp/.cpp      # ID_HOMELANDER
│   │       ├── MiyamotoUsagi.hpp/.cpp # ID_USAGI
│   │       ├── EliteGuard.hpp/.cpp    # ID_ELITE_GUARD
│   │       ├── Hun.hpp/.cpp           # ID_HUN
│   │       └── Leonardo/Raphael/Michelangero/Donatello/Slashuur/Casey/Karai/Splinter
│   │
│   ├── Game/Component/Module/
│   │   ├── ToGimmickMessageModule.cpp # Powerfull, Console and interactive floors
│   │   └── AccumulateModule.cpp       # Charge aura
│   │
│   ├── Game/Component/Effect/
│   │   ├── Magic.cpp / MagicManager.cpp # Projectiles and waves redirected to enemies
│   │   └── EffectManager.cpp          # Smoke, blade flashes and warps
│   │
│   ├── Game/Component/Gimmick/
│   │   ├── ConcreteGimmick/PushingGimmick.cpp     # Pushable 2x2 and 3x3 rocks
│   │   ├── MoveStrategy/PushingGimmickMove.cpp    # Push physics and 15° angle
│   │   └── ConcreteGimmick/ConsoleGimmick.cpp     # Interactive consoles
│   │
│   └── Game/Sequence/
│       ├── Menu/CharacterSelectSequence.cpp       # Selection screen
│       ├── Menu/ShredderPortraitData.hpp          # 128x256 portrait pixels
│       ├── Menu/CustomCharSelectData.hpp          # 128x256 ribbons and 128x16 names
│       └── Result/ResultSequence.cpp + ResultFaceData.hpp # Results and face icons
│
└── .agent/                            # Guides and rules
```

## 3. Actions and states

### Input mapping in Manipulator.cpp and PlayerTypes.hpp

The table uses PLAYERTYPES::STATUS names. Confirm keyboard bindings for the build being tested.

| Action | State or chain | Trigger | Implementation |
|---|---|---|---|
| Stand, walk, run | STATUS_IDLE, STATUS_WALK, STATUS_RUN | Arrows or stick | PlayerStatusBasic.cpp |
| Dash or cancel | STATUS_DASH, STATUS_DASH_CANCEL, STATUS_DASH_FINISH | DASH during movement or attack | PlayerStatusBasic.cpp |
| Single, double or wall jump | STATUS_JUMP_READY, STATUS_JUMP, STATUS_JUMP_2ND, STATUS_JUMP_WALL | JUMP on ground, in air or at wall | PlayerStatusJump.cpp |
| Guard and perfect block | STATUS_GUARD_READY, STATUS_GUARD, STATUS_GUARD_IMPACT | GUARD | PlayerStatusGuard.cpp |
| Light and heavy combo | A → AA → AAB / AAC → AABB / AABC → AABBB / AABBC | A and B in sequence, historically A/S/D on keyboard | PlayerStatusAttack.cpp |
| Running attack | STATUS_ATTACK_RUN | Attack after ≥1.0 s running | PlayerCharacter.cpp, RequestStatusMorphing |
| Aerial | STATUS_ATTACK_JUMP | Attack during jump or flight | Per-character CAttackJump |
| D charge | STATUS_ATTACK_B_CHARGE → STATUS_ATTACK_B | Tap for phase 0, hold 1/2/3 s for phases 1/2/3 | PlayerCharacter::CheckChargeTime and CAttackB |
| R special or shuriken | STATUS_ATTACK_KNIFE / STATUS_ATTACK_KNIFE_JUMP | SHOT, historically unrestricted for expansion fighters | PlayerCharacter::IsEnableAttackKnife and fighter code |
| Lift, carry, throw | STATUS_LIFT_CHALLENGE → LIFT_SUCCESS → LIFT / LIFT_WALK → THROW | GUARD + ATTACK_B near a liftable crate or enemy, then ATTACK_B | PlayerStatusThrow.cpp and CarryConfig.hpp |
| Heavy rock | STATUS_PUSH | Run into the face as Raphael, Casey or Hun (IsPowerfullCharacter) | ToGimmickMessageModule.cpp and CPush |
| Console | STATUS_CONSOLE | Attack facing the device as Donatello or Shredder (IsConsoleCharacter) | ToGimmickMessageModule.cpp and CConsole |

### Expansion fighter movement

| Fighter | Walk | Carry | Run | Dash / seconds | Jump | Air |
|---|---:|---:|---:|---|---:|---:|
| Shredder, enemy090 | 2.6 | 4.0 | 6.6 | 17.5 / 0.22 | 7.5 | 5.6 |
| MiyamotoUsagi, enemy085 | 3.0 | 4.4 | 7.6 | 21.0 / 0.22 | 7.7 | 6.0 |
| EliteGuard, enemy076 + enemy092 | 2.6 | 4.0 | 6.6 | 16.5 / 0.22 | 7.5 | 5.6 |
| Hun, enemy083 | 2.4 | 3.8 | 6.5 | 15.5 / 0.25 | 7.5 | 5.4 |

### Shredder, technical specialist

- Jump attack F2 descends diagonally. CTouchdown triggers F3 and ID_WINDPRESS size 2.0. AABBC finishes with F3 and size 3.0.
- D / CAttackB levels 0–3. Tap gives AA sword strike without magic. Level 1 finishes E with ID_THUNDER on up to three nearest enemies or 3.5 m ahead. Level 2 uses C timing marker 3 for two ID_SHRD_ELBALL shots from hand bones 3 and 4, size 4.0, speed 23.0, damage 12. Level 3 uses the AA marker to fire three ID_TENGSWORD waves right, center and left at speed 25.0 from sword bone 7.
- R chains B1 → B2 at 15 → B3 at 20 → B4. CConsole uses C for 1.2 s.

### Miyamoto Usagi, fast samurai

- JAttack in air. AABBC ends with DAttack3 and native close-range attack spheres.
- D tap gives a quick Counter without magic. Level 1 uses BB with ID_BLADE_FLASh at 0.6 s and ID_WINDPRESS at 1.0 s. Level 2 uses AAAAA for five sword strikes. Level 3 repeats BB with a flash at 0.6 s and wider size 1.6 wave at 1.0 s.
- R chains DAttack1 → DAttack2 toward the nearest enemy at speed 16 → DAttack3.

### Elite Guard, shadow ninja

- B in air. AABBC ends with a 1.0 s AAA spin moving at RunSpeed × 1.2.
- D tap spins forward in AAA for 0.65 s without clones. Levels 1–3 followed the boss CBunshinStatusObserver split. Rapid lateral shaking and sounds 4371 and 8449 preceded the split without a flash. One to three dark ENEMYID::ID_ELITE_FOOT_DUMMY_A clones (enemy092) emerged from the body, sliding right, then also left, then also forward. They fought for 12 seconds before disappearing.
- This version used ID_WARP_START behind the nearest enemy within 12 m then A on R. See later test results before relying on this behavior.

### Hun, strength specialist

- JAttack2 in air. AABBC ends with a strong circular D strike.
- D tap plays D without magic. Level 1 uses B at the marker with ID_WINDPRESS size 1.0, STATUS_FLYAWAY and camera shake. Level 2 uses heavy smash C. Level 3 uses B with size 1.6, STATUS_FLYAWAY and camera shake.
- R uses A with a forward step at 6.5 after 0.10 s. CPush and PlayerUtil::IsPowerfullCharacter enable heavy rock pushing.

## 4. Collision and magic

### BodyHit

Body spheres prevent physical overlap between characters and rocks. CCharacter::Initialize reads TMNTCHR from TMNT.DAT in Character.cpp. Hun.cpp adjusts the radius after `Initialize(&parameter)`.

```cpp
for (int32 i = 0; i < m_nNumBodyHitData; ++i)
{
    if (m_apBodyHitData[i])
        m_apBodyHitData[i]->SetHitRadius(0.60f); // Radius in meters
}
```

For pushers keep BodyHitRadius ≤ MapCollisionRadius (0.60f here) to avoid sideways deflection against a rock.

### World cylinder

WorldMap::CheckCollisionCharacterMove uses the cylinder against walls, platforms, floors and rock faces. CCharacter exposes protected m_collision after initialization.

```cpp
m_collision.m_fRadius = 0.60f;
m_collision.m_fHeight = 1.80f;
```

### HitCatch

Hurtboxes determine where hits can land. Inspect CCharacter::UpdateCollisionParameterForCatch in Character.cpp. `Character().SetEnableCatchHit(false)` temporarily disables reception during states such as falling or invincibility.

### HitAttack

TMNT.DAT motion data stores sword and punch damage spheres. In `CPlayerCharacter::CalcAttackPower(CHitAttackData& rAttack)`, `rAttack.SetPower(iPower)` sets power and `rAttack.SetTarget(CHitAttackData::TARGET_ENEMY_GIMMICK)` routes attacks toward enemies and gimmicks. Boss motions originally target players.

### CMagic and FireMagic

BossAbilityUtil.hpp supplies FireMagic for ID_SHRD_ELBALL, ID_WINDPRESS, ID_THUNDER and ID_TENGSWORD. MagicID.hpp lists magic, MagicSetup.cpp supplies defaults and EffectID.hpp lists visual effects without damage.

```cpp
// Type, origin, direction, owner, speed, size, damage.
// Zero size or damage selects the original magic value.
uint32 hMagic = FireMagic(MAGICID::ID_SHRD_ELBALL, &vPos, &vDir, m_pPlayerChr, 23.0f, 4.0f, 12);
if (hMagic)
    CMagicManager::SetChangeStatus(hMagic, CHitAttackData::STATUS_FLYAWAY);
```

## 5. Edit locations

| Task | File and entry point |
|---|---|
| Walk, run, dash, jump | ConcretePlayerCharacter constructor, parameter.m_feature fields m_fWalkMoveSpeed, m_fRunMoveSpeed, m_fDashMoveSpeed, m_fJumpInitializeSpeed |
| A, AA, AAB, RunAttack mappings | Character.cpp ChangeMotion under shredder, usagi, eliteguard or hun. Verify the destination exists in the original boss package. |
| D levels | Fighter CAttackB, s_apszMotion[4] and OnRun using FLAG_OCCURED_TIMING or GetMotionTime() threshold |
| R motion | Fighter s_a*Chain[] or STATUS_ATTACK_KNIFE. BOSSCHAINSTEP fields are motion name, speed, delay and duration. |
| Charge times | PlayerCharacter.cpp CheckChargeTime(float fTime, ...) |
| Motion speed | OnAttach sets `Character().SetCharacterFlag(CHARACTERTYPES::FLAG_MOTION_SPEED_CTRL)` and `Character().SetMotionSpeed(1.15f)`. Clear the flag in OnDetach. |
| Push | PlayerUtil.cpp IsPowerfullCharacter adds the PLAYERID. Register STATUS_PUSH and CPush in RegistStatus and check BodyHitRadius ≤ 0.60f. |
| Console | PlayerUtil.cpp IsConsoleCharacter adds the PLAYERID. Register STATUS_CONSOLE and CConsole in RegistStatus. |
| Carry height | CarryConfig.hpp nHeadBone and fAboveHeadBone |
| Embedded portraits | data/portraits/*.jpg → ShredderPortraitData.hpp, regenerate s_auCustomPortraitsBGRA[4][128*256] as 0xAARRGGBB |
| Slot 1–4 ribbons and names | CustomCharSelectData.hpp s_auCustomTurnBGRA and s_auCustomNameBGRA. CharacterSelectSequence.cpp s_aPage2ColorIdx and s_aPage2IconIdx control backgrounds and markers. |
| Window name | PCSystem.cpp CPCSystem::WND_NAME |
| Rock size, speed, angle | PushingGimmick.cpp and PushingGimmickMove.cpp, m_aPushingGimmickKindInfoList for speed and radius, RequestPlayerPushGimmick for 15° angle |
| Live diagnostics | game/tmnt2_debug.log, [DBG] categories [State], [Motion], [Boss], [Hit], [Carry], [Damage] |

## 6. Build and verify

Protect the original TMNT.DAT and synchronize PLAYERID::ID_MAX tables. With a matching cache use `cmake --build build/win_vs2026 --config Release --target TMNT2`. See [Windows](../../../rules/windows.md) for other directories. Close the game normally before running `.\run_tmnt2.bat`. The launcher deploys the Release executable as game/TMNT2_HD.exe and opens the live game/tmnt2_debug.log session.
