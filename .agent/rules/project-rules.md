# TMNT 2: Battle Nexus — Project & Modding Rules

## Core Rules
1. **Never overwrite original game assets:** `TMNT.DAT`, `TMNTE.DAT`, `WaveData.bin`, `SeData.bin`, `TrSeData.bin`, and `TMNT2_original.exe` in `game/` are strictly read-only (and `game/` is gitignored).
2. **Use authentic original resources:** New playable characters must reuse original models, textures, skeletons, animations, and effects from `TMNT.DAT` via `CDataLoader::RegistEntityOnly(...)`. Never invent fake abilities or substitute unrelated models.
3. **Character independence:** Every playable expansion character must live in its own `.hpp`/`.cpp` pair under `src/Game/Component/Player/ConcretePlayerCharacter/` and must not inherit another character's weapon trails or effects (e.g., never assign `CLeonardoAccumulateModule` to non-Leonardo characters).
4. **Preserve original combat identity & damage:** Keep original fighting styles, combos, hit detection, and base damage values. Only apply moderate movement and attack-speed tuning (+10% to +18%).
5. **Keep all `PLAYERID::ID_MAX` tables synchronized:** Whenever `PLAYERID::VALUE` changes in `PlayerID.hpp`, update all `static_assert` tables (`PlayerID.cpp`, `PlayerUtil.cpp`, `GameSound.cpp`, `BaseGeneralEnemyAI.cpp`, `BaseNinjaRatsAI.cpp`, `FootprintsModule.cpp`, `EnbuSequence.cpp`) and all `switch (idPlayer)` handlers.
6. **Maintain safe Release resource pools:** Keep `TEXTURE_SET_NUM`, `MODEL_CLUMP_NUM`, `MOTION_PACKAGE_NUM`, and `MAGIC_*_MAX_NUM` at `256` (and `CHAnimation` pools expanded) so 4-character expansion teams never overflow in Release builds.
7. **Prevent animation soft-locks:** Whenever an enemy motion set lacks a player-only one-shot motion (such as `Dash2`), guard status transitions with a duration fallback in `PlayerStatusBasic.cpp` / concrete status classes so `IsMotionEnd()` on a looping animation never freezes the player.
8. **Verify Release after runtime changes.** Follow the [Windows guide](windows.md) to select a matching build directory. Build the TMNT2 Release target, launch through `run_tmnt2.bat` and check the new session log and affected behavior. Preserve the retail executable. Deployment targets `game/TMNT2_HD.exe`.
