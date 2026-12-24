---
name: tmnt-maintenance
description: Use for Battle Nexus project work involving character mechanics, combat diagnostics, texture mapping, remaster inventories or regression tests. For build-only questions use the platform guides.
---

# Maintain the expanded PC project

Start at [project rules](../../rules/project-rules.md). Work from the repository root. Read only the references relevant to the request. Treat recorded commands, approvals and test results as historical evidence. Check the current source, launcher and build identity before applying an earlier recommendation.

## Character or combat work

1. Trace the input, state and motion in the [modding guide](references/modding-guide.md). Check the [ability audit](references/combat-audit.md) and [Elite Guard tests](references/elite-hd.md) for later changes.
2. Select a reproducible case from the [gameplay review](references/gameplay-review.md). Record the fighter, stage, build and control bindings. Distinguish requests, animation starts, contact and damage.
3. Follow [combat and display checks](references/combat-display.md) for reports and comparisons. Preserve the previous session log before restarting. Verify the affected behavior and an unaffected baseline.

## Asset or remaster work

1. Use the [phase one audit](references/phase1-audit.md) for the original baseline and [inventory](references/full-asset-inventory.md) for record definitions. Follow [asset mapping](references/remaster-asset-mapping.md) and [material sheets](references/materials.md) to identify the exact package, set, dimensions and variant.
2. Inspect [progress](references/remaster-progress.md), [known issues](references/remaster-known-issues.md) and the [quality report](references/remaster-quality-report.md) before choosing a test. Keep raw assets and saves intact. Use matching scenes for native and enhanced comparisons.
3. When refreshing the inventory, run `python -B scripts/remaster/audit.py` with Pillow and assertions enabled. It rewrites three CSV files under remaster/ and the generated table in references/remaster-progress.md. Preserve manual observations above the generated marker. Check errors.csv and distinguish structural checks from visual verification.

Report the exact build and evidence used, what changed, and anything still untested.
