# Character Specializations & Authentic Abilities

All four expansion characters are implemented in independent files under `src/Game/Component/Player/ConcretePlayerCharacter/` using their original boss assets and abilities from `src/Game/Component/Enemy/ConcreteEnemyCharacter/`.

---

## 1. Shredder (`CShredder` — `Shredder.hpp` / `Shredder.cpp`)
- **Original Boss Reference:** `090UltimateShredder.cpp` (`enemy090`, `Common/Stage/ST58OB1.lpac`).
- **Movement Stats:** Walk `2.6`, Run `6.6`, Dash `17.5`, Jump `8.6`, Aerial `6.6`.
- **Weapon Validation:** Uses native `enemy090` bladed armor & Tengu Sword with neutral `CAccumulateModule` (zero Leonardo sword trail or wave references).
- **Special Attack (`D` / `CAttackB`):**
  - **Level 1 (`B1`):** Fires `MAGICID::ID_TENGSWORD` crimson energy wave.
  - **Level 2 (`B2`):** Fires `ID_TENGSWORD` + 2 `MAGICID::ID_SHRD_ELBALL` electric bombs.
  - **Level 3 (`B3`):** Fires `ID_TENGSWORD` + 3 `ID_SHRD_ELBALL` bombs + `MAGICID::ID_THUNDER` sky lightning strike.
- **Combo Finisher (`AABBC` / `F3`):** Ground slam shockwave (`ID_WINDPRESS`) + 3 forward `ID_THUNDER` strikes.
- **Utility / Speed Button (`STATUS_ATTACK_KNIFE`):** `CAttackWarpDash` — Lightning warp dash (`EFFECTID::ID_WARP_START` + `EFFECTID::ID_SHRD_ELEC` + `B2`).
- **Jump Attack (`CAttackJump`):** Aerial slam (`F2`).

---

## 2. Miyamoto Usagi (`CMiyamotoUsagi` — `MiyamotoUsagi.hpp` / `MiyamotoUsagi.cpp`)
- **Original Boss Reference:** `085MiyamotoUsagi.cpp` (`enemy085`, `Common/Stage/ST60X_D09.lpac`).
- **Movement Stats:** Walk `3.0`, Run `7.6`, Dash `21.0`, Jump `9.2`, Aerial `7.2` (fastest character).
- **Special Attack (`D` / `CAttackB`):** Authentic samurai iaido flash (`EFFECTID::ID_BLADE_FLASh`) + forward lunge + wind burst (`MAGICID::ID_WINDPRESS`), scaling across charge levels 1–3.
- **Combo Finisher (`AABBC` / `DAttack3`):** `EFFECTID::ID_BLADE_FLASh` + `MAGICID::ID_WINDPRESS`.
- **Utility / Speed Button (`STATUS_ATTACK_KNIFE`):** `CAttackSpeedDash` — Ultra-fast katana dash (`DAttack2` + `EFFECTID::ID_BLADE_FLASh`).
- **Jump Attack (`CAttackJump`):** Native `JAttack`.

---

## 3. Elite Guard (`CEliteGuard` — `EliteGuard.hpp` / `EliteGuard.cpp`)
- **Original Boss Reference:** `076EliteFootA.cpp` & `BaseEliteFootChr.cpp` (`enemy076` + `enemy092` dummy clone, `Common/Stage/ST52FB.lpac`).
- **Movement Stats:** Walk `2.6`, Run `6.6`, Dash `16.5`, Jump `8.5`, Aerial `6.2`.
- **Special Attack (`D` / `CAttackB` — Authentic Bunshin Shadow Clones):**
  - **Level 1:** Summons **1** friendly dark shadow clone (`ENEMYID::ID_ELITE_FOOT_DUMMY_A` / `enemy092`).
  - **Level 2:** Summons **2** friendly shadow clones.
  - **Level 3:** Summons **3** friendly shadow clones.
  - **Friendly Ally System (`CEnemyCharacter::SetFriendlyAlly`):** Clones treat all players/turtles as allies, target `TARGET_ENEMY_GIMMICK`, automatically seek and slash the nearest living enemy using `A`, `AA`, `AAA`, `B`, and vanish cleanly after 12 seconds.
- **Combo Finisher (`AABBC` / `B`):** Authentic spin-dash burst (`EFFECTID::ID_ALL_DASH2`).
- **Utility / Speed Button (`STATUS_ATTACK_KNIFE`):** `CAttackDashWarp` — Shadow warp lunge (`EFFECTID::ID_WARP_START` + `EFFECTID::ID_ALL_DASH2` + `AAB`).
- **Jump Attack (`CAttackJump`):** Spinning polearm drop (`B`).

---

## 4. Hun (`CHun` — `Hun.hpp` / `Hun.cpp`)
- **Original Boss Reference:** `083Hun.cpp` & `BaseHunChr.cpp` (`enemy083`, `Common/Stage/ST56NB.lpac`).
- **Movement Stats:** Walk `2.4`, Run `6.5`, Dash `15.5`, Jump `9.0`, Aerial `5.4`.
- **Special Attack (`D` / `CAttackB`):** Authentic ground shockwave (`MAGICID::ID_WINDPRESS`) + burst smoke (`EFFECTID::ID_WHITESMOKE`), scaling across charge levels 1–3.
- **Combo Finisher (`AABBC` / `JAttack3`):** Heavy ground shockwave (`ID_WINDPRESS`) + `ID_WHITESMOKE`.
- **Utility / Speed Button (`STATUS_ATTACK_KNIFE`):** `CAttackBurstDash` — Brawler burst shoulder charge (`C` + `EFFECTID::ID_WHITESMOKE`).
- **Jump Attack (`CAttackJump`):** Heavy aerial drop (`JAttack2`).
