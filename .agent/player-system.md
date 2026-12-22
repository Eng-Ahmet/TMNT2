# Player System Architecture

## Core Classes
- **`PLAYERID::VALUE`** (`src/Game/Component/Player/PlayerID.hpp` / `.cpp`):
  - `0..3`: Original Turtles (`ID_LEO`, `ID_RAP`, `ID_MIC`, `ID_DON`)
  - `4..7`: Unlockable Characters (`ID_SLA`, `ID_CAS`, `ID_KAR`, `ID_SPL`)
  - `8..11`: Playable Boss Expansion (`ID_HOMELANDER` = Shredder, `ID_USAGI` = Miyamoto Usagi, `ID_ELITE_GUARD` = Foot Elite Guard, `ID_HUN` = Hun)
- **`CPlayerCharacter`** (`PlayerCharacter.hpp` / `.cpp`):
  - Factory `CPlayerCharacter::New(idChr, costume)` instantiates each character's independent class.
  - `CalcAttackPower(CHitAttackData&)` preserves original damage scaling and enforces `TARGET_ENEMY_GIMMICK` so enemy-rig attacks properly hit enemies and destructible objects.
  - `CheckAttackConnect()` provides a `GetMotionEndTime() * 0.42f` combo-chain window when enemy motion parameters have `0.0f` chain connect times.
  - `IsEnableAttackKnife()` always returns `true` for `idPlayer >= ID_HOMELANDER` so boss speed/warp dashes work without requiring shuriken ammo.
- **`CPlayerStateMachine` & `CStatus`**:
  - Default statuses registered in `CStatus::RegistDefaultForStateMachine(...)`:
    - `PlayerStatusBasic.cpp` — `Idle`, `Walk`, `Run`, `Dash`, `DashFinish` (with `0.12s` safety exit for custom characters whose `Dash2` maps to a looping motion).
    - `PlayerStatusJump.cpp` — `JumpReady` (`1.6x` snappy takeoff for custom characters), `Jump`, `Jump2nd` (forced motion restart + air-dash effect for crisp double jump), `JumpWall`, `Aerial`.
    - `PlayerStatusAttack.cpp` — `AttackA`, `AttackAA`, `AttackAAB`, `AttackAAC`, `AttackAABB`, `AttackAABC`, `AttackAABBB`, `AttackAABBC`, `AttackBCharge`, `AttackB`, `AttackKnife`, `AttackRun`.
    - `PlayerStatusThrow.cpp` — `LiftChallenge`, `LiftSuccess`, `Lift`, `LiftWalk`, `Throw` (custom characters carry objects cleanly above their head at `foot.y + 1.95f` / `2.35f` instead of turtle bone 3).
- **`CAccumulateModule`** (`src/Game/Component/Module/AccumulateModule.cpp`):
  - Expansion characters use a neutral `CAccumulateModule(pCharacter)` with no turtle weapon-trail units so Leonardo's dual-katana glow never appears on them.
- **Friendly Magic Retargeting** (`src/Game/Component/Effect/Magic.cpp`):
  - When a `CMagic` configured as `FEATURE_ATTACK_TO_PLAYER` or `FEATURE_ATTACK_TO_PLAYER_MAPOBJ` is cast by a `TYPE_PLAYER` character, `CMagic::CheckAttack()` automatically retargets it to `CHitAttackData::TARGET_ENEMY_GIMMICK`.
