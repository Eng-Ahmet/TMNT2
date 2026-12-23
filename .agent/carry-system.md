# Carry (lift/throw) system – expansion characters

Turtles anchor the carried object at bone 3 (left hand) because their Nage* motions raise the hands overhead.
Enemy rigs (Shredder/Usagi/Elite/Hun) have no overhead-carry motion, so the anchor is derived from each rig's own
head bone (`CarryConfig.hpp`): `anchor = head bone world pos + fAboveHeadBone`.

| Character | head bone | above head | native Nage1 grab (THROW hit data) |
|---|---|---|---|
| Shredder | 10 | 0.500 | yes |
| Usagi | 10 | 0.776 | no -> synthetic catch sphere |
| Elite Guard | 10 | 0.368 | no -> synthetic catch sphere |
| Hun | 11 | 0.410 | yes |

Values come from the bind-pose dump (scratch/dump_skeleton.ps1): (mesh top - head joint) + 6.3% of height clearance
(estimate from the Raphael rig). **Needs in-game tuning**: watch `[DBG][Carry]` lines in `tmnt2_debug.log`.

Code: `PlayerStatusThrow.cpp` (`Throw::SendPositionCommon`, `CLiftChallenge::OnRun` synthetic catch).
Heavy objects remain Raphael/Casey only (original design). Motion remaps: `Character.cpp` (Nage2->LIFT_SUCCESS, Nage3->THROW).
During THROW/LIFT states the motion hit data of the four characters is suppressed (`CalcAttackPower`).
