# Combat audit – D / R abilities (playable expansion)

Attack count, animation count and effect count are independent. Effects use motion markers, elapsed clip time or the end of the animation, depending on the ability. Charge aura is shown only while charging (`HideChargeAura`).

| Char | D1 | D2 | D3 | AABBC | R |
|---|---|---|---|---|---|
| Shredder | `E`: thunder at motion end | `C`: 2 elballs at 3rd timing | `AA`: Tengu fan | `F3`: 1 WindPress | chain B1/B2/B3/B4 |
| Usagi | `BB`: flash and WindPress | `AAAAA` melee | `DAttack3` | `DAttack3` melee | DAttack1/2/3 |
| Hun | `B`: 1 WindPress (FLYAWAY, cam shake) | `C` melee | `D` melee | `D` melee | `A` punch (+gap-close, engine-level) |
| Elite | bunshin 1/2/3 friendly clones (summon once) | | | `AAA` spin | forward Run then `A` |

Fixes: vanish-explosion friendly fire (Magic.cpp), target override only for expansion IDs, duplicate stacked magics removed.
Telemetry: `[DBG][Boss]` (start/end/motion/time, timing marks), `[DBG][Hit]` (every hit result), `[DBG][Carry]`.
Known risk: if a motion has no timing marker the log prints "finished without reaching its timing marker".
