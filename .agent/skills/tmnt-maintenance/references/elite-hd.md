# Elite Guard combat and texture tests

## Combat

- R follows DIK_R → FUNCTION_SHOT. Base characters retain the original throw. Grounded Guard ammunition is spent when the dash begins, using Run then A. Check direction, height and line of sight before selecting the nearest target. Without a target the dash remains free.
- Expansion fighters fire one aerial projectile per accepted request at the timing marker or after 120 ms if absent. Unlock and ammunition requirements remain.
- The next attack request persists through at least 80% of the moving strike. In build 262C0E95 moving F → F → D produced AAC → A → AAC. At 22:41:02 the earlier path repeated AAC three times.
- G2 is the charge stance. A short tap gives two AAA spins. Successful charging splits after 0.32 seconds. Actual energy determines shadow count. Position jitter is limited to about 0.14 world units.
- Impact and recovery use motion completion with a fallback limit for expansion fighters. All four rigs lack Piyori, so stun extends YFront. A slope test recorded stun interrupted by another strike. Uninterrupted recovery still needs testing.

## Display and session evidence

- The launcher uses detail2x. Compare via `run_tmnt2.bat native`. Archives remained unchanged.
- Load-time processing calculates edges and alpha while preserving logical dimensions. Missing source detail cannot be recovered. Resident replacements have a 128 MiB limit. Exclusions include tiny textures, multiple mip levels and MainFont, which uses pixel coordinates.
- Phase1 artifacts include pre-elite-hd.zip, verify-media.py, textures.csv and clips.csv. Structural checks covered 10,313 images and 8,664 motion clips including duplicates. Before memory limits, 10,155 images met size, level and name criteria.
- Run 38680592 at 2560×1440 showed distorted title lettering when MainFont was enlarged. An exclusion was added before retesting. Stage logs showed 52 maptex textures and all four character textures. Hun fell and recovered twice. Guard completed R dash then A, a 0.52-second D spin and a shadow summon after 0.325 seconds.
- At 22:42:18 Guard’s stunned YFront reached 0.22 of 0.50 after 1.16 seconds. An interrupting hit at 22:42:19.243 preceded the fall and Idle at 22:42:21.718. This does not establish an automatic fall from stun.
- The round logged 8 summons and 34 shadow attack starts. Recorded maxima were distance 1.65, vertical difference 1.00 and remaining rotation 0.33 radians. Count contacts independently. Build 262C0E95 added AllyContact to record collision results with attacker and target identities and excluded invulnerable enemies.
