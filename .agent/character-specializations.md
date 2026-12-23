# Character Specializations & Authentic Abilities

All four expansion characters are implemented in independent files under `src/Game/Component/Player/ConcretePlayerCharacter/` using their original boss assets, animations, and timing markers (`BossAbilityUtil.hpp`). See `complete-modding-guide-ar.md` for the full Arabic reference & modding guide.

---

## 1. Shredder (`CShredder` — `Shredder.hpp` / `Shredder.cpp`)
- **Original Boss Reference:** `090UltimateShredder.cpp` (`enemy090`, `Common/Stage/ST58OB1.lpac`).
- **Movement Stats:** Walk `2.6`, LiftWalk `4.0`, Run `6.6`, Dash `17.5` (`0.22s`), Jump `7.5`, Aerial `5.6`.
- **Specialization:** Tech / Console hacking (`PlayerUtil::IsConsoleCharacter`, `Shredder::CConsole` using `"C"` for `1.2s`).
- **Special Attack (`D` / `CAttackB`):**
  - **Tap (`0`):** `"AA"` melee cleave (no magic).
  - **Charge 1 (`1`):** `"E"` — fires `MAGICID::ID_THUNDER` at motion end on up to 3 nearest enemies.
  - **Charge 2 (`2`):** `"C"` — fires 2 `MAGICID::ID_SHRD_ELBALL` orbs (bones 3 & 4, scale `4.0`, speed `23.0`, dmg `12`) at the 3rd timing marker.
  - **Charge 3 (`3`):** `"AA"` — fires 3 `MAGICID::ID_TENGSWORD` waves (center/left/right, speed `25.0`) from sword bone `7` at timing marker.
- **Combo Finisher (`AABBC`):** `"F3"` slam + 1 `MAGICID::ID_WINDPRESS` (scale `3.0`).
- **Utility (`R` / `STATUS_ATTACK_KNIFE`):** `CBossChainAttack` — `"B1"` -> `"B2"` (speed `15`) -> `"B3"` (speed `20`) -> `"B4"`.
- **Jump Attack (`CAttackJump` + `CTouchdown`):** Aerial `"F2"`, landing into `"F3"` + `ID_WINDPRESS` (scale `2.0`).

---

## 2. Miyamoto Usagi (`CMiyamotoUsagi` — `MiyamotoUsagi.hpp` / `MiyamotoUsagi.cpp`)
- **Original Boss Reference:** `085MiyamotoUsagi.cpp` (`enemy085`, `Common/Stage/ST60X_D09.lpac`).
- **Movement Stats:** Walk `3.0`, LiftWalk `4.4`, Run `7.6`, Dash `21.0` (`0.22s`), Jump `7.7`, Aerial `6.0` (fastest character).
- **Special Attack (`D` / `CAttackB`):**
  - **Tap (`0`):** `"Counter"` fast melee slash.
  - **Charge 1 (`1`):** `"BB"` — `EFFECTID::ID_BLADE_FLASh` at `0.6s` + `MAGICID::ID_WINDPRESS` at `1.0s`.
  - **Charge 2 (`2`):** `"AAAAA"` 5-hit flurry.
  - **Charge 3 (`3`):** `"BB"` — `EFFECTID::ID_BLADE_FLASh` at `0.6s` + wide `ID_WINDPRESS` (scale `1.6`) at `1.0s`.
- **Combo Finisher (`AABBC`):** `"DAttack3"` melee finish.
- **Utility (`R` / `STATUS_ATTACK_KNIFE`):** `CBossChainAttack` — `"DAttack1"` -> `"DAttack2"` (dash speed `16` to nearest enemy) -> `"DAttack3"`.
- **Jump Attack (`CAttackJump`):** Native `"JAttack"`.

---

## 3. Elite Guard (`CEliteGuard` — `EliteGuard.hpp` / `EliteGuard.cpp`)
- **Original Boss Reference:** `076EliteFootA.cpp` & `BaseEliteFootChr.cpp` (`enemy076` + `enemy092` dummy clone, `Common/Stage/ST52FB.lpac`).
- **Movement Stats:** Walk `2.6`, LiftWalk `4.0`, Run `6.6`, Dash `16.5` (`0.22s`), Jump `7.5`, Aerial `5.6`.
- **Special Attack (`D` / `CAttackB`):**
  - **Tap (`0`):** `"AAA"` spinning weapon strike (`0.65s`, forward movement `RunSpeed * 0.9`).
  - **Charge 1 / 2 / 3:** Summons **1 / 2 / 3** friendly shadow clones (`ENEMYID::ID_ELITE_FOOT_DUMMY_A` / `enemy092`, `SetFriendlyAlly(12.0f)`).
- **Combo Finisher (`AABBC`):** `"AAA"` spin attack (`1.0s`, forward velocity `RunSpeed * 1.2`).
- **Utility (`R` / `STATUS_ATTACK_KNIFE`):** `CAttackWarp` — warps behind nearest enemy (range `12m`, `EFFECTID::ID_WARP_START`) and strikes with `"A"`.
- **Jump Attack (`CAttackJump`):** Native `"B"`.

---

## 4. Hun (`CHun` — `Hun.hpp` / `Hun.cpp`)
- **Original Boss Reference:** `083Hun.cpp` & `BaseHunChr.cpp` (`enemy083`, `Common/Stage/ST56NB.lpac`).
- **Movement Stats:** Walk `2.4`, LiftWalk `3.8`, Run `6.5`, Dash `15.5` (`0.25s`), Jump `7.5`, Aerial `5.4`.
- **Specialization:** Power / Heavy rock pushing (`PlayerUtil::IsPowerfullCharacter`, `Hun::CPush`, body-hit radius clamped to `0.60f` to match Raphael/Casey).
- **Special Attack (`D` / `CAttackB`):**
  - **Tap (`0`):** `"D"` spinning double-arm strike (no magic).
  - **Charge 1 (`1`):** `"B"` — `MAGICID::ID_WINDPRESS` (scale `1.0`, `STATUS_FLYAWAY`, camera shake) at `FLAG_OCCURED_TIMING`.
  - **Charge 2 (`2`):** `"C"` heavy smash.
  - **Charge 3 (`3`):** `"B"` — super `ID_WINDPRESS` (scale `1.6`, `STATUS_FLYAWAY`, camera shake) at `FLAG_OCCURED_TIMING`.
- **Combo Finisher (`AABBC`):** `"D"` spinning finisher.
- **Utility (`R` / `STATUS_ATTACK_KNIFE`):** `CBossChainAttack` — `"A"` punch with forward gap-close (`speed 6.5`, `delay 0.10s`).
- **Jump Attack (`CAttackJump`):** Heavy aerial drop `"JAttack2"`.
