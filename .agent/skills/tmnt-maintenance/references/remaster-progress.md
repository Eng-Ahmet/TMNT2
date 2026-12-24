# Remaster progress

Phase one is IN PROGRESS. INSPECTED covers data and mapping only. NOT INSPECTED indicates unavailable mapping in this edition. Subsequent states are NEEDS IMPROVEMENT, IN PROGRESS, IMPROVED, TESTED and VERIFIED. Final verification requires observing and testing the item in game.

| Task | Status | Scope |
|---|---|---|
| Original file integrity | VERIFIED | 12 hashes matched the prior record |
| Material selection | TESTED | Eight additional variants passed code tests. Visual verification pending. |
| Visual review | IN PROGRESS | Start with ST02NB, then Elite Guard and Splinter encounters |
| Small images | NEEDS IMPROVEMENT | Classify usage and inspect in context |

## Cooperative Story and coin races on Windows

[LAN guide](../../../rules/lan.md) and [package verification](../../../rules/portable.md). The QHD release supports two to four local renderers. The host provides the story record and each PC stores its own checkpoint under `game/coop`. Four isolated game processes completed two successive checkpoint writes and repeated them after restart. The test simulated a cleared first area in the first playable stage. Fresh portable and installed copies also exchanged host roles and continued the saved campaign. The ordinary two-player fight replay passed.

All five ride tracks launched with their own board or ship logic. A full two-player Tunnel Run reached the finish with seven medals per player, showed a tie and returned to the title. Timed finishes on the other four courses included wins and ties. The selection atlas uses actual race views for cells 8, 13, 24, 35 and 50. The 63 other cells retained their pixels. The package check covered 23 files and 99 recovered image resources.

These are loopback observations. Physical Ethernet and Wi-Fi, all campaign outcomes, expansion characters on ride stages and full-length runs on the other four tracks still need playtesting.

## Windows QHD lighting and material pass

Release executable SHA-256 `EBABD0B19D69E78F49D2DE809A3077932E16748711B17FE1F5A25E2C053E5C86`. The [surface lighting code](../../../../src/Game/System/Texture/SurfaceLighting.inl) expands the four PC shading ramps from 16 to 256 samples. It preserves the flat silhouette lookup. The lighting follows the existing animated normals. A bounded texture filter adds local relief to character and solid surface materials at load time. Geometry, rigs, UVs and animations are unchanged. Use `run_tmnt2.bat native` to skip this texture pass and GPU sharpening.

The [texture loader](../../../../src/Game/System/Texture/TextureDetail.inl) now allows 4× dimensions on eligible solid map textures up to 256×256, subject to a 168 MiB threshold for this promotion and a 224 MiB overall replacement raster budget. Larger surfaces, masks, effects and display art have separate paths. The original source pixels still limit detail. This is a stylized remaster.

- Three QHD training replays completed and returned to the title. They covered Shredder and Hun, Leonardo and Raphael, Elite Guard and Usagi. The same warehouse camera before and after the change showed 20 of 36 enhanced map images promoted to 4×. Logged replacement storage at map load rose from 89,728 to 136,004 KiB. These numbers exclude other CPU and GPU allocations.
- The [12-sheet check](../../../../scripts/qa/roster-textures.ps1) read the local archive using inventory offsets and exercised the [offline raster test](../../../../tests/OfflineTextures.cpp). All twelve base sheets reached 1024×1024. The tests also check transparent edges, silhouette exclusion, monotone lighting, tile borders at both scales and memory fallback.
- All three in-engine character camera runs completed four fighters each, with game, body, front and angled views. The 12 full-body frames were reviewed. Those frames show the original silhouettes and low-polygon meshes. The checks do not cover every costume, attack, camera angle or lighting setup.
- The installed package produced 68 distinct 2560×1440 map captures and 136 valid spawn samples. The log showed 1,211 4× and 819 2× map surface loads including repeated resources. Peak logged replacement storage was 165,292 KiB. Map capture suppresses fighter bodies and the HUD. Inspect gameplay separately. Local logs and selected PNGs live under `build/visual-pass`.

The audit regenerates the following table from source. Record gameplay results above it. [Quality](remaster-quality-report.md) · [Issues and follow-up](remaster-known-issues.md)

