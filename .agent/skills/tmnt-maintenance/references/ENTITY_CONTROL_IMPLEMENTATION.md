# Control adapter

[TrainingEntity.cpp](../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingEntity.cpp) is a training-only CPlayerCharacter implementation. The session maps each extra pick onto an unused temporary player slot for loading. Activity, animation set and model use the selected enemy ID. The retail save arrays retain their original sizes. A selected native expansion fighter keeps its normal slot. [Training.cpp](../../../../tests/Training.cpp) iterates every ordered pair and checks slot separation and duplicate rejection.

Movement supports ground locomotion, airborne steering and rooted attacks. Attacks select clips from the current rig. The light chain checks AA and AAA. Moving and jumping can select authored attacks. Guard plus attack cycles indexed techniques. Ranged adapters use shot or magic IDs and a timing event or a fraction of clip duration. The training adapter skips the pre-existing expansion fallback melee sphere. Strike and catch wireframes use the collision spheres that reach the engine tests. The display excludes projectile geometry and the separate body push volumes.

The CPU uses distance, elapsed time and deterministic choices for local and network consistency. The mixed mode varies its actions by time. It does not duplicate each actor's story AI. Special sequences involving throws, summons, armor, environmental objects, boss phases, cutscene scripts or additional weapons need separate behavioral checks. The HUD timer is clip time, not a measured frame-advantage readout.

## Action routing and replay

[The catalog generator](../../../../scripts/remaster/roster.py) groups motion phases into ordered sequences and keeps the full clip list for the viewer. [TrainingActions.inl](../../../../src/Game/Component/Player/ConcretePlayerCharacter/TrainingActions.inl) handles release events, original projectile IDs and player-owned magic. The PC loader reads the filtered stage archive. Development effect lists are unavailable in the retail data. The original actor slots and roster indices do not change. The new paths are training adaptations. Throws with an enemy capture controller use a player launch response. Slashuur uses an adapted close-range throw and an area drain. The dragon effect uses the selected rig's smoke and magic instead of the encounter's spline path.

For the [combat sweep](TRAINING_ATTACK_RESULTS.md), stage one independent clean installation under `build/roster-worker1/UltraAudit` and repeat through worker 6. Restore the image bundle in each and copy the Release executable into each game folder as `TMNT_Strikes.exe`. Run from the repository root. The QA flags only run the isolated exercise in an audit folder. The runner's exit code covers launch and sample collection. The report also checks the executable digest, command list, opening clips and outcomes.

```powershell
$env:TMNT_SWEEP_WORKERS='6'
$env:TMNT_STRIKE_BATCH='strikes-final'
node scripts/qa/strikes.mjs
python -B scripts/remaster/strike-report.py strikes-final
```
