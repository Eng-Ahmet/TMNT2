# Stage-specific dependencies

The [generator](../../../../scripts/remaster/roster.py) joins the inventory and links with the compiled stage table. The generated stage array uses the package selected for each rig. The loader registers only that rig's resources for the temporary player slot. An enemy from a different stage does not require swapping the selected world or importing its mission.

The free catalog supports cross-stage practice. The mechanical Krokodil Mouser is enemy062. Leather Head is enemy075 from ST42NB, the Drainage arena. The latter can cycle the four Swim clips in Drainage. Dry-map combat skips those techniques. Inspection in the viewer can still show them. The original water state machine, submersion triggers and scene-specific transitions are not reproduced by clip selection. Spasmosaur uses 12% of the authored scale in training with matching skeleton, wall, body, receiving and strike dimensions. Story scale stays intact.

Some rigs have attachments, helper actors or special effects that belong to their native stage logic. A loaded model is insufficient evidence of their behavior. The [registry](COMPLETE_ENTITY_REGISTRY.md) covers independent actor rows. Doors, bridges, shutters and other non-actor gimmicks are not fighters.
