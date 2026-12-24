# Campaign awards

Training stays open. Press S at the offline fighter screen for Champions. Only the four turtles, earned forms and the current challenge reward are eligible as the player's pick there. The opponent remains open for practice. The original campaign party slots remain unchanged.

[TrainingProgress.hpp](../../../../src/Game/Component/GameMain/TrainingProgress.hpp) checks the selected campaign's area-clear states and Nexus round counts. [AreaPlaySequence.cpp](../../../../src/Game/Sequence/Area/AreaPlaySequence.cpp) compares the mask on entry with the result after the game updates the record and displays newly earned cards. A replay of an already cleared area keeps the award. Existing saves qualify through the same checks. This avoids changing the retail record layout. Campaign completion is the trigger. A KO in training is never recorded as a story clear.

| Clear | Forms |
| --- | --- |
| 02 / 56 | Hun A / B |
| 18 | Four Ninja Rats |
| 20 / 30 / 31 | Slashuur / Traximus / Spasmosaur |
| 38 / 40 / 58 | Feudal / regular / ultimate Shredder |
| 42 / 44 / 47 | Leather Head / Ultimate Ninja / Foot Mech Splinter |
| 52 through 55 | Elite Foot A through D and matching shadows |
| 57 | Karai |
| Battle Nexus D07 / D09 / D10 | Splinter / Usagi / Dorako |

These are area and round mappings, not per-hit defeat records. The training challenge reads the campaign loaded on the host. Champions is an offline selection option. The two-player LAN challenge uses unrestricted training. No extra bosses were written to the story party table. The area-02 gate was exercised in an isolated replay. Real boss clear, notification and reload tests still need coverage for each route.
