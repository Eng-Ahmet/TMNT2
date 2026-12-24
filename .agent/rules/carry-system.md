# Carry (lift/throw) system – expansion characters

Turtles anchor the carried object at bone 3 (right hand, offset laterally to local `-X` overhead) because their Nage* motions raise the hands overhead.
Enemy rigs (Shredder/Usagi/Elite/Hun) have no overhead-carry motion, so `Throw::SendPositionCommon` derives the anchor from each rig's own head bone (`CarryConfig.hpp`):
- **Gimmicks (`CThrowingGimmick`):** `OnLift` rotates the gimmick `-90°` around Z (so its `+Y` length extends along local `+X` / character left) and adds `+fOffsetH` to Y. We offset the anchor to local `-X` by `GetLiftRadius() * 0.90f` (replicating the Turtle right-hand offset) and add `m_fGimmickAboveHead` so every barrel/box/rock/desk sits dead-center directly above the character's head.
- **Characters (enemies / Fugitoid):** anchored centered at `head bone + m_fAboveHeadBone` with a relaxed horizontal follow threshold (`1.25m`).

| Character | head bone | character above head | gimmick above head |
|---|---|---|---|
| Shredder | 10 | 0.450 | 0.280 |
| Usagi | 10 | 0.650 | 0.450 |
| Elite Guard | 10 | 0.380 | 0.250 |
| Hun | 11 | 0.400 | 0.250 |

- **Grabbing (`CLiftChallenge::OnRun`):** All 4 expansion characters use a unified front `STATUS_THROW` catch sphere (`TARGET_ENEMY_GIMMICK`, `power = 20`) while raw boss-motion hit spheres are suppressed in `PlayerCharacter::CalcAttackPower` so they cleanly grab both gimmicks and enemies/Fugitoid without breaking barrels or punching targets away.
- **Throwing (`CThrow`, `CThrowBack`):** Played crisply (`1.5x` / `1.4x`, capped to `0.42s` / `0.50s`), launching centered objects straight forward with `20` impact damage on thrown enemies.

### Manual rear throw for CarryConfig characters

While carrying an enemy (LIFT or LIFT_WALK), tap F (ATTACK_A) to release behind the current facing. D (ATTACK_B) keeps the forward throw. A rear grab that goes straight from LIFT_CHALLENGE to THROW_BACK is still automatic. Only the manual branch sends MESSAGEID_THROW and logs [DBG][BackThrow]. The arm pose uses a backward sweep over the existing mapped clip. Objects retain their original controls.
