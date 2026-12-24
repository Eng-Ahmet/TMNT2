# Complete entity registry

The [machine-readable catalog](../../../../remaster/entities.json) records the source packages, all indexed stages, rig names, texture names, animation keys, contact windows, native AI families and variant IDs. Run `python scripts/remaster/roster.py` from the repository root with the local inventory and retail data. Rebuild before recording new evidence. Refresh these tables with `python scripts/remaster/roster-reports.py` after the release sweep.

The source lists 88 records. The twelve player slots include four expansion controllers. Another 75 independent rigs have stage packages. The remaining entry, enemy000 DUMMY, has no independent rig. Dummy behavior works with a selected opponent. Props, visual effects, mounts and summons without standalone actor records have no selection slots.

| Pick | Stable ID | Display | Group | Selected package | Native AI family | Clips |
| ---: | --- | --- | --- | --- | --- | ---: |
| 0 | player_LEO | LEONARDO | PLAYER | player/leonardo/leonardo.lpac | Player controller | 47 |
| 1 | player_RAP | RAPHAEL | PLAYER | player/raphael/raphael.lpac | Player controller | 50 |
| 2 | player_MIC | MICHELANGELO | PLAYER | player/michelangero/michelangero.lpac | Player controller | 47 |
| 3 | player_DON | DONATELLO | PLAYER | player/donatello/donatello.lpac | Player controller | 51 |
| 4 | player_SLA | SLASHUUR | PLAYER | player/slashuur/slashuur.lpac | Player controller | 45 |
| 5 | player_CAS | CASEY | PLAYER | player/casey/casey.lpac | Player controller | 46 |
| 6 | player_KAR | KARAI | PLAYER | player/karai/karai.lpac | Player controller | 45 |
| 7 | player_SPL | SPLINTER | PLAYER | player/splinter/splinter.lpac | Player controller | 45 |
| 8 | player_HOMELANDER | SHREDDER | PLAYER | stage/st58ob1.lpac | Player controller | 32 |
| 9 | player_USAGI | USAGI | PLAYER | stage/st60x_d09.lpac | Player controller | 35 |
| 10 | player_ELITE_GUARD | ELITE GUARD | PLAYER | stage/st52fb.lpac | Player controller | 29 |
| 11 | player_HUN | HUN | PLAYER | stage/st56nb.lpac | Player controller | 28 |
| 12 | enemy001 | PURPLE DRAGON GANG | SOLDIER | stage/st45n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 35 |
| 13 | enemy002 | FOOT NINJA SWORD | NINJA | stage/st01t.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 36 |
| 14 | enemy003 | FOOT NINJA STAFF | NINJA | stage/st01t.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 15 | enemy004 | FEUDAL FOOT NINJA SWORD | NINJA | stage/st33j.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 36 |
| 16 | enemy005 | FEUDAL FOOT NINJA STAFF | NINJA | stage/st33j.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 33 |
| 17 | enemy006 | UTROMS SECURITY PATROL | SOLDIER | stage/st09n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 33 |
| 18 | enemy007 | FEDERATION SOLDIER | SOLDIER | stage/st15n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 32 |
| 19 | enemy010 | MOBSTER | SOLDIER | stage/st45n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 20 | enemy011 | FOOT NINJA ARCHER | NINJA | stage/st01t.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 21 | enemy012 | FEUDAL FOOT NINJA ARCHER | NINJA | stage/st33j.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 22 | enemy013 | FEDERATION SHOOTER | SOLDIER | stage/st15n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 23 | enemy014 | EXO SUITED UTROMS | SOLDIER | stage/st09n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 24 | enemy015 | CAPTAIN OF FEDERATION | SOLDIER | stage/st60x_a07.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 25 | enemy020 | LARGE MOBSTER | SOLDIER | stage/st45n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 31 |
| 26 | enemy021 | LARGE FOOT NINJA | NINJA | stage/st39n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 32 |
| 27 | enemy022 | FEUDAL LARGE FOOT NINJA | NINJA | stage/st33j.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 32 |
| 28 | enemy023 | HEAVY FEDERATION | SOLDIER | stage/st15n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 33 |
| 29 | enemy024 | LARGE EXO SUITED UTROMS | SOLDIER | stage/st09n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 31 |
| 30 | enemy030 | FOOT TECH NINJA | NINJA | stage/st39n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 33 |
| 31 | enemy031 | FOOT SUMO NINJA | NINJA | stage/st49n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 32 |
| 32 | enemy032 | FOOT GUNNER | MACHINE | stage/st53f.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 33 | enemy033 | CAPTAIN OF FEUDAL FOOT NINJA | NINJA | stage/st60x_c03.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 32 |
| 34 | enemy035 | TRICERATION SOLDIER | SOLDIER | stage/st21nb.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 32 |
| 35 | enemy036 | TRICERATION SHOOTER | SOLDIER | stage/st21nb.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 34 |
| 36 | enemy037 | TRICERATION FLYING HARNESS | SOLDIER | stage/st24n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 6 |
| 37 | enemy040 | STONE BITER | CREATURE | stage/st05n.lpac | CBaseAI6045 | 27 |
| 38 | enemy041 | BERGOX | CREATURE | stage/st14n.lpac | CBaseAI6045 | 27 |
| 39 | enemy042 | SPIDER MONSTER | CREATURE | stage/st04nb.lpac | CBaseAI6045 | 25 |
| 40 | enemy043 | REDURION | CREATURE | stage/st12n.lpac | CBaseAI6045 | 25 |
| 41 | enemy044 | KING NAIL | CREATURE | stage/st05n.lpac | CBaseAI6045 | 27 |
| 42 | enemy045 | GREENPUS | CREATURE | stage/st14n.lpac | CBaseAI6045 | 27 |
| 43 | enemy046 | RAZORFIST | CREATURE | stage/st04nb.lpac | CBaseAI6045 | 23 |
| 44 | enemy047 | MAD MUNCHER | CREATURE | stage/st12n.lpac | CBaseAI6045 | 23 |
| 45 | enemy048 | RYNOKK | CREATURE | stage/st60x_b09.lpac | CBaseAI6045 | 27 |
| 46 | enemy050 | BLOOD SUCKER | CREATURE | stage/st04n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 4 |
| 47 | enemy051 | POISON BAT | CREATURE | stage/st12n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 4 |
| 48 | enemy052 | HYPNOSIS BAT | CREATURE | stage/st18f.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 4 |
| 49 | enemy053 | BOMB BAT MECH | MACHINE | stage/st25j.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 6 |
| 50 | enemy055 | KURAGE | CREATURE | stage/st15n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 7 |
| 51 | enemy056 | KABUTO | MACHINE | stage/st19n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 6 |
| 52 | enemy057 | UTROM SAUCER | MACHINE | stage/st09n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 5 |
| 53 | enemy060 | MOUSER ROBOT | MACHINE | stage/st01t.lpac | CBaseAI6045 | 26 |
| 54 | enemy061 | MOUSER ROBOT B | MACHINE | stage/st11j.lpac | CBaseAI6045 | 26 |
| 55 | enemy062 | KROKODIL MOUSER | MACHINE | stage/st41n.lpac | CBaseAI6045 | 26 |
| 56 | enemy063 | RAPTOR | CREATURE | stage/st04n.lpac | CBaseAI6045 | 24 |
| 57 | enemy065 | CARNIVOROUS PLANT | CREATURE | stage/st04n.lpac | CBaseAI6045 | 6 |
| 58 | enemy066 | MURAL CARNIVOROUS PLANT | CREATURE | stage/st04n.lpac | CBaseAI6045 | 6 |
| 59 | enemy070 | NINJA RATS A | BOSS | stage/st18fb.lpac | Others (that not use any base) | 32 |
| 60 | enemy071 | NINJA RATS B | BOSS | stage/st18fb.lpac | Others (that not use any base) | 32 |
| 61 | enemy072 | NINJA RATS C | BOSS | stage/st18fb.lpac | Others (that not use any base) | 32 |
| 62 | enemy073 | NINJA RATS D | BOSS | stage/st18fb.lpac | Others (that not use any base) | 32 |
| 63 | enemy074 | TRAXIMUS | BOSS | stage/st30nb.lpac | Utils6034::IBaseAIModerator | 28 |
| 64 | enemy075 | LEATHER HEAD | BOSS | stage/st42nb.lpac | CBaseAI6045 | 40 |
| 65 | enemy076 | ELITE FOOT A | BOSS | stage/st52fb.lpac | CBaseEliteAI | 29 |
| 66 | enemy077 | ELITE FOOT B | BOSS | stage/st53fb.lpac | CBaseEliteAI | 27 |
| 67 | enemy078 | ELITE FOOT C | BOSS | stage/st54fb.lpac | CBaseEliteAI | 26 |
| 68 | enemy079 | ELITE FOOT D | BOSS | stage/st55fb.lpac | CBaseEliteAI | 28 |
| 69 | enemy080 | ULTIMATE NINJA | BOSS | stage/st44nb.lpac | Utils6034::IBaseAIModerator | 27 |
| 70 | enemy081 | SPASMOSAUR | BOSS | stage/st31nb.lpac | Others (that not use any base) | 21 |
| 71 | enemy082 | HUN A | BOSS | stage/st02nb.lpac | CBaseAI6045 | 28 |
| 72 | enemy083 | HUN B | BOSS | stage/st56nb.lpac | CBaseAI6045 | 28 |
| 73 | enemy084 | KARAI | BOSS | stage/st57nb.lpac | CBaseAI6045 | 39 |
| 74 | enemy085 | MIYAMOTO USAGI | BOSS | stage/st60x_d09.lpac | CBaseEliteAI | 35 |
| 75 | enemy086 | FOOT MECH SPLINTER | BOSS | stage/st47ob.lpac | CBaseEliteAI | 36 |
| 76 | enemy087 | SLASHUUR | BOSS | stage/st20fb.lpac | Others (that not use any base) | 54 |
| 77 | enemy088 | SHREDDER | BOSS | stage/st40ob.lpac | Utils6034::IBaseAIModerator | 14 |
| 78 | enemy089 | FEUDAL JAPAN SHREDDER | BOSS | stage/st38nb.lpac | Utils6034::IBaseAIModerator | 28 |
| 79 | enemy090 | ULTIMATE SHREDDER | BOSS | stage/st58ob1.lpac | Utils6034::IBaseAIModerator | 32 |
| 80 | enemy091 | DORAKO | BOSS | stage/st60x_d10.lpac | Others (that not use any base) | 32 |
| 81 | enemy092 | ELITE FOOT SHADOW A | SHADOW | stage/st52fb.lpac | CBaseEliteAI | 29 |
| 82 | enemy093 | ELITE FOOT SHADOW B | SHADOW | stage/st53fb.lpac | CBaseEliteAI | 27 |
| 83 | enemy094 | ELITE FOOT SHADOW C | SHADOW | stage/st54fb.lpac | CBaseEliteAI | 26 |
| 84 | enemy095 | ELITE FOOT SHADOW D | SHADOW | stage/st55fb.lpac | CBaseEliteAI | 28 |
| 85 | enemy096 | SPLINTER | BOSS | stage/st60x_d07.lpac | CBaseEliteAI | 36 |
| 86 | enemy098 | FUGITOID | ALLY | stage/st15n.lpac | CBaseGeneralEnemyAI (grappler & gunner & flying) | 22 |
