# Training combat verification

Windows Release SHA-256 `ccfc40de55254cacffcc3b35e016ad080079cbb9678188f456a8af5b2a8c893a`. The isolated game ran at 2560×1440. Each slot was loaded as P1 against Leonardo, or Raphael when P1 was Leonardo. The test used Warehouse and the Drainage arena for Leather Head.

- 12 player slots, 75 additional slots, 512 commands, 531 attempts and 36 charged commands.
- 509 commands reduced P2's training HP, 3 produced a measured non-damage outcome and 0 remain unconfirmed. Fugitoid has no authored attack set.
- The [runner](../../../../scripts/qa/strikes.mjs) records separate process logs and JSON in `build/strikes-final/`. Rebuild this report with `python -B scripts/remaster/strike-report.py strikes-final`.

The [stage probe](../../../../src/Game/Sequence/Stage/TrainingStrikeQA.inl) issues commands through player states or the same technique selector as guard plus attack. It prepares legal prerequisite states without scoring earlier combo stages. It checks all three charge levels. These are isolated action tests. They do not measure key timing, every phase of every combo, free play or visual fidelity. The extra roster uses [adapted actions](../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingActions.inl). Some throws use launch reactions. The dragon, water movement and drain do not replicate every story script. Projectile and effect counts are observations during the test window and do not establish which individual effect dealt damage.

Rows show the successful attempt or last retry. The opening motion can differ from the command. Trials 0, 1 and 2 start on the ground at nominal distances 1.52 (3.70 for ranged rigs), 2.45 and 1.03. Trials 3 and 4 use a jumping target at 3.85 and 1.55. Movement and body collisions can change separation. Sleep, throw and relocation have separate checks. HP is the actual damage recorded by the training health handler.

