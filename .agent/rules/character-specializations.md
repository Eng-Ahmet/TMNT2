# Character Specializations & Authentic Abilities

All four expansion characters are implemented in independent files under `src/Game/Component/Player/ConcretePlayerCharacter/` using their original boss assets, animations, and timing markers (`BossAbilityUtil.hpp`, `ExpansionCombatSystem.hpp`). See the [modding guide](../skills/tmnt-maintenance/references/modding-guide.md) for action mappings, collision and edit locations.

## Global Expansion Standards
- **ELITE_GUARD Movement Standard (`ApplyEliteGuardMovementStandard`):** All 4 new characters share the same fast, fluid, responsive movement profile: Walk `2.8`, LiftWalk `4.2`, Run `7.0`, Dash `17.5` (`0.20s`, smooth `0.07s` momentum decay, no dash light flashes), Jump `7.6`, Aerial `5.8`, AerialAccel `12.5`, plus smooth `0.08s` default skeletal blending (`Character.cpp`) and zero teleportation.
- **Limited `R` Ammunition:** All 4 new characters strictly consume real HUD shuriken ammunition (`GetShurikenNum() > 0`, `AddShurikenNum(-1)`, clamped to `[0, m_nShurikenMax]`) in `IsEnableAttackKnife`, `ShootingKnife`, and `CBossChainAttack`. At `0` ammo, `R` is disabled.
- **Standing vs Moving `F` (`STATUS_ATTACK_A` vs `STATUS_ATTACK_RUN`):** Pressing `F` while idle executes the standing melee attack; pressing `F` while walking/running executes the full-length forward-momentum moving attack (`STATUS_ATTACK_RUN`: Shredder `"AA"`, Usagi `"DAttack3"`, Elite Guard `"AAC"`, Hun `"C"`), protected against false flat-ground aerial aborts, and chains seamlessly into `AA` / `AAC`.
- **Simultaneous Jump + Attack (`CExpansionAttackJump`):** All 4 new characters attack while jumping, rising, or falling without canceling the jump arc, with synchronized aerial hit registration and guaranteed damage.
- **ELITE_GUARD-Reference Advanced AI System (`ExpansionAIController.hpp` + `ManipulatorHomelander.cpp`):**
  - Modeled directly on `076EliteFootA.cpp` / `BaseEliteAI.cpp` / `BaseEliteFootAI.cpp` (`0.20s` baseline reaction cadence, `2.0m` melee spacing, `3.6m` incoming-attack threat detection, difficulty & stage-tier progression scaling `0.13s..0.26s`, multi-AI target spread registry).
  - Auto-enabled for any CPU/non-human controller slot (`m_nControllerNo >= IGamepad::Max()`), and live-toggleable in gameplay with **`F9`** on PC for testing/autopilot (with instant human override).
  - Distinct per-character AI personalities: **Elite Guard** (tactical shadow assassin), **Hun** (heavy adaptive bruiser & gap-closer), **Shredder** (relentless close/mid warlord), **Miyamoto Usagi** (precision counter-samurai).
  - Fully integrated with real combo unlocks, 3-level combat energy thresholds, limited `R` ammunition, guard/evade/counterattack windows, and wall-slide steering — zero cheating stats or unearned abilities.
  - Elite Guard's friendly shadow clones (`EnemyCharacter.cpp`) also run upgraded ELITE_GUARD flanking, target-spreading, `7.0 m/s` approach, and threat-evade AI using upright attacks (`"A"`, `"AAC"`, `"B"`).
- **Progressive Stage Celebrations (`EnbuProc.cpp`):** Stage completion MVP celebrations evolve across 4 stage progression tiers (Early -> Intermediate -> Advanced -> Final/Nexus) with per-stage choreography variation, `0.18s` smooth crossfade blending, and coordinated rhythmic sway.

## Progressive Combo & 3-Level Combat Energy System (`ExpansionCombatSystem.hpp`)
- **Per-Player Clamped Energy Pool (`0..100`):**
  - Accumulates from landing melee/aerial/special hits (`+8` normal, `+12` finisher/running), crystal pickups (Red `+40`, Green/White `+30`, Orange `+100`), and holding `D` (`+38/s`, or `+120/s` with Charge-Time-Cut).
  - **Level 1 (Basic):** `30` energy (unlocked from Tier 0+).
  - **Level 2 (Intermediate):** `65` energy (unlocked at Tier 1+ or Charge Level 1+).
  - **Level 3 (Advanced):** `100` energy (unlocked at Tier 2+ or Charge Level 2+).
  - Strict verification & consumption via `ExpansionCombat::ConsumeEnergyForLevel`: no energy ability activates without sufficient energy and progression tier; insufficient energy safely downgrades to the highest affordable tier or quick-tap `0`.
