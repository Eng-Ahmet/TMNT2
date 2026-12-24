# Asset mapping

The [link table](../../../../remaster/links.csv) joins PlayerID, EnemyID, StageID and StageInfo records to `package` in the [inventory](../../../../remaster/inventory.csv). Search by package to trace stage textures in reverse. A dictionary can be present without its character appearing in every round. Group rows count records and packages. Package names appear in the inventory.

| Source | Texture | Sheet / zero-based quadrant | Changed locations |
|---|---|---|---|
| enemy076–079 and 092–095 | foot_elt | guard.png / 0 | ST53FB, ST54FB, ST55FB, ST60X_C02, C04, C07 |
| enemy082 and 083 | hun | guard.png / 3 | ST02NB |
| player and enemy096 | Splinter | allies.png / 2 | ST60X_D07 |

MaterialDetail.inl chooses a quadrant under assets/materials. When memory permits, the engine processes the original 256×256 texture at 512×512 in memory. The detail layer uses local luminance and preserves UVs and model structure. The player and boss versions of slush remain separate because their data differs. Final Shredder is separate from the other two variants.

HOMELANDER identifies Final Shredder. All 40 Nexus stages map to M60X. Four stcommon packages are shared. Debug-only STTEST uses ST03S. DUMMY has no independent dictionary in this inventory.