| Slot and fighter | Command | Opening motion | Trial | Contacts | Shots / effects | Result |
|---|---|---|---:|---:|---:|---|
| 0 Leonardo | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 0 Leonardo | AA | AA | 0 | 1 | 0 / 0 | 5 HP |
| 0 Leonardo | AAB | AAB | 0 | 2 | 0 / 0 | 10 HP |
| 0 Leonardo | AAC | AAC | 0 | 1 | 0 / 0 | 10 HP |
| 0 Leonardo | AABB | AABB | 0 | 1 | 0 / 0 | 15 HP |
| 0 Leonardo | AABC | AABC | 0 | 1 | 0 / 0 | 10 HP |
| 0 Leonardo | AABBB | AABBB | 0 | 4 | 0 / 0 | 15 HP |
| 0 Leonardo | AABBC | AABBC | 0 | 3 | 0 / 1 | 40 HP |
| 0 Leonardo | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 0 Leonardo | RunAttack | RunAttack | 0 | 2 | 0 / 0 | 10 HP |
| 0 Leonardo | JAttack | JAttack | 0 | 1 | 0 / 0 | 7 HP |
| 0 Leonardo | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 0 Leonardo | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 0 Leonardo | Charge1 | B | 0 | 2 | 0 / 1 | 20 HP |
| 0 Leonardo | Charge2 | B | 0 | 2 | 0 / 1 | 30 HP |
| 0 Leonardo | Charge3 | B | 0 | 2 | 0 / 1 | 50 HP |
| 1 Raphael | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 1 Raphael | AA | AA | 0 | 1 | 0 / 0 | 7 HP |
| 1 Raphael | AAB | AAB | 0 | 2 | 0 / 0 | 13 HP |
| 1 Raphael | AAC | AAC | 0 | 1 | 0 / 0 | Throw reaction |
| 1 Raphael | AABB | AABB | 0 | 2 | 0 / 0 | 17 HP |
| 1 Raphael | AABC | AABC | 0 | 2 | 0 / 0 | 10 HP |
| 1 Raphael | AABBB | AABBB | 0 | 1 | 0 / 0 | 18 HP |
| 1 Raphael | AABBC | AABBC | 0 | 3 | 0 / 1 | 52 HP |
| 1 Raphael | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 1 Raphael | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 15 HP |
| 1 Raphael | JAttack | JAttack1 | 0 | 1 | 0 / 0 | 7 HP |
| 1 Raphael | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 1 Raphael | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 1 Raphael | Charge1 | B | 0 | 1 | 0 / 1 | 15 HP |
| 1 Raphael | Charge2 | B | 0 | 1 | 0 / 1 | 15 HP |
| 1 Raphael | Charge3 | B | 0 | 1 | 0 / 1 | 30 HP |
| 2 Michelangelo | A | A | 0 | 2 | 0 / 0 | 5 HP |
| 2 Michelangelo | AA | AA | 0 | 2 | 0 / 0 | 6 HP |
| 2 Michelangelo | AAB | AAB | 0 | 1 | 0 / 0 | 10 HP |
| 2 Michelangelo | AAC | AAC | 0 | 4 | 0 / 0 | 15 HP |
| 2 Michelangelo | AABB | AABB | 0 | 2 | 0 / 0 | 15 HP |
| 2 Michelangelo | AABC | AABC | 0 | 1 | 0 / 0 | 10 HP |
| 2 Michelangelo | AABBB | AABBB | 0 | 3 | 0 / 0 | 15 HP |
| 2 Michelangelo | AABBC | AABBC | 0 | 2 | 0 / 5 | 35 HP |
| 2 Michelangelo | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 2 Michelangelo | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 15 HP |
| 2 Michelangelo | JAttack | JAttack | 0 | 2 | 0 / 0 | 2 HP |
| 2 Michelangelo | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 2 Michelangelo | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 2 Michelangelo | Charge1 | B | 0 | 2 | 0 / 1 | 20 HP |
| 2 Michelangelo | Charge2 | B | 0 | 2 | 0 / 3 | 30 HP |
| 2 Michelangelo | Charge3 | B | 0 | 2 | 0 / 5 | 50 HP |
| 3 Donatello | A | A | 0 | 3 | 0 / 0 | 5 HP |
| 3 Donatello | AA | AA | 0 | 2 | 0 / 0 | 5 HP |
| 3 Donatello | AAB | AAB | 0 | 3 | 0 / 0 | 10 HP |
| 3 Donatello | AAC | AAC | 0 | 2 | 0 / 0 | 13 HP |
| 3 Donatello | AABB | AABB | 0 | 3 | 0 / 0 | 17 HP |
| 3 Donatello | AABC | AABC | 0 | 1 | 0 / 0 | 6 HP |
| 3 Donatello | AABBB | AABBB | 0 | 3 | 0 / 0 | 15 HP |
| 3 Donatello | AABBC | AABBC | 0 | 6 | 0 / 0 | 39 HP |
| 3 Donatello | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 3 Donatello | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 5 HP |
| 3 Donatello | JAttack | JAttack1 | 0 | 3 | 0 / 0 | 13 HP |
| 3 Donatello | Shuriken | Shuriken | 0 | 1 | 0 / 1 | 5 HP |
| 3 Donatello | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 3 Donatello | Charge1 | B | 0 | 1 | 0 / 0 | 10 HP |
| 3 Donatello | Charge2 | B | 0 | 1 | 0 / 0 | 10 HP |
| 3 Donatello | Charge3 | B | 0 | 1 | 0 / 0 | 20 HP |
| 4 Slashuur | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 4 Slashuur | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 4 Slashuur | AAB | AAB | 0 | 1 | 0 / 0 | 15 HP |
| 4 Slashuur | AAC | AAC | 0 | 2 | 0 / 0 | 20 HP |
| 4 Slashuur | AABB | AABB | 0 | 1 | 0 / 0 | 15 HP |
| 4 Slashuur | AABC | AABC | 0 | 1 | 0 / 0 | 10 HP |
| 4 Slashuur | AABBB | AABBB | 0 | 1 | 0 / 0 | 5 HP |
| 4 Slashuur | AABBC | AABBC | 0 | 4 | 0 / 1 | 45 HP |
| 4 Slashuur | B | B | 0 | 1 | 0 / 0 | 30 HP |
| 4 Slashuur | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 15 HP |
| 4 Slashuur | JAttack | JAttack | 0 | 2 | 0 / 0 | 15 HP |
| 4 Slashuur | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 4 Slashuur | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 4 Slashuur | Charge1 | B | 0 | 2 | 0 / 1 | 50 HP |
| 4 Slashuur | Charge2 | B | 0 | 2 | 0 / 1 | 60 HP |
| 4 Slashuur | Charge3 | B | 0 | 2 | 0 / 1 | 100 HP |
| 5 Casey | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 5 Casey | AA | AA | 0 | 1 | 0 / 0 | 5 HP |
| 5 Casey | AAB | AAB | 0 | 1 | 0 / 0 | 10 HP |
| 5 Casey | AAC | AAC | 0 | 1 | 0 / 0 | 15 HP |
| 5 Casey | AABB | AABB | 0 | 1 | 0 / 0 | 15 HP |
| 5 Casey | AABC | AABC | 0 | 1 | 0 / 0 | 10 HP |
| 5 Casey | AABBB | AABBB | 0 | 1 | 0 / 0 | 15 HP |
| 5 Casey | AABBC | AABBC | 0 | 1 | 0 / 5 | 30 HP |
| 5 Casey | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 5 Casey | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 5 HP |
| 5 Casey | JAttack | JAttack | 0 | 3 | 0 / 0 | 30 HP |
| 5 Casey | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 5 Casey | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 5 Casey | Charge1 | B | 0 | 1 | 0 / 1 | 10 HP |
| 5 Casey | Charge2 | B | 0 | 1 | 0 / 3 | 10 HP |
| 5 Casey | Charge3 | B | 0 | 1 | 0 / 5 | 20 HP |
| 6 Karai | A | A | 0 | 2 | 0 / 0 | 5 HP |
| 6 Karai | AA | AA | 0 | 1 | 0 / 0 | 5 HP |
| 6 Karai | AAB | AAB | 0 | 1 | 0 / 0 | 10 HP |
| 6 Karai | AAC | AAC | 0 | 2 | 0 / 0 | 15 HP |
| 6 Karai | AABB | AABB | 0 | 2 | 0 / 0 | 15 HP |
| 6 Karai | AABC | AABC | 0 | 1 | 0 / 0 | 5 HP |
| 6 Karai | AABBB | AABBB | 0 | 4 | 0 / 0 | 15 HP |
| 6 Karai | AABBC | AABBC | 0 | 3 | 0 / 1 | 35 HP |
| 6 Karai | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 6 Karai | RunAttack | RunAttack | 0 | 2 | 0 / 0 | 20 HP |
| 6 Karai | JAttack | JAttack | 0 | 1 | 0 / 0 | 5 HP |
| 6 Karai | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 6 Karai | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 6 Karai | Charge1 | B | 0 | 2 | 0 / 1 | 25 HP |
| 6 Karai | Charge2 | B | 0 | 2 | 0 / 1 | 35 HP |
| 6 Karai | Charge3 | B | 0 | 1 | 0 / 1 | 30 HP |
| 7 Splinter | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 7 Splinter | AA | AA | 0 | 1 | 0 / 0 | 5 HP |
| 7 Splinter | AAB | AAB | 0 | 1 | 0 / 0 | 10 HP |
| 7 Splinter | AAC | AAC | 0 | 1 | 0 / 0 | 15 HP |
| 7 Splinter | AABB | AABB | 0 | 1 | 0 / 0 | 15 HP |
| 7 Splinter | AABC | AABC | 0 | 1 | 0 / 0 | 10 HP + sleep |
| 7 Splinter | AABBB | AABBB | 0 | 2 | 0 / 0 | 15 HP |
| 7 Splinter | AABBC | AABBC | 0 | 3 | 0 / 0 | 65 HP |
| 7 Splinter | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 7 Splinter | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP + sleep |
| 7 Splinter | JAttack | JAttack | 2 | 1 | 0 / 0 | 10 HP |
| 7 Splinter | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 7 Splinter | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 7 Splinter | Charge1 | B | 0 | 1 | 0 / 0 | 15 HP |
| 7 Splinter | Charge2 | B | 0 | 1 | 0 / 0 | 15 HP |
| 7 Splinter | Charge3 | B | 0 | 1 | 0 / 0 | 30 HP |
| 8 Shredder | A | A | 0 | 1 | 0 / 0 | 15 HP |
| 8 Shredder | AA | AA | 0 | 3 | 0 / 2 | 36 HP |
| 8 Shredder | AAB | C | 0 | 3 | 0 / 2 | 28 HP |
| 8 Shredder | AAC | AA | 0 | 1 | 0 / 0 | 20 HP |
| 8 Shredder | AABB | C | 0 | 3 | 0 / 2 | 28 HP |
| 8 Shredder | AABC | F3 | 0 | 1 | 0 / 0 | 16 HP |
| 8 Shredder | AABBB | F3 | 0 | 1 | 0 / 0 | 16 HP |
| 8 Shredder | AABBC | F3 | 0 | 1 | 0 / 1 | 10 HP |
| 8 Shredder | B | AA | 0 | 1 | 0 / 0 | 20 HP |
| 8 Shredder | RunAttack | AA | 0 | 1 | 0 / 0 | 20 HP |
| 8 Shredder | JAttack | F2 | 0 | 2 | 0 / 1 | 30 HP |
| 8 Shredder | Shuriken | B1 | 0 | 2 | 0 / 0 | 30 HP |
| 8 Shredder | JShuriken | E | 0 | 1 | 1 / 0 | 5 HP |
| 8 Shredder | Charge1 | E | 0 | 1 | 0 / 1 | 30 HP |
| 8 Shredder | Charge2 | C | 0 | 2 | 0 / 2 | 24 HP |
| 8 Shredder | Charge3 | AA | 0 | 7 | 0 / 6 | 100 HP |
| 9 Usagi | A | AAA | 0 | 5 | 0 / 0 | 15 HP |
| 9 Usagi | AA | Kick | 0 | 1 | 0 / 0 | 15 HP |
| 9 Usagi | AAB | Counter | 0 | 3 | 0 / 0 | 22 HP |
| 9 Usagi | AAC | BB | 0 | 4 | 0 / 0 | 30 HP |
| 9 Usagi | AABB | DAttack3 | 0 | 1 | 0 / 0 | 10 HP |
| 9 Usagi | AABC | BB | 0 | 4 | 0 / 0 | 30 HP |
| 9 Usagi | AABBB | AAAAA | 0 | 6 | 0 / 0 | 27 HP |
| 9 Usagi | AABBC | DAttack3 | 0 | 2 | 0 / 1 | 20 HP |
| 9 Usagi | B | Counter | 0 | 2 | 0 / 0 | 17 HP |
| 9 Usagi | RunAttack | DAttack3 | 0 | 1 | 0 / 0 | 10 HP |
| 9 Usagi | JAttack | JAttack | 0 | 1 | 0 / 0 | 18 HP |
| 9 Usagi | Shuriken | DAttack1 | 0 | 2 | 0 / 0 | 20 HP |
| 9 Usagi | JShuriken | JAttack | 0 | 1 | 1 / 0 | 5 HP |
| 9 Usagi | Charge1 | BB | 0 | 5 | 0 / 1 | 40 HP |
| 9 Usagi | Charge2 | AAAAA | 0 | 7 | 0 / 0 | 30 HP |
| 9 Usagi | Charge3 | DAttack3 | 0 | 2 | 0 / 1 | 30 HP |
| 10 Elite Guard | A | A | 0 | 2 | 0 / 0 | 2 HP |
| 10 Elite Guard | AA | B | 0 | 1 | 0 / 0 | 10 HP |
| 10 Elite Guard | AAB | A | 0 | 3 | 0 / 0 | 4 HP |
| 10 Elite Guard | AAC | A | 0 | 3 | 0 / 0 | 4 HP |
| 10 Elite Guard | AABB | AAA | 0 | 2 | 0 / 0 | 2 HP |
| 10 Elite Guard | AABC | B | 4 | 1 | 0 / 0 | 10 HP |
| 10 Elite Guard | AABBB | AAA | 0 | 1 | 0 / 0 | 1 HP |
| 10 Elite Guard | AABBC | AAA | 0 | 10 | 0 / 0 | 10 HP |
| 10 Elite Guard | B | AAA | 0 | 6 | 0 / 0 | 6 HP |
| 10 Elite Guard | RunAttack | A | 0 | 2 | 0 / 0 | 2 HP |
| 10 Elite Guard | JAttack | B | 0 | 1 | 0 / 0 | 18 HP |
| 10 Elite Guard | Shuriken | Run | 0 | 2 | 0 / 0 | 2 HP |
| 10 Elite Guard | JShuriken | AAC | 0 | 1 | 1 / 0 | 5 HP |
| 10 Elite Guard | Charge1 | G2 | 0 | 2 | 0 / 0 | 2 HP |
| 10 Elite Guard | Charge2 | G2 | 0 | 5 | 0 / 0 | 8 HP |
| 10 Elite Guard | Charge3 | G2 | 0 | 7 | 0 / 0 | 14 HP |
| 11 Hun | A | A | 0 | 4 | 0 / 0 | 30 HP |
| 11 Hun | AA | B | 0 | 1 | 0 / 0 | 20 HP |
| 11 Hun | AAB | C | 0 | 1 | 0 / 0 | 30 HP |
| 11 Hun | AAC | D | 0 | 4 | 0 / 0 | 17 HP |
| 11 Hun | AABB | B | 0 | 1 | 0 / 0 | 20 HP |
| 11 Hun | AABC | C | 0 | 1 | 0 / 0 | 30 HP |
| 11 Hun | AABBB | D | 0 | 4 | 0 / 0 | 17 HP |
| 11 Hun | AABBC | D | 0 | 4 | 0 / 1 | 22 HP |
| 11 Hun | B | D | 0 | 4 | 0 / 0 | 17 HP |
| 11 Hun | RunAttack | C | 0 | 1 | 0 / 0 | 30 HP |
| 11 Hun | JAttack | JAttack2 | 0 | 1 | 0 / 0 | 22 HP |
| 11 Hun | Shuriken | A | 0 | 4 | 0 / 0 | 30 HP |
| 11 Hun | JShuriken | JAttack1 | 0 | 1 | 1 / 0 | 5 HP |
| 11 Hun | Charge1 | B | 0 | 1 | 0 / 0 | 20 HP |
| 11 Hun | Charge2 | C | 0 | 1 | 0 / 0 | 30 HP |
| 11 Hun | Charge3 | D | 0 | 4 | 0 / 1 | 34 HP |
| 12 PURPLE DRAGON GANG | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 12 PURPLE DRAGON GANG | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 12 PURPLE DRAGON GANG | AAA | AAA | 0 | 1 | 0 / 0 | 15 HP |
| 12 PURPLE DRAGON GANG | B | B | 0 | 1 | 0 / 0 | 20 HP |
| 12 PURPLE DRAGON GANG | C | C | 0 | 2 | 1 / 1 | 40 HP |
| 12 PURPLE DRAGON GANG | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 20 HP |
| 13 FOOT NINJA SWORD | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 13 FOOT NINJA SWORD | AA | AA | 0 | 1 | 0 / 0 | 5 HP |
| 13 FOOT NINJA SWORD | AAA | AAA | 0 | 1 | 0 / 0 | 5 HP |
| 13 FOOT NINJA SWORD | B | B | 0 | 1 | 0 / 0 | 8 HP |
| 13 FOOT NINJA SWORD | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 7 HP |
| 14 FOOT NINJA STAFF | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 14 FOOT NINJA STAFF | AA | AA | 0 | 2 | 0 / 0 | 10 HP |
| 14 FOOT NINJA STAFF | AB | AB | 0 | 1 | 0 / 0 | 5 HP |
| 14 FOOT NINJA STAFF | B | B | 0 | 2 | 0 / 0 | 10 HP |
| 15 FEUDAL FOOT NINJA SWORD | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 15 FEUDAL FOOT NINJA SWORD | AA | AA | 0 | 1 | 0 / 0 | 5 HP |
| 15 FEUDAL FOOT NINJA SWORD | AAA | AAA | 0 | 1 | 0 / 0 | 10 HP |
| 15 FEUDAL FOOT NINJA SWORD | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 15 FEUDAL FOOT NINJA SWORD | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 15 HP |
| 16 FEUDAL FOOT NINJA STAFF | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 16 FEUDAL FOOT NINJA STAFF | AA | AA | 0 | 1 | 0 / 0 | 15 HP |
| 16 FEUDAL FOOT NINJA STAFF | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 17 UTROMS SECURITY PATROL | A | A | 0 | 2 | 0 / 0 | 6 HP |
| 17 UTROMS SECURITY PATROL | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 17 UTROMS SECURITY PATROL | C | C | 0 | 1 | 0 / 0 | 3 HP |
| 17 UTROMS SECURITY PATROL | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 5 HP |
| 18 FEDERATION SOLDIER | A | A | 0 | 2 | 0 / 0 | 5 HP |
| 18 FEDERATION SOLDIER | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 18 FEDERATION SOLDIER | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 5 HP |
| 19 MOBSTER | A1 | A1 | 0 | 1 | 0 / 1 | 5 HP |
| 19 MOBSTER | ADown1 | ADown1 | 0 | 1 | 0 / 1 | 5 HP |
| 20 FOOT NINJA ARCHER | A1 | A1 | 0 | 1 | 1 / 0 | 5 HP |
| 20 FOOT NINJA ARCHER | ADown1 | ADown1 | 0 | 2 | 1 / 1 | 15 HP |
| 20 FOOT NINJA ARCHER | AUp2 | AUp2 | 0 | 2 | 1 / 1 | 5 HP + sleep |
| 21 FEUDAL FOOT NINJA ARCHER | A1 | A1 | 0 | 1 | 1 / 0 | 5 HP |
| 21 FEUDAL FOOT NINJA ARCHER | ADown1 | ADown1 | 0 | 2 | 1 / 1 | 15 HP |
| 21 FEUDAL FOOT NINJA ARCHER | AUp2 | AUp2 | 0 | 2 | 1 / 1 | 5 HP + sleep |
| 22 FEDERATION SHOOTER | A1 | A1 | 0 | 1 | 0 / 1 | 5 HP |
| 22 FEDERATION SHOOTER | ADown1 | ADown1 | 0 | 1 | 0 / 1 | 5 HP |
| 22 FEDERATION SHOOTER | AUp2 | AUp2 | 0 | 1 | 0 / 1 | 5 HP |
| 23 EXO SUITED UTROMS | A1 | A1 | 0 | 1 | 0 / 1 | 5 HP |
| 23 EXO SUITED UTROMS | ADown1 | ADown1 | 0 | 1 | 0 / 1 | 5 HP |
| 24 CAPTAIN OF FEDERATION | A1 | A1 | 0 | 1 | 0 / 1 | 5 HP |
| 24 CAPTAIN OF FEDERATION | ADown1 | ADown1 | 0 | 1 | 0 / 1 | 5 HP |
| 25 LARGE MOBSTER | A | A | 0 | 3 | 0 / 0 | 15 HP |
| 25 LARGE MOBSTER | B | B | 0 | 4 | 0 / 0 | 16 HP |
| 25 LARGE MOBSTER | C | C | 0 | 1 | 0 / 0 | 15 HP |
| 25 LARGE MOBSTER | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP |
| 26 LARGE FOOT NINJA | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 26 LARGE FOOT NINJA | AA | AA | 0 | 1 | 0 / 0 | 15 HP |
| 26 LARGE FOOT NINJA | B | B | 0 | 4 | 0 / 0 | 48 HP |
| 26 LARGE FOOT NINJA | C | C | 0 | 1 | 0 / 0 | 25 HP |
| 26 LARGE FOOT NINJA | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 20 HP |
| 27 FEUDAL LARGE FOOT NINJA | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 27 FEUDAL LARGE FOOT NINJA | AA | AA | 0 | 1 | 0 / 0 | 8 HP |
| 27 FEUDAL LARGE FOOT NINJA | B | B | 0 | 4 | 0 / 0 | 40 HP |
| 27 FEUDAL LARGE FOOT NINJA | C | C | 0 | 1 | 0 / 0 | 15 HP |
| 27 FEUDAL LARGE FOOT NINJA | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP |
| 28 HEAVY FEDERATION | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 28 HEAVY FEDERATION | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 28 HEAVY FEDERATION | C | C | 0 | 1 | 0 / 0 | 15 HP |
| 28 HEAVY FEDERATION | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP |
| 29 LARGE EXO SUITED UTROMS | A | A | 0 | 3 | 0 / 0 | 15 HP |
| 29 LARGE EXO SUITED UTROMS | B | B | 0 | 5 | 0 / 0 | 25 HP |
| 29 LARGE EXO SUITED UTROMS | C | C | 0 | 6 | 0 / 0 | 30 HP |
| 29 LARGE EXO SUITED UTROMS | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP |
| 30 FOOT TECH NINJA | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 30 FOOT TECH NINJA | AA | AA | 0 | 1 | 0 / 0 | 8 HP |
| 30 FOOT TECH NINJA | AAA | AAA | 0 | 1 | 0 / 0 | 10 HP |
| 30 FOOT TECH NINJA | JAttack | JAttack | 0 | 1 | 0 / 1 | 10 HP |
| 31 FOOT SUMO NINJA | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 31 FOOT SUMO NINJA | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 31 FOOT SUMO NINJA | AAA | AAA | 0 | 2 | 0 / 0 | 20 HP |
| 31 FOOT SUMO NINJA | B | B | 0 | 2 | 0 / 0 | 30 HP |
| 31 FOOT SUMO NINJA | C | C | 0 | 1 | 0 / 1 | 30 HP |
| 32 FOOT GUNNER | A1 | A1 | 0 | 2 | 0 / 2 | 25 HP |
| 32 FOOT GUNNER | ADown1 | ADown1 | 0 | 2 | 0 / 2 | 25 HP |
| 32 FOOT GUNNER | AUp2 | AUp2 | 0 | 2 | 0 / 2 | 25 HP |
| 33 CAPTAIN OF FEUDAL FOOT NINJA | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 33 CAPTAIN OF FEUDAL FOOT NINJA | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 33 CAPTAIN OF FEUDAL FOOT NINJA | AAA | AAA | 0 | 1 | 0 / 0 | 10 HP |
| 33 CAPTAIN OF FEUDAL FOOT NINJA | JAttack | JAttack | 0 | 1 | 0 / 0 | 10 HP |
| 34 TRICERATION SOLDIER | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 34 TRICERATION SOLDIER | AA | AA | 0 | 1 | 0 / 0 | 15 HP |
| 34 TRICERATION SOLDIER | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 34 TRICERATION SOLDIER | C | C | 0 | 1 | 0 / 0 | 10 HP |
| 34 TRICERATION SOLDIER | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 15 HP |
| 35 TRICERATION SHOOTER | A1 | A1 | 0 | 1 | 0 / 1 | 10 HP |
| 35 TRICERATION SHOOTER | ADown1 | ADown1 | 0 | 1 | 0 / 1 | 10 HP |
| 35 TRICERATION SHOOTER | AUp2 | AUp2 | 0 | 1 | 0 / 1 | 10 HP |
| 36 TRICERATION FLYING HARNESS | A | A | 0 | 1 | 0 / 1 | 10 HP |
| 37 STONE BITER | A | A | 0 | 3 | 0 / 0 | 14 HP |
| 37 STONE BITER | B | B | 0 | 5 | 0 / 0 | 10 HP |
| 37 STONE BITER | C | C | 0 | 2 | 0 / 0 | 40 HP |
| 37 STONE BITER | RunAttack | RunAttack | 0 | 5 | 0 / 0 | 25 HP |
| 38 BERGOX | A | A | 0 | 3 | 0 / 0 | 16 HP |
| 38 BERGOX | B | B | 0 | 5 | 0 / 0 | 10 HP |
| 38 BERGOX | C | C | 0 | 2 | 0 / 0 | 30 HP |
| 38 BERGOX | RunAttack | RunAttack | 0 | 5 | 0 / 0 | 18 HP |
| 39 SPIDER MONSTER | A | A | 0 | 2 | 0 / 2 | 10 HP |
| 39 SPIDER MONSTER | B | B | 0 | 2 | 0 / 0 | 14 HP |
| 39 SPIDER MONSTER | C | C | 0 | 1 | 0 / 0 | 15 HP |
| 39 SPIDER MONSTER | D | D | 0 | 1 | 0 / 0 | 10 HP |
| 40 REDURION | A | A | 0 | 2 | 0 / 2 | 10 HP |
| 40 REDURION | B | B | 0 | 2 | 0 / 0 | 30 HP |
| 40 REDURION | C | C | 0 | 1 | 0 / 0 | 20 HP |
| 40 REDURION | D | D | 0 | 1 | 0 / 0 | 15 HP |
| 41 KING NAIL | A | A | 0 | 1 | 0 / 1 | 10 HP |
| 41 KING NAIL | B | B | 0 | 8 | 0 / 0 | 24 HP |
| 41 KING NAIL | C | C | 0 | 2 | 0 / 0 | 40 HP |
| 41 KING NAIL | D1 | D1 | 0 | 4 | 0 / 0 | 16 HP |
| 42 GREENPUS | A | A | 0 | 1 | 0 / 1 | 10 HP |
| 42 GREENPUS | B | B | 0 | 8 | 0 / 0 | 31 HP |
| 42 GREENPUS | C | C | 0 | 1 | 0 / 0 | 20 HP |
| 42 GREENPUS | D1 | D1 | 0 | 4 | 0 / 0 | 22 HP |
| 43 RAZORFIST | A | A | 0 | 1 | 0 / 0 | 8 HP |
| 43 RAZORFIST | B | B | 0 | 3 | 0 / 0 | 15 HP |
| 43 RAZORFIST | C | C | 0 | 2 | 0 / 0 | 15 HP |
| 43 RAZORFIST | D | D | 0 | 1 | 0 / 1 | 10 HP |
| 44 MAD MUNCHER | A | A | 0 | 1 | 0 / 0 | 20 HP |
| 44 MAD MUNCHER | B | B | 0 | 3 | 0 / 0 | 26 HP |
| 44 MAD MUNCHER | C | C | 0 | 2 | 0 / 0 | 17 HP |
| 44 MAD MUNCHER | D | D | 0 | 1 | 0 / 1 | 10 HP |
| 45 RYNOKK | A | A | 0 | 3 | 0 / 0 | 22 HP |
| 45 RYNOKK | B | B | 0 | 5 | 0 / 0 | 10 HP |
| 45 RYNOKK | C | C | 0 | 2 | 0 / 0 | 50 HP |
| 45 RYNOKK | RunAttack | RunAttack | 0 | 5 | 0 / 0 | 22 HP |
| 46 BLOOD SUCKER | A | A | 0 | 2 | 0 / 0 | 6 HP |
| 47 POISON BAT | A | A | 0 | 2 | 0 / 0 | 10 HP |
| 48 HYPNOSIS BAT | A | A | 0 | 3 | 0 / 1 | 20 HP + sleep |
| 49 BOMB BAT MECH | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 49 BOMB BAT MECH | B1 | B1 | 2 | 1 | 0 / 1 | 15 HP |
| 49 BOMB BAT MECH | B2 | B2 | 2 | 1 | 0 / 1 | 15 HP |
| 50 KURAGE | A1 | A1 | 1 | 1 | 1 / 1 | 1 HP |
| 50 KURAGE | B | B | 2 | 1 | 1 / 1 | 20 HP |
| 51 KABUTO | A1 | A1 | 0 | 1 | 0 / 1 | 5 HP |
| 52 UTROM SAUCER | A | A | 0 | 1 | 0 / 1 | 5 HP |
| 53 MOUSER ROBOT | A | A | 0 | 1 | 0 / 0 | 3 HP |
| 53 MOUSER ROBOT | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 53 MOUSER ROBOT | C1 | C1 | 0 | 1 | 0 / 2 | 10 HP |
| 54 MOUSER ROBOT B | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 54 MOUSER ROBOT B | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 54 MOUSER ROBOT B | C1 | C1 | 0 | 1 | 0 / 2 | 10 HP |
| 55 KROKODIL MOUSER | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 55 KROKODIL MOUSER | B | B | 0 | 1 | 0 / 0 | 20 HP |
| 55 KROKODIL MOUSER | C1 | C1 | 0 | 1 | 0 / 2 | 10 HP |
| 56 RAPTOR | A | A | 0 | 1 | 0 / 0 | 20 HP |
| 56 RAPTOR | B | B | 0 | 1 | 0 / 0 | 30 HP |
| 57 CARNIVOROUS PLANT | A | A | 0 | 1 | 0 / 0 | 15 HP |
| 57 CARNIVOROUS PLANT | B | B | 0 | 1 | 0 / 1 | 5 HP + bind |
| 58 MURAL CARNIVOROUS PLANT | A | A | 0 | 2 | 0 / 0 | 30 HP |
| 58 MURAL CARNIVOROUS PLANT | B | B | 0 | 1 | 0 / 1 | 5 HP + bind |
| 59 NINJA RATS A | AAA | AAA | 0 | 3 | 0 / 0 | 9 HP |
| 59 NINJA RATS A | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 59 NINJA RATS A | D | D | 0 | 1 | 0 / 0 | 5 HP |
| 59 NINJA RATS A | JSyuriken | JSyuriken | 0 | 1 | 1 / 0 | 5 HP |
| 60 NINJA RATS B | AAA | AAA | 0 | 3 | 0 / 0 | 9 HP |
| 60 NINJA RATS B | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 60 NINJA RATS B | D | D | 0 | 1 | 0 / 0 | 5 HP |
| 60 NINJA RATS B | JSyuriken | JSyuriken | 0 | 1 | 1 / 0 | 5 HP |
| 61 NINJA RATS C | AAA | AAA | 0 | 3 | 0 / 0 | 9 HP |
| 61 NINJA RATS C | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 61 NINJA RATS C | D | D | 0 | 1 | 0 / 0 | 5 HP |
| 61 NINJA RATS C | JSyuriken | JSyuriken | 0 | 1 | 1 / 0 | 5 HP |
| 62 NINJA RATS D | AAA | AAA | 0 | 3 | 0 / 0 | 9 HP |
| 62 NINJA RATS D | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 62 NINJA RATS D | D | D | 0 | 1 | 0 / 0 | 5 HP |
| 62 NINJA RATS D | JSyuriken | JSyuriken | 0 | 1 | 1 / 0 | 5 HP |
| 63 TRAXIMUS | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 63 TRAXIMUS | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 63 TRAXIMUS | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 63 TRAXIMUS | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 30 HP |
| 63 TRAXIMUS | JAttack1 | JAttack1 | 0 | 1 | 0 / 1 | 40 HP |
| 64 LEATHER HEAD | AAA | AAA | 0 | 4 | 0 / 1 | 40 HP |
| 64 LEATHER HEAD | B | B | 0 | 1 | 0 / 0 | 15 HP |
| 64 LEATHER HEAD | E1 | E1 | 0 | 1 | 0 / 1 | 15 HP |
| 64 LEATHER HEAD | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 20 HP |
| 64 LEATHER HEAD | Swim1 | Swim1 | 0 | 1 | 0 / 3 | 10 HP |
| 65 ELITE FOOT A | A | A | 0 | 3 | 0 / 0 | 4 HP |
| 65 ELITE FOOT A | AA | AA | 0 | 4 | 0 / 1 | 7 HP |
| 65 ELITE FOOT A | AAC | AA | 0 | 4 | 0 / 1 | 7 HP |
| 65 ELITE FOOT A | B | B | 3 | 1 | 0 / 0 | 10 HP |
| 65 ELITE FOOT A | Split | Idle | 0 | 3 | 0 / 0 | 4 HP |
| 66 ELITE FOOT B | A | A | 0 | 4 | 0 / 0 | 20 HP |
| 66 ELITE FOOT B | B1 | B1 | 0 | 4 | 0 / 1 | 14 HP |
| 66 ELITE FOOT B | C | C | 0 | 2 | 0 / 0 | 20 HP |
| 66 ELITE FOOT B | Split | Idle | 0 | 4 | 0 / 0 | 20 HP |
| 67 ELITE FOOT C | A | A | 0 | 4 | 0 / 0 | 8 HP |
| 67 ELITE FOOT C | B1 | B1 | 0 | 3 | 0 / 1 | 14 HP |
| 67 ELITE FOOT C | C | C | 0 | 5 | 3 / 0 | 22 HP |
| 67 ELITE FOOT C | Split | Idle | 0 | 5 | 0 / 0 | 10 HP |
| 68 ELITE FOOT D | A | A | 0 | 4 | 0 / 0 | 14 HP |
| 68 ELITE FOOT D | AA | AA | 0 | 3 | 0 / 1 | 16 HP |
| 68 ELITE FOOT D | AAC | AA | 0 | 3 | 0 / 1 | 16 HP |
| 68 ELITE FOOT D | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 68 ELITE FOOT D | Split | Idle | 0 | 2 | 0 / 0 | 13 HP |
| 69 ULTIMATE NINJA | AA | AA | 0 | 2 | 0 / 0 | 16 HP |
| 69 ULTIMATE NINJA | BBBB | BBBB | 0 | 10 | 0 / 0 | 20 HP |
| 69 ULTIMATE NINJA | Enmaku | Enmaku | 0 | 2 | 0 / 1 | 15 HP |
| 69 ULTIMATE NINJA | Fundou | Fundou | 0 | 2 | 1 / 0 | 10 HP |
| 69 ULTIMATE NINJA | JShuriken | JShuriken | 0 | 8 | 7 / 0 | 47 HP |
| 69 ULTIMATE NINJA | Ryu1 | Ryu1 | 0 | 2 | 0 / 3 | 40 HP + sleep |
| 69 ULTIMATE NINJA | Warp1 | Warp1 | 0 | 0 | 0 / 2 | Switched sides |
| 70 SPASMOSAUR | A1 | A1 | 0 | 1 | 0 / 0 | 3 HP |
| 70 SPASMOSAUR | A2 | A2 | 0 | 2 | 0 / 0 | 4 HP |
| 70 SPASMOSAUR | B2 | B2 | 0 | 1 | 0 / 0 | 5 HP |
| 70 SPASMOSAUR | C2 | C2 | 0 | 6 | 0 / 0 | 24 HP |
| 70 SPASMOSAUR | D | D | 0 | 2 | 0 / 1 | 20 HP |
| 70 SPASMOSAUR | E1 | E1 | 0 | 1 | 0 / 1 | 5 HP + bind |
| 70 SPASMOSAUR | E2 | E2 | 0 | 1 | 0 / 1 | Sleep |
| 71 HUN A | A | A | 0 | 4 | 0 / 0 | 20 HP |
| 71 HUN A | B | B | 0 | 1 | 0 / 0 | 20 HP |
| 71 HUN A | C | C | 0 | 1 | 0 / 1 | 20 HP |
| 71 HUN A | D | D | 0 | 4 | 0 / 0 | 16 HP |
| 71 HUN A | JAttack1 | JAttack1 | 0 | 2 | 0 / 1 | 25 HP |
| 71 HUN A | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 18 HP |
| 72 HUN B | A | A | 0 | 4 | 0 / 0 | 30 HP |
| 72 HUN B | B | B | 0 | 1 | 0 / 0 | 20 HP |
| 72 HUN B | C | C | 0 | 1 | 0 / 1 | 30 HP |
| 72 HUN B | D | D | 0 | 4 | 0 / 0 | 17 HP |
| 72 HUN B | JAttack1 | JAttack1 | 0 | 2 | 0 / 1 | 30 HP |
| 72 HUN B | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 20 HP |
| 73 KARAI | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 73 KARAI | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 73 KARAI | AAA | AAA | 0 | 2 | 0 / 0 | 20 HP |
| 73 KARAI | AAB | AAB | 0 | 1 | 0 / 0 | 15 HP |
| 73 KARAI | AAC | AAC | 0 | 2 | 0 / 0 | 30 HP |
| 73 KARAI | B | B | 0 | 2 | 0 / 0 | 30 HP |
| 73 KARAI | BB | BB | 0 | 4 | 0 / 0 | 32 HP |
| 73 KARAI | C1 | C1 | 0 | 1 | 0 / 2 | 50 HP |
| 73 KARAI | D | D | 0 | 1 | 0 / 0 | 15 HP |
| 73 KARAI | Dash1 | Dash1 | 0 | 1 | 0 / 1 | 10 HP |
| 73 KARAI | Dash2 | Dash2 | 0 | 1 | 0 / 1 | 10 HP |
| 73 KARAI | JAttack1 | JAttack1 | 0 | 2 | 0 / 1 | 20 HP |
| 73 KARAI | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP |
| 73 KARAI | JKunai | JKunai | 0 | 5 | 5 / 0 | 25 HP |
| 74 MIYAMOTO USAGI | AAA | AAA | 0 | 6 | 0 / 0 | 20 HP |
| 74 MIYAMOTO USAGI | AAAAA | AAAAA | 0 | 8 | 0 / 1 | 33 HP |
| 74 MIYAMOTO USAGI | BB | BB | 0 | 4 | 0 / 2 | 30 HP |
| 74 MIYAMOTO USAGI | DAttack1 | DAttack1 | 0 | 2 | 0 / 0 | 20 HP |
| 74 MIYAMOTO USAGI | DAttack2 | DAttack2 | 0 | 1 | 0 / 0 | 10 HP |
| 74 MIYAMOTO USAGI | DAttack3 | DAttack3 | 0 | 1 | 0 / 0 | 10 HP |
| 74 MIYAMOTO USAGI | Kick | Kick | 0 | 1 | 0 / 0 | 15 HP |
| 74 MIYAMOTO USAGI | JAttack | JAttack | 0 | 4 | 0 / 0 | 20 HP |
| 74 MIYAMOTO USAGI | Counter | Counter | 0 | 2 | 0 / 0 | 17 HP |
| 74 MIYAMOTO USAGI | GM2 | GM2 | 0 | 1 | 0 / 0 | 15 HP |
| 75 FOOT MECH SPLINTER | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 75 FOOT MECH SPLINTER | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 75 FOOT MECH SPLINTER | AAA | AAA | 0 | 1 | 0 / 0 | 10 HP |
| 75 FOOT MECH SPLINTER | AAB | AAB | 0 | 2 | 0 / 1 | 22 HP |
| 75 FOOT MECH SPLINTER | AAC | AAC | 0 | 3 | 0 / 1 | 35 HP |
| 75 FOOT MECH SPLINTER | B | B | 0 | 1 | 0 / 1 | 15 HP |
| 75 FOOT MECH SPLINTER | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP + sleep |
| 75 FOOT MECH SPLINTER | JAttack | JAttack | 0 | 1 | 0 / 0 | 10 HP |
| 75 FOOT MECH SPLINTER | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 10 HP |
| 75 FOOT MECH SPLINTER | Shuriken | Shuriken | 0 | 1 | 0 / 1 | 5 HP |
| 75 FOOT MECH SPLINTER | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 76 SLASHUUR | A | A | 0 | 2 | 0 / 0 | 4 HP |
| 76 SLASHUUR | AA | AA | 0 | 2 | 0 / 0 | 6 HP |
| 76 SLASHUUR | AAA | AAA | 0 | 3 | 0 / 0 | 15 HP |
| 76 SLASHUUR | AAB | AAB | 0 | 1 | 0 / 0 | 5 HP |
| 76 SLASHUUR | AAC | AAC | 0 | 2 | 0 / 0 | 12 HP |
| 76 SLASHUUR | C1 | C1 | 0 | 1 | 0 / 1 | 30 HP + sleep |
| 76 SLASHUUR | D1 | D1 | 0 | 1 | 0 / 2 | 12 HP |
| 76 SLASHUUR | DAttack | DAttack | 0 | 3 | 3 / 0 | 30 HP |
| 76 SLASHUUR | E1 | E1 | 0 | 2 | 0 / 4 | 25 HP |
| 76 SLASHUUR | B | B | 0 | 2 | 0 / 0 | 10 HP |
| 76 SLASHUUR | JAttack | JAttack | 0 | 2 | 0 / 0 | 20 HP |
| 76 SLASHUUR | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 10 HP |
| 76 SLASHUUR | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP |
| 76 SLASHUUR | JShuriken | JShuriken | 0 | 2 | 0 / 2 | 25 HP |
| 76 SLASHUUR | Shuriken | Shuriken | 0 | 2 | 0 / 2 | 25 HP |
| 77 SHREDDER | A | A | 0 | 2 | 0 / 3 | 24 HP |
| 77 SHREDDER | Dash1 | Dash1 | 0 | 1 | 0 / 0 | 12 HP |
| 77 SHREDDER | Dash2 | Dash2 | 0 | 1 | 0 / 0 | 12 HP |
| 78 FEUDAL JAPAN SHREDDER | A | A | 0 | 1 | 0 / 0 | 10 HP |
| 78 FEUDAL JAPAN SHREDDER | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 78 FEUDAL JAPAN SHREDDER | B1 | B1 | 0 | 1 | 0 / 1 | 10 HP |
| 78 FEUDAL JAPAN SHREDDER | C | C | 0 | 2 | 0 / 3 | 24 HP |
| 78 FEUDAL JAPAN SHREDDER | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 15 HP |
| 79 ULTIMATE SHREDDER | A | A | 0 | 1 | 0 / 0 | 15 HP |
| 79 ULTIMATE SHREDDER | AA | AA | 0 | 1 | 0 / 0 | 20 HP |
| 79 ULTIMATE SHREDDER | B1 | B1 | 0 | 1 | 0 / 1 | 15 HP |
| 79 ULTIMATE SHREDDER | C | C | 0 | 2 | 0 / 3 | 24 HP |
| 79 ULTIMATE SHREDDER | E | E | 0 | 1 | 0 / 2 | 30 HP |
| 79 ULTIMATE SHREDDER | F1 | F1 | 0 | 1 | 0 / 1 | 10 HP |
| 79 ULTIMATE SHREDDER | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 20 HP |
| 80 DORAKO | AA | AA | 0 | 2 | 0 / 2 | 10 HP |
| 80 DORAKO | B | B | 0 | 1 | 0 / 0 | 5 HP |
| 80 DORAKO | D1 | D1 | 0 | 2 | 0 / 0 | 10 HP |
| 80 DORAKO | E | E | 0 | 1 | 0 / 0 | 5 HP |
| 80 DORAKO | F1 | F1 | 0 | 1 | 0 / 2 | 20 HP |
| 80 DORAKO | JAttack1 | JAttack1 | 0 | 1 | 0 / 1 | 5 HP |
| 80 DORAKO | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 5 HP |
| 81 ELITE FOOT SHADOW A | A | A | 0 | 3 | 0 / 0 | 4 HP |
| 81 ELITE FOOT SHADOW A | AA | AA | 0 | 4 | 0 / 1 | 7 HP |
| 81 ELITE FOOT SHADOW A | AAC | AA | 0 | 4 | 0 / 1 | 7 HP |
| 81 ELITE FOOT SHADOW A | B | B | 3 | 1 | 0 / 0 | 10 HP |
| 82 ELITE FOOT SHADOW B | A | A | 0 | 4 | 0 / 0 | 20 HP |
| 82 ELITE FOOT SHADOW B | B1 | B1 | 0 | 4 | 0 / 1 | 14 HP |
| 82 ELITE FOOT SHADOW B | C | C | 0 | 2 | 0 / 0 | 20 HP |
| 83 ELITE FOOT SHADOW C | A | A | 0 | 4 | 0 / 0 | 8 HP |
| 83 ELITE FOOT SHADOW C | B1 | B1 | 0 | 3 | 0 / 1 | 14 HP |
| 83 ELITE FOOT SHADOW C | C | C | 0 | 5 | 3 / 0 | 22 HP |
| 84 ELITE FOOT SHADOW D | A | A | 0 | 4 | 0 / 0 | 14 HP |
| 84 ELITE FOOT SHADOW D | AA | AA | 0 | 3 | 0 / 1 | 16 HP |
| 84 ELITE FOOT SHADOW D | AAC | AA | 0 | 3 | 0 / 1 | 16 HP |
| 84 ELITE FOOT SHADOW D | B | B | 0 | 1 | 0 / 0 | 10 HP |
| 85 SPLINTER | A | A | 0 | 1 | 0 / 0 | 5 HP |
| 85 SPLINTER | AA | AA | 0 | 1 | 0 / 0 | 10 HP |
| 85 SPLINTER | AAA | AAA | 0 | 1 | 0 / 0 | 10 HP |
| 85 SPLINTER | AAB | AAB | 0 | 2 | 0 / 1 | 22 HP |
| 85 SPLINTER | AAC | AAC | 0 | 3 | 0 / 1 | 35 HP |
| 85 SPLINTER | B | B | 0 | 1 | 0 / 1 | 15 HP |
| 85 SPLINTER | RunAttack | RunAttack | 0 | 1 | 0 / 0 | 10 HP + sleep |
| 85 SPLINTER | JAttack | JAttack | 0 | 1 | 0 / 0 | 10 HP |
| 85 SPLINTER | Nage1 | Nage1 | 0 | 1 | 0 / 0 | 10 HP |
| 85 SPLINTER | Shuriken | Shuriken | 0 | 1 | 1 / 0 | 5 HP |
| 85 SPLINTER | JShuriken | JShuriken | 0 | 1 | 1 / 0 | 5 HP |
| 86 FUGITOID | No authored attack | — | — | — | — | Movement only |
