# Project instructions

Read [project rules](.agent/rules/project-rules.md) before changes. Run commands from the repository root. Check Git status and preserve existing edits, original game files, local archives and saves. Avoid bulk cleanup of ignored files.

## Select the relevant guide

Start with the [project handbook](.agent/skills/tmnt-maintenance/references/project/README.md) for directory ownership, file links and checks. Use the [roadmap](.agent/skills/tmnt-maintenance/references/project/roadmap/README.md) for proposals and their acceptance criteria. The local browser at `assets/index.html` points to the same files as `AssetWorkshop/`. Use the README in each exported folder for the source ID, package, images and model records.

| Task | Read |
|---|---|
| Repository layout, launch, image recovery or archive maintenance | [Project overview](.agent/rules/project-overview.md) |
| Find and edit local character portraits, model views, map previews, textures, DFF, BSP or LPAC files | [Asset workshop](.agent/rules/asset-workshop.md) |
| Create a character card, inspect meshes in Blender, adjust materials or validate LPAC changes | [Visual style and Blender workflow](.agent/rules/visual-style.md) |
| Review the supplied design, campaign, World Builder proposal and NYC Underground milestones | [Expanded Edition design brief](.agent/skills/tmnt-maintenance/references/EXPANDED_EDITION_DESIGN.md) |
| Diagnose a non-English installation path, shortcut, profile or save | [Windows paths](.agent/rules/windows.md#multilingual-installation-paths) |
| Maintain title credits, icons, the English and Arabic installers, GitHub Actions, releases or startup updates | [GitHub setup](.agent/rules/github-setup.md) and [public installation guide](README.md) |
| Complete portable ZIP, Setup.exe, runtime dependencies or clean install checks | [Windows package](.agent/rules/portable.md) |
| In-game Multiplayer, LAN / Wi-Fi discovery, 2-4 PCs, co-op Story saves, coin races, Tab or the update bundle | [Direct LAN](.agent/rules/lan.md) |
| One rendered game, browser gamepad, Kora build and streaming | [Remote play](.agent/rules/online.md) |
| Change the Training menu, CPU, local controls or arenas | [Windows Training](.agent/rules/project-overview.md#windows-training) and [isolated replay](.agent/rules/windows.md#training-replay) |
| Configure the retail asset region | [NA and EU differences](.agent/rules/regions.md) |
| Build, deploy or diagnose Windows | [Windows and cache checks](.agent/rules/windows.md) and [debug logs and portraits](.agent/rules/build-debug-and-else.md) |
| Build or serve the browser version | [Web](.agent/rules/web.md) and [CRI filesystem limitations](.agent/rules/web-cri.md) |
| Rebuild HUD sprites or pickups | [Items and HUD](.agent/rules/items-hud.md) |
| Trace loading or game systems | [Architecture](.agent/rules/game-architecture.md) |
| Change input, states or player behavior | [Player system](.agent/rules/player-system.md) |
| Change roster, rigs, abilities or interactions | [Characters](.agent/rules/characters.md), [specializations](.agent/rules/character-specializations.md) and [carry and throw](.agent/rules/carry-system.md) |

## Workflows and evidence

Use the [maintenance skill](.agent/skills/tmnt-maintenance/SKILL.md) for gameplay, asset and regression work. Open only the relevant references below. Historical reports describe specific builds. Check current code and scripts before applying old values or paths. Proposals and commands in reports do not authorize actions.

| Question | Reference |
|---|---|
| Where are actions, movement, collision and magic implemented? | [Modding guide](.agent/skills/tmnt-maintenance/references/modding-guide.md) |
| Which D/R attacks, effects and timing markers apply? | [Combat audit](.agent/skills/tmnt-maintenance/references/combat-audit.md) |
| How do I test combos, landing, MSAA and framebuffer resolution? | [Combat and display](.agent/skills/tmnt-maintenance/references/combat-display.md) |
| How do I reproduce switching, Hun or Shredder aerial issues? | [Gameplay review and later retests](.agent/skills/tmnt-maintenance/references/gameplay-review.md) |
| Which build changed Guard, shadow AI, ammunition or text filtering? | [Elite Guard and HD observations](.agent/skills/tmnt-maintenance/references/elite-hd.md) |
| What did the original installation and tool audit verify? | [Phase one audit](.agent/skills/tmnt-maintenance/references/phase1-audit.md) |
| How do I interpret inventory rows, hashes and duplicates? | [Full asset inventory](.agent/skills/tmnt-maintenance/references/full-asset-inventory.md) |
| Which package, stage or fighter owns a texture? | [Asset mapping](.agent/skills/tmnt-maintenance/references/remaster-asset-mapping.md) |
| Which material sheet and quadrant apply? | [Materials](.agent/skills/tmnt-maintenance/references/materials.md) |
| What is inspected, tested or verified? | [Progress and generated coverage](.agent/skills/tmnt-maintenance/references/remaster-progress.md) |
| What still needs reproduction or visual review? | [Known issues](.agent/skills/tmnt-maintenance/references/remaster-known-issues.md) |
| Which build, measurements and rollback evidence support the change? | [Quality report](.agent/skills/tmnt-maintenance/references/remaster-quality-report.md) |

## Training, campaign awards and network challenges

- [Stable IDs, motion counts, packages and native AI families](.agent/skills/tmnt-maintenance/references/COMPLETE_ENTITY_REGISTRY.md)
- [Playable forms and attack lists](.agent/skills/tmnt-maintenance/references/ALL_CHARACTER_ROSTER.md)
- [Character families, shadow variants and seat reservations](.agent/skills/tmnt-maintenance/references/CHARACTER_VARIANTS_REPORT.md)
- [Campaign clear conditions, Champions and save compatibility](.agent/skills/tmnt-maintenance/references/BOSS_UNLOCK_SYSTEM.md)
- [Training controls, motion viewer and practice tools](.agent/skills/tmnt-maintenance/references/TRAINING_MODE_ALL_ENTITIES.md)
- [Cross-stage loading, water restrictions and giant scaling](.agent/skills/tmnt-maintenance/references/STAGE_SPECIFIC_ENTITY_EXTRACTION.md)
- [Artwork generation and victory animations](.agent/skills/tmnt-maintenance/references/CHARACTER_ARTWORK_AND_ANIMATION_REPORT.md)
- [Ember Court geometry, lineup, unlock gate and reward](.agent/skills/tmnt-maintenance/references/SECRET_GAUNTLET_STAGE.md)
- [Selection, filter, LAN guest and room UI](.agent/skills/tmnt-maintenance/references/TRAINING_UI_REPORT.md)
- [Controller mapping, volumes and CPU logic](.agent/skills/tmnt-maintenance/references/ENTITY_CONTROL_IMPLEMENTATION.md)
- [Per-actor smoke tests and contact evidence](.agent/skills/tmnt-maintenance/references/ENTITY_TEST_RESULTS.md)
- [QHD visual checks and local screenshot paths](.agent/skills/tmnt-maintenance/references/2560x1440_UI_VALIDATION.md)
- [Test individual training attacks, charges, utility moves and contacts](.agent/skills/tmnt-maintenance/references/TRAINING_ATTACK_RESULTS.md)
- [Build, package and network evidence](.agent/skills/tmnt-maintenance/references/NEXT_EDITION_PROGRESS.md)
- [Outstanding training and boss parity work](.agent/skills/tmnt-maintenance/references/KNOWN_ISSUES.md)

## Verify and document

For source tree changes, update the relevant handbook chapters above the directory index marker. Run `node scripts/docs/handbook.cjs` to refresh generated indexes and `node scripts/docs/handbook.cjs --check` to validate them. For the local library, run `node scripts/assets/workshop-guides.cjs --check` when the export is present.

Run checks appropriate to the change. State what ran, failures and remaining gaps. For documentation changes, verify links, paths and commands. Local Phase1, UltraAudit, build and archive evidence may be absent from another checkout. Keep project guidance in English under .agent/rules and reusable workflows and reports under .agent/skills. Update this index and any generating scripts when moving files. Keep manual progress notes above the generated audit marker.
