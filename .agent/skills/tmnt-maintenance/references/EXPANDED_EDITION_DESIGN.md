# Expanded Edition design brief

English working reference for the supplied Game Design Document and Project Design Charter v1.0. The sections below consolidate the proposals and the repeated charter. The original attachment is preserved verbatim in the local workshop under `06-Reference/Original-Design.txt`. Its mockups, links and suggestions describe design intent. They do not establish implementation status, permission to distribute, or a request to change gameplay.

## Direction

The proposed Windows 10 and 11 expansion combines action combat with exploration, adventure and cooperative play. Use the 2003 animated series as the narrative reference and the PC game as the compatibility baseline. Give each location a story purpose, each fighter a recognizable combat profile and each return visit a reason. Build one playable area before planning production of every world.

## Shadows of the Nexus

After the tournament, fighters disappear and portals connect distant places. Several factions pursue a new source of power. Donatello traces the tournament to an older network. Leonardo leads, Raphael pushes the attack, Michelangelo handles mobility and Donatello solves technical problems. Splinter, April, Casey, Karai and Fugitoid support the investigation through their own motives and knowledge.

| Chapter | Proposed progression |
| --- | --- |
| 01 The City Awakens | Investigate disappearances in New York, fight the Purple Dragons and trace a signal beneath a hidden facility. |
| 02 Beneath the City | Open new tunnels, find an abandoned lab, survive upgraded Mousers, rescue trapped allies and discover a portal. |
| 03 The Foot Legacy | Infiltrate a Foot facility, meet Karai, recover technical plans and make a choice about an ally. |
| 04 Beyond Earth | Escape captivity, face Triceraton forces and locate the signal on an alien world. |
| 05 The Forgotten Prison | Free prisoners, disable security, defeat the warden and recover evidence about the network. |
| 06 Return to Battle Nexus | Enter solo and team rounds, face fighters from other worlds and identify a rival pursuing the gate. |
| 07 The Ancient Order | Solve temple puzzles, survive combat trials and defeat elemental guardians to learn where the gates came from. |
| 08 Invasion Protocol | Defend New York, rescue civilians, disable power stations and reclaim districts. |
| 09 The Last Stronghold | Breach the main base and discover who is directing the project. |
| 10 Shadows of the Nexus | Reach the core, face returning bosses, disable the power source and resolve the final encounter. |

The standard ending closes the portals and saves Earth. The true ending reveals the network's history through evidence and secrets. The secret route proposes a further encounter, stage, fighter and boss.

## World and editor

Connect downtown New York, rooftops, sewers, the underground city, Foot territory, industrial sites, alien worlds, the Triceraton base, Battle Nexus, temples, space stations and the final dimension. Shortcuts and events can change access on later visits. A rescued ally could appear in town, a defeated commander could reduce patrols and a destroyed lab could remain damaged.

The proposed standalone World Builder supports open zones, linear stages, arenas, multilevel interiors, underground routes, boss encounters, vehicle courses, puzzles and hubs. Start with reusable walls, corners, windows, doors, roofs, fire escapes, stairs, elevators and props. Extend the kits to tunnels, labs, military bases, temples, prisons and space stations.

- Provide a 3D viewport, asset browser, scene hierarchy, layers, placement, transform tools, collision editing, lighting, audio, spawn points, events, objectives and playtesting.
- Track position, rotation, scale, collision, visibility, interaction, destruction, spawn conditions, event references and layer membership per instance.
- Represent triggers, conditions and actions separately. A mission key can open a door. A boss threshold can change the arena.
- Save, reopen, validate, import and export independent maps. The proposed example `nyc_sewer_001` is an exploration map named Abandoned Sewer in New York. Its proposed fields include environment, layers, assets, spawn points, interactions, events, missions, connections, lighting, audio, version, author and playable status. The existing PC loader has no established support for this example format.

## Fighters and encounters

The proposed profile links identity, model, rig, weapons, basic actions, combos, special and defensive moves, AI, reactions, victory and defeat animations, sound, unlocks and optional progression. Track health, damage, attack speed, movement speed, defense, stamina, reach and special energy. The Training Hub concept covers selecting available characters and items, previewing animation, trying weapons, moves and combos against AI, and returning to Training after a result.

Hero, ally, rival, boss, tournament and secret roles may overlap. The enemy groups cover the Foot, Purple Dragons, Mousers, Triceratons, Federation units, mutants, temple guardians and Nexus fighters. Encounter concepts include Shredder's speed and defense, Baxter Stockman's machines, Hun's close attacks, Karai's evasions, a Triceraton commander with reinforcements and Ultimate Drako's dimensional abilities. Boss phases run from detection through combat, a threshold, a second pattern, a special attack and a final phase to defeat. The example changes the arena at half health.

For the actual checkout, consult [entity IDs](COMPLETE_ENTITY_REGISTRY.md), [roster](ALL_CHARACTER_ROSTER.md), [stage restrictions](STAGE_SPECIFIC_ENTITY_EXTRACTION.md) and [the asset workshop](../../../rules/asset-workshop.md) before treating a proposed role as playable.

## Objectives and persistence

Configure elimination, survival, rescue, investigation, stealth, exploration, collection, escort, boss, defense, racing and puzzle objectives. For example, mission `nyc_001_03`, The Hidden Signal, investigates `signal_source`, defeats ten enemies and activates a device on `nyc_sewer_001`. Its proposed rewards are 500 experience and `underground_access`.

Track story and mission completion, collectibles, fighter unlocks, discoveries and boss records. Exploration rewards may include scrolls, technology, weapons, character items, lore, rooms, hidden portals and timed challenges. Doors, crates, columns, devices and barriers can change state. Proposed modes include local co-op, split screen if feasible, online co-op, battles, versus, teams and survival. Test synchronization separately and preserve each mission's objective. For existing network behavior see [Direct LAN](../../../rules/lan.md).

## Technical decisions and milestones

Separate rendering, input, audio and UI from world and level management, character logic, combat, AI, missions, events, saves, networking and content management. Reuse existing systems where possible. Track stable identifiers, dependencies and versions. Decide how an editor connects to the PC loader before specifying a runtime format. Assess the current loader, external tools, an import layer and any independent engine proposal separately.

1. Document loading paths, formats, character and map assets, limits and regression checks.
2. Connect character, animation, weapon, combo, selection and training tools.
3. Prototype a World Builder that can place, transform, validate, save, reopen and playtest one scene.
4. Test **NYC Underground — The Forgotten Tunnels** with three areas, twelve rooms, four routes, three missions, four turtles, five enemy types, one boss, ten secrets and five dynamic events. Include branching tunnels, locked rooms, puzzles, destructible objects and a transition out of the area.
5. Define chapters, dialogue, cinematics, branching objectives and ending conditions.
6. Extend the proven workflow to other locations.
7. Test cooperation, performance, compatibility and packaging.

The long-term proposal estimates ten chapters, 50+ missions, 12+ regions, 30+ map types or subareas, 25+ fighters, 15+ special encounters, 100+ reusable environment objects and three endings. These are planning estimates. Check performance against a 60 FPS target, loading stalls, memory growth, on-demand loading, autosaves, manual saves, compatibility, restart and prior content. Record level and dependency validation, profiling, AI and collision checks per milestone. Confirm the scope of any asset permissions separately before distribution.
