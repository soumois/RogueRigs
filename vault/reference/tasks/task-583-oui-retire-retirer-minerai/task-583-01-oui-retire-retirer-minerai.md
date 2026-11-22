---
id: task-583-01-oui-retire-retirer-minerai
description: "Executor: Apply the setting change of the request and check it at light size."
parent: task-583-oui-retire-retirer-minerai
kind: task
status: done
---
# Réglage: Oui, retire-le — retirer le minerai rare (RareOre) du tirage des objectifs secondaires en attendant les ...: executor

- goal: Apply the setting change of the request and check it at light size.
- agent: executor
- depends_on: none
- inputs: request-families (vault/reference/agents/request-families.md), verification-levels (vault/reference/agents/verification-levels.md)
- expected_output: see done_when
- done_when: A1 to A3 of the global pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-583
- usage: included in the executor run of task-583
- runs: 1
- milestone: M2
- started: 2026-11-22T03:36:35Z
- waiting_for: none
- result: 0b739d9c: GetBuiltTypes back to ArmoredCrates, BlackBoxes, SpecialBarrels (RareOre out of the draw, owner 2026-11-22); rare ore code, CSV row, debug commands and forced type 4 (-RRSecondaryObjective=4 / rr.SecondaryObjective.Force 4, unchanged check Value <= RareOre) kept. Tests adjusted: ArmoredCrate 3 built types; RareOre not a built type, 0 draws over 64 level-seed pairs, and a new unforced-draw check of no rare vein on the 4 layouts; SecondaryObjective.Sample checks draws among the 3 drawn types and still samples rare ore forced. Build OK; tests RareOre 2/2, SecondaryObjective 1/1, ArmoredCrate 3/3, BlackBox 3/3. No game launch: no visible change beyond the per-level draw, which returns to the task-569 one (levels 1 and 3 black boxes, 2 special barrels, 4 armored crates). Docs: sys-objectives-secondary; task-579-04 done_when now restores the draw and its checks. For the planner: objective-variants 'Secondary objective' still lists rare ore veins in the draw.

## Relations
- [[task-583-oui-retire-retirer-minerai]] — parent global task.