- **Progressive Sequential Button Combos (`F` = `ATTACK_A`, `D` = `ATTACK_B`, `F+D` = `ATTACK_C`):**
  - **Tier 0 (Early):** `F -> F`, `F -> F -> F` (`AAB`), `F -> F -> D` (`AAC`), `Walk+F -> F`.
  - **Tier 1 (Intermediate):** unlocks `F -> D` (`AAC`), `F -> D -> F` (`AAB`), `D(tap) -> F -> F` (`ATTACK_B -> A -> AA`), `F -> F -> F -> D` / `F -> F -> F -> F` (`AABB`), `F -> F -> D -> D` (`AABB`).
  - **Tier 2+ (Advanced / Final):** unlocks `F -> F -> F -> (F+D)` (`AABC`), `F -> F -> F -> F -> F` (`AABBB`), and **Energy-Empowered Finishers** (`AABBC`: `F -> F -> F -> D` or `F -> F -> F -> F -> D` when energy ≥ 30, consuming 30 energy for a character-specific empowered finish).
  - CheckAttackConnect uses the playback clock. A missing marker (reported as clip end) opens the expansion window at 42%. The window stays open until a valid request or a state change.

---

## 1. Shredder (`CShredder` — `Shredder.hpp` / `Shredder.cpp`)
- **Original Boss Reference:** `090UltimateShredder.cpp` (`enemy090`, `Common/Stage/ST58OB1.lpac`).
- **Specialization:** Tech / Console hacking (`PlayerUtil::IsConsoleCharacter`, `Shredder::CConsole` using `"C"` for `1.2s`).
- **Energy Charging Abilities (`D` / `CAttackB`):**
  - **Tap (`0`, 0 energy):** `"AA"` Heavy Tengu Sword melee cleave (chains `D -> F -> F` at Tier ≥ 1).
  - **Level 1 (`30` energy):** `"E"` — Targeted Thunder Strikes (`MAGICID::ID_THUNDER`) on up to 3 nearest hostile enemies at motion end.
  - **Level 2 (`65` energy):** `"C"` — Twin Electric Orbs (2 `MAGICID::ID_SHRD_ELBALL`, bones 3 & 4, scale `4.0`, speed `23.0`, dmg `12`) at 3rd timing marker.
  - **Level 3 (`100` energy):** `"AA"` — Triple Tengu Sword Barrage (3 `MAGICID::ID_TENGSWORD` waves fan, speed `25.0`, sword bone `7`) + camera shake.
- **Combo Finisher (`AABBC`):** `"F3"` slam + `ID_WINDPRESS` (`scale 3.0` `STATUS_FLYAWAY` + camera shake when empowered with 30 energy; `scale 1.6` without energy).
- **Utility (`R`, consumes 1 ammo):** `CBossChainAttack` — `"B1"` -> `"B2"` (speed `15`) -> `"B3"` (speed `20`) -> `"B4"`.
- **Jump Attack (`CExpansionAttackJump` + `CTouchdown`):** Aerial `"F2"`, landing into `"F3"` + `ID_WINDPRESS` (`scale 2.0`).

---

## 2. Miyamoto Usagi (`CMiyamotoUsagi` — `MiyamotoUsagi.hpp` / `MiyamotoUsagi.cpp`)
- **Original Boss Reference:** `085MiyamotoUsagi.cpp` (`enemy085`, `Common/Stage/ST60X_D09.lpac`).
- **Energy Charging Abilities (`D` / `CAttackB`):**
  - **Tap (`0`, 0 energy):** `"Counter"` fast rabbit-samurai iaijutsu slash (chains `D -> F -> F` at Tier ≥ 1).
  - **Level 1 (`30` energy):** `"BB"` — Blade Flash (`0.6s`) + Precision Wind Press (`1.0s`, `scale 1.0`) 1.5m ahead.
  - **Level 2 (`65` energy):** `"AAAAA"` — Advancing 5-Hit Samurai Flurry (8 hit spheres + smooth `0.65x` forward pressure).
  - **Level 3 (`100` energy):** `"DAttack3"` — Grand Advancing Iaijutsu Gale: `1.15x` forward lunge + Blade Flash (`0.15s`) + Wide Wind Press (`0.25s`, `scale 1.7`, `STATUS_FLYAWAY`) + camera shake.
