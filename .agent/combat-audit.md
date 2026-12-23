# Combat audit – D / R abilities (original boss behaviour)

Attack count, animation count and effect count are independent. Effects spawn at the motion's `FLAG_OCCURED_TIMING`
marker (not on key press). Charge aura is shown only while charging (`HideChargeAura`).

| Char | D1 | D2 | D3 | AABBC | R |
|---|---|---|---|---|---|
| Shredder | `AA`: Tengu fan, 3 swords = 3 events | `C`: 2 elballs at 3rd timing | `E`: 1 thunder per target (<=3) at motion end | `F3`: 1 WindPress | chain B1/B2/B3/B4 |
| Usagi | `AAA` melee | `AAAAA` melee | `BB`: visual flash @0.6s + 1 WindPress @1.0s | `DAttack3` melee | DAttack1/2/3 |
| Hun | `B`: 1 WindPress (FLYAWAY, cam shake) | `C` melee | `D` melee | `D` melee | `A` punch (+gap-close, engine-level) |
| Elite | bunshin 1/2/3 friendly clones (summon once) | | | `AAC` spin | warp behind target + `A` |

Fixes: vanish-explosion friendly fire (Magic.cpp), target override only for expansion IDs, duplicate stacked magics removed.
Telemetry: `[DBG][Boss]` (start/end/motion/time, timing marks), `[DBG][Hit]` (every hit result), `[DBG][Carry]`.
Known risk: if a motion has no timing marker the log prints "finished without reaching its timing marker".