<!-- generated audit -->
|Type|ID|Audit|Key / count|Packages|
|---|---|---|---|---|
|Player|LEO|INSPECTED|leonardo|3|
|Player|RAP|INSPECTED|raphael|3|
|Player|MIC|INSPECTED|michelangero|3|
|Player|DON|INSPECTED|donatello|3|
|Player|SLA|INSPECTED|slashuur|1|
|Player|CAS|INSPECTED|casey|1|
|Player|KAR|INSPECTED|karai|1|
|Player|SPL|INSPECTED|splinter|1|
|Player|HOMELANDER|INSPECTED|enemy090|3|
|Player|USAGI|INSPECTED|enemy085|1|
|Player|ELITE_GUARD|INSPECTED|enemy076|2|
|Player|HUN|INSPECTED|enemy083|2|
|Enemy|DUMMY|NOT INSPECTED|enemy000|0|
|Enemy|PURPLE_DRAGON_GANG|INSPECTED|enemy001|2|
|Enemy|FOOT_NINJA_SWORD|INSPECTED|enemy002|4|
|Enemy|FOOT_NINJA_STAFF|INSPECTED|enemy003|4|
|Enemy|FEUDAL_FOOT_NINJA_SWORD|INSPECTED|enemy004|4|
|Enemy|FEUDAL_FOOT_NINJA_STAFF|INSPECTED|enemy005|4|
|Enemy|UTROMS_SECURITY_PATROL|INSPECTED|enemy006|4|
|Enemy|FEDERATION_SOLDIER|INSPECTED|enemy007|5|
|Enemy|MOBSTER|INSPECTED|enemy010|3|
|Enemy|FOOT_NINJA_ARCHER|INSPECTED|enemy011|13|
|Enemy|FEUDAL_FOOT_NINJA_ARCHER|INSPECTED|enemy012|5|
|Enemy|FEDERATION_SHOOTER|INSPECTED|enemy013|9|
|Enemy|EXO_SUITED_UTROMS|INSPECTED|enemy014|4|
|Enemy|CAPTAIN_OF_FEDERATION|INSPECTED|enemy015|2|
|Enemy|LARGE_MOBSTER|INSPECTED|enemy020|3|
|Enemy|LARGE_FOOT_NINJA|INSPECTED|enemy021|3|
|Enemy|FEUDAL_LARGE_FOOT_NINJA|INSPECTED|enemy022|5|
|Enemy|LARGE_FEDERATION_SOLDIET|INSPECTED|enemy023|6|
|Enemy|LARGE_EXO_SUITED_UTROMS|INSPECTED|enemy024|5|
|Enemy|FOOT_TECH_NINJA|INSPECTED|enemy030|12|
|Enemy|FOOT_SUMO_NINJA|INSPECTED|enemy031|5|
|Enemy|FOOT_GUNNER_FOOT_MECH|INSPECTED|enemy032|6|
|Enemy|CAPTAIN_OF_FEUDAL_FOOT_NINJA|INSPECTED|enemy033|2|
|Enemy|TRICERATION_SOLDIER|INSPECTED|enemy035|7|
|Enemy|TRICERATION_SHOOTER|INSPECTED|enemy036|9|
|Enemy|TRICERATION_FLYING_HARNESS|INSPECTED|enemy037|4|
|Enemy|STONE_BITER|INSPECTED|enemy040|3|
|Enemy|BERGOX|INSPECTED|enemy041|6|
|Enemy|SPIDER_MONSTER|INSPECTED|enemy042|2|
|Enemy|REDURION|INSPECTED|enemy043|6|
|Enemy|KING_NAIL|INSPECTED|enemy044|3|
|Enemy|GREENPUS|INSPECTED|enemy045|5|
|Enemy|RAZORFIST|INSPECTED|enemy046|3|
|Enemy|MAD_MUNCHER|INSPECTED|enemy047|7|
|Enemy|RYNOKK|INSPECTED|enemy048|1|
|Enemy|BLOOD_SUCKER|INSPECTED|enemy050|3|
|Enemy|POISON_BAT|INSPECTED|enemy051|5|
|Enemy|HYPNOSIS_BAT|INSPECTED|enemy052|9|
|Enemy|BOMB_BAT_MECH|INSPECTED|enemy053|6|
|Enemy|KURAGE|INSPECTED|enemy055|4|
|Enemy|KABUTO|INSPECTED|enemy056|4|
|Enemy|UTROM_SAUCER|INSPECTED|enemy057|3|
|Enemy|MOUSER_ROBOT|INSPECTED|enemy060|3|
|Enemy|MOUSER_ROBOT_B|INSPECTED|enemy061|5|
|Enemy|KROKODIL_MOUSER|INSPECTED|enemy062|4|
|Enemy|RAPTOR|INSPECTED|enemy063|5|
|Enemy|CARNIVOROUS_PLANT|INSPECTED|enemy065|10|
|Enemy|MURAL_CARNIVOROUS_PLANT|INSPECTED|enemy066|4|
|Boss|NINJA_RATS_A|INSPECTED|enemy070|2|
|Boss|NINJA_RATS_B|INSPECTED|enemy071|2|
|Boss|NINJA_RATS_C|INSPECTED|enemy072|2|
|Boss|NINJA_RATS_D|INSPECTED|enemy073|2|
|Boss|TRAXIMUS|INSPECTED|enemy074|2|
|Boss|LEATHER_HEAD|INSPECTED|enemy075|2|
|Boss|ELITE_FOOT_A|INSPECTED|enemy076|2|
|Boss|ELITE_FOOT_B|INSPECTED|enemy077|2|
|Boss|ELITE_FOOT_C|INSPECTED|enemy078|2|
|Boss|ELITE_FOOT_D|INSPECTED|enemy079|2|
|Boss|ULTIMATE_NINJA|INSPECTED|enemy080|4|
|Boss|SPASMOSAUR|INSPECTED|enemy081|1|
|Boss|HUN_A|INSPECTED|enemy082|1|
|Boss|HUN_B|INSPECTED|enemy083|2|
|Boss|KARAI|INSPECTED|enemy084|2|
|Boss|MIYAMOTO_USAGI|INSPECTED|enemy085|1|
|Boss|FOOT_MECH_SPLINTER|INSPECTED|enemy086|2|
|Boss|SLASSHUR|INSPECTED|enemy087|3|
|Boss|SHREDDER|INSPECTED|enemy088|1|
|Boss|FEUDAL_JAPAN_SHREDDER|INSPECTED|enemy089|1|
|Boss|ULTIMATE_SHREDDER|INSPECTED|enemy090|3|
|Boss|DORAKO|INSPECTED|enemy091|1|
|Boss|ELITE_FOOT_DUMMY_A|INSPECTED|enemy092|2|
|Boss|ELITE_FOOT_DUMMY_B|INSPECTED|enemy093|2|
|Boss|ELITE_FOOT_DUMMY_C|INSPECTED|enemy094|2|
|Boss|ELITE_FOOT_DUMMY_D|INSPECTED|enemy095|2|
|Boss|SPLINTER|INSPECTED|enemy096|1|
|NPC|FUGITOID|INSPECTED|enemy098|1|
|Stage|ST01T|INSPECTED|M01T|1|
|Stage|ST02N|INSPECTED|M02N|1|
|Stage|ST02NB|INSPECTED|M02NB|1|
|Stage|ST03S|INSPECTED|M03S|1|
|Stage|ST04N|INSPECTED|M04N|1|
|Stage|ST04NB|INSPECTED|M04NB|1|
|Stage|ST05N|INSPECTED|M05N|1|
|Stage|ST06R|INSPECTED|M06R|1|
|Stage|ST09N|INSPECTED|M09N|1|
|Stage|ST10N|INSPECTED|M10N|1|
|Stage|ST11J|INSPECTED|M11J|1|
|Stage|ST12N|INSPECTED|M12N|1|
|Stage|ST13R|INSPECTED|M13R|1|
|Stage|ST14N|INSPECTED|M14N|1|
|Stage|ST15N|INSPECTED|M15N|1|
|Stage|ST17N|INSPECTED|M17N|1|
|Stage|ST18F|INSPECTED|M18F|1|
|Stage|ST18FB|INSPECTED|M18FB|1|
|Stage|ST19N|INSPECTED|M19N|1|
|Stage|ST20F|INSPECTED|M20F|1|
|Stage|ST20FB|INSPECTED|M20FB|1|
|Stage|ST21N|INSPECTED|M21N|1|
|Stage|ST21NB|INSPECTED|M21NB|1|
|Stage|ST22R|INSPECTED|M22R|1|
|Stage|ST23N|INSPECTED|M23N|1|
|Stage|ST24N|INSPECTED|M24N|1|
|Stage|ST25J|INSPECTED|M25J|1|
|Stage|ST26N|INSPECTED|M26N|1|
|Stage|ST27N|INSPECTED|M27N|1|
|Stage|ST28N|INSPECTED|M28N|1|
|Stage|ST29N|INSPECTED|M29N|1|
|Stage|ST30N|INSPECTED|M30N|1|
|Stage|ST30NB|INSPECTED|M30NB|1|
|Stage|ST31NB|INSPECTED|M31NB|1|
|Stage|ST32R|INSPECTED|M32R|1|
|Stage|ST33J|INSPECTED|M33J|1|
|Stage|ST34N|INSPECTED|M34N|1|
|Stage|ST35N|INSPECTED|M35N|1|
|Stage|ST36N|INSPECTED|M36N|1|
|Stage|ST37N|INSPECTED|M37N|1|
|Stage|ST38NB|INSPECTED|M38NB|1|
|Stage|ST39N|INSPECTED|M39N|1|
|Stage|ST40OB|INSPECTED|M40OB|1|
|Stage|ST41N|INSPECTED|M41N|1|
|Stage|ST42NB|INSPECTED|M42NB|1|
|Stage|ST43N|INSPECTED|M43N|1|
|Stage|ST44N|INSPECTED|M44N|1|
|Stage|ST44NB|INSPECTED|M44NB|1|
|Stage|ST45N|INSPECTED|M45N|1|
|Stage|ST46R|INSPECTED|M46R|1|
|Stage|ST47O|INSPECTED|M47O|1|
|Stage|ST47OB|INSPECTED|M47OB|1|
|Stage|ST48N|INSPECTED|M48N|1|
|Stage|ST49N|INSPECTED|M49N|1|
|Stage|ST50NB|INSPECTED|M50NB|1|
|Stage|ST52F|INSPECTED|M52F|1|
|Stage|ST52FB|INSPECTED|M52FB|1|
|Stage|ST53F|INSPECTED|M53F|1|
|Stage|ST53FB|INSPECTED|M53FB|1|
|Stage|ST54F|INSPECTED|M54F|1|
|Stage|ST54FB|INSPECTED|M54FB|1|
|Stage|ST55F|INSPECTED|M55F|1|
|Stage|ST55FB|INSPECTED|M55FB|1|
|Stage|ST56NB|INSPECTED|M56NB|1|
|Stage|ST57NB|INSPECTED|M57NB|1|
|Stage|ST58OB1|INSPECTED|M58O|1|
|Stage|ST58OB2|INSPECTED|M58OB|1|
|Stage|ST60X_A01|INSPECTED|M60X|1|
|Stage|ST60X_A02|INSPECTED|M60X|1|
|Stage|ST60X_A03|INSPECTED|M60X|1|
|Stage|ST60X_A04|INSPECTED|M60X|1|
|Stage|ST60X_A05|INSPECTED|M60X|1|
|Stage|ST60X_A06|INSPECTED|M60X|1|
|Stage|ST60X_A07|INSPECTED|M60X|1|
|Stage|ST60X_A08|INSPECTED|M60X|1|
|Stage|ST60X_A09|INSPECTED|M60X|1|
|Stage|ST60X_A10|INSPECTED|M60X|1|
|Stage|ST60X_B01|INSPECTED|M60X|1|
|Stage|ST60X_B02|INSPECTED|M60X|1|
|Stage|ST60X_B03|INSPECTED|M60X|1|
|Stage|ST60X_B04|INSPECTED|M60X|1|
|Stage|ST60X_B05|INSPECTED|M60X|1|
|Stage|ST60X_B06|INSPECTED|M60X|1|
|Stage|ST60X_B07|INSPECTED|M60X|1|
|Stage|ST60X_B08|INSPECTED|M60X|1|
|Stage|ST60X_B09|INSPECTED|M60X|1|
|Stage|ST60X_B10|INSPECTED|M60X|1|
|Stage|ST60X_C01|INSPECTED|M60X|1|
|Stage|ST60X_C02|INSPECTED|M60X|1|
|Stage|ST60X_C03|INSPECTED|M60X|1|
|Stage|ST60X_C04|INSPECTED|M60X|1|
|Stage|ST60X_C05|INSPECTED|M60X|1|
|Stage|ST60X_C06|INSPECTED|M60X|1|
|Stage|ST60X_C07|INSPECTED|M60X|1|
|Stage|ST60X_C08|INSPECTED|M60X|1|
|Stage|ST60X_C09|INSPECTED|M60X|1|
|Stage|ST60X_C10|INSPECTED|M60X|1|
|Stage|ST60X_D01|INSPECTED|M60X|1|
|Stage|ST60X_D02|INSPECTED|M60X|1|
|Stage|ST60X_D03|INSPECTED|M60X|1|
|Stage|ST60X_D04|INSPECTED|M60X|1|
|Stage|ST60X_D05|INSPECTED|M60X|1|
|Stage|ST60X_D06|INSPECTED|M60X|1|
|Stage|ST60X_D07|INSPECTED|M60X|1|
|Stage|ST60X_D08|INSPECTED|M60X|1|
|Stage|ST60X_D09|INSPECTED|M60X|1|
|Stage|ST60X_D10|INSPECTED|M60X|1|
|Stage|STTEST|NOT INSPECTED|debug only|0|
|Group|Character Assets|INSPECTED|421|64|
|Group|Enemy Assets|INSPECTED|466|76|
|Group|Boss Assets|INSPECTED|102|36|
|Group|Stage Assets|INSPECTED|4740|111|
|Group|Environment Assets|INSPECTED|1562|113|
|Group|Background Assets|INSPECTED|139|53|
|Group|UI Assets|INSPECTED|2217|73|
|Group|Animation Assets|INSPECTED|9811|179|
|Group|Effects Assets|INSPECTED|4595|121|
|Group|Audio Assets|INSPECTED|3|3|
|Group|3D Assets|INSPECTED|2376|166|
|Group|Miscellaneous Assets|INSPECTED|4289|4289|