- **Combo Finisher (`AABBC`):** `"DAttack3"` finish (adds Blade Flash + `ID_WINDPRESS` `scale 1.4` when empowered with 30 energy).
- **Utility (`R`, consumes 1 ammo):** `CBossChainAttack` — `"DAttack1"` -> `"DAttack2"` (dash speed `16` to nearest hostile enemy) -> `"DAttack3"`.
- **Jump Attack (`CExpansionAttackJump`):** Native `"JAttack"`.

---

## 3. Elite Guard (`CEliteGuard` — `EliteGuard.hpp` / `EliteGuard.cpp`)
- **Original Boss Reference:** `076EliteFootA.cpp` & `BaseEliteFootChr.cpp` (`enemy076` + `enemy092` dummy clone, `Common/Stage/ST52FB.lpac`).
- **Energy Charging Abilities (`D` / `CAttackB`, zero warp light flashes):**
  - **Tap (`0`, 0 energy):** `"AAA"` spinning weapon strike (two loops at 1.10x, forward movement `RunSpeed * 0.9`; chains `D -> F -> F` at Tier ≥ 1).
  - **Level 1 (`30` energy):** Authentic shadow vibration (`0.32s`) -> **1** dark shadow clone peels out of body (`12s` friendly ally).
  - **Level 2 (`65` energy):** Authentic shadow vibration -> **2** flanking dark shadow clones (`12s`) + Elite Guard immediately chains into an advancing `"AAC"` twin-blade lunge (`1.15x` run speed).
  - **Level 3 (`100` energy):** Authentic shadow vibration -> **3** elite shadow clones (`15s`) + Elite Guard immediately chains into an advancing `"AAA"` shadow whirlwind (`1.25x` run speed, two loops at 1.15x) alongside his 3 clones.
- **Combo Finisher (`AABBC`):** `"AAA"` spin attack (`1.0s`, `1.2x` run speed) — peels **1** flanking shadow clone (`10s`, no light flash) out of his spin when empowered with 30 energy.
- **Utility (`R`, consumes 1 ammo):** `CBossChainAttack` — smooth high-speed `"Run"` shadow rush (`18.0 m/s`, zero teleportation, zero light flash) straight to nearest hostile enemy, followed immediately by `"A"` blade strike.
- **Jump Attack (`CExpansionAttackJump`):** Native `"B"`.

---

## 4. Hun (`CHun` — `Hun.hpp` / `Hun.cpp`)
- **Original Boss Reference:** `083Hun.cpp` & `BaseHunChr.cpp` (`enemy083`, `Common/Stage/ST56NB.lpac`).
- **Specialization:** Power / Heavy rock pushing (`PlayerUtil::IsPowerfullCharacter`, `Hun::CPush`, body-hit radius clamped to `0.60f` to match Raphael/Casey).
- **Energy Charging Abilities (`D` / `CAttackB`):**
  - **Tap (`0`, 0 energy):** `"D"` spinning double-arm strike (chains `D -> F -> F` at Tier ≥ 1).
  - **Level 1 (`30` energy):** `"B"` — Seismic Shockwave Slam: `ID_WINDPRESS` (`scale 1.0`, `STATUS_FLYAWAY`) + camera shake `(0.65, 0.9, 7)` at timing marker.
  - **Level 2 (`65` energy):** `"C"` — Armored Juggernaut Bull-Charge Smash: surges forward at `11.0 m/s` (`0.05..0.34s`) into his crushing heavy overhead smash + impact shake.
  - **Level 3 (`100` energy):** `"D"` — Titan Earthquake Whirlwind: advances through enemies at `1.25x` run speed while spinning, unleashing a massive `ID_WINDPRESS` (`scale 1.8`, `STATUS_FLYAWAY`) + heavy camera shake `(1.0, 1.2, 10)` at `t >= 0.30s`.
- **Combo Finisher (`AABBC`):** `"D"` spinning finisher (triggers empowered `ID_WINDPRESS` `scale 1.3` `STATUS_FLYAWAY` + camera shake when empowered with 30 energy).
- **Utility (`R`, consumes 1 ammo):** `CBossChainAttack` — `"A"` punch with forward gap-close (`speed 6.5`, `delay 0.10s`).
- **Jump Attack (`CExpansionAttackJump`):** Heavy aerial drop `"JAttack2"`. The archive marks this clip PLAYMODE_STOP. The playable version calls PlayMotion() on entry.
