---
id: task-569-01-cpp-check-fix
description: "Cpp: measure secondary items per level, fix what is missing or out of reach, double the counts"
parent: task-569-secondary-objectives-more-items
kind: task
status: done
---
# Secondary objectives: fix missing items and double their count: cpp

- goal: measure secondary items per level, fix what is missing or out of reach, double the counts
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), task-557-armored-crates (vault/reference/tasks/task-557-armored-crates.md), task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md), task-559-special-barrels (vault/reference/tasks/task-559-special-barrels.md)
- expected_output: see done_when
- done_when: A logged sample of generated levels shows, per level, the drawn objective, the item count and their distance to the floor paths, before and after; A1 to A4 met; build green; tests updated only where they check the old counts.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-569
- usage: included in the executor run of task-569
- runs: 1
- milestone: M2
- started: 2026-11-20T14:43:11Z
- waiting_for: none
- result: 298e55aa. Measured on RogueRigs.SecondaryObjective.Sample (new; 6 run seeds x 4 generated levels, each type forced, logs Saved/Automation/task-569/sample-before.txt and sample-after.txt). Before: every level drew an objective and placed all items (4/4/8), but 28/96 black boxes and 52/192 special barrels lay deeper than the burial rule + 2 cells from any walkable floor (black boxes up to 19 cells of rock, rock barrels up to 33): placement took any rock spot at least BurialDepth deep. Fix: RRGridItemPlacement::ComputePathDistances (floor walked from the spawn, then Chebyshev rings); black boxes exactly BurialDepth (3) of rock from a walkable path, rock barrels exactly BurialDepth (2), wall barrels and crates on walkable floor; other spots only as fallback. CSV ItemCount 8/8/16, TargetCount 3/3/6 and LuckReward 3 unchanged. After: 192/192 crates, 192/192 boxes, 384/384 barrels placed, 0 out of reach (box dig 4, barrels 1 or 3, crates 1), mean walk percentile 57-60. A1 counter checked in the sample (drawn type active, label 0/target). Note: OreSeed is 1 on every grid, so the draw is fixed per level in every run (L1 and L3 black boxes, L2 special barrels, L4 armored crates); not changed. Build green; tests ArmoredCrate 3/3, BlackBox 3/3, SpecialBarrel 2/2 (row test now 16), Sample 1/1, Ore 5/5 (plain comparison grid now without items), Dig, Integration, Extraction, Console, HUD, Spawner, GroundTelegraph, LayoutLoader all pass; Cheats.LightHalo and RunFlow.EliteShooterKind (elite visual scale 1.75 vs 1.5) fail, unrelated to the grid items and not touched.

## Relations
- [[task-569-secondary-objectives-more-items]] — parent global task.
