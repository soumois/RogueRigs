---
id: task-571-01-corrige-deux-tests-qui
description: "Executor: Apply the setting change of the request and check it at light size."
parent: task-571-corrige-deux-tests-qui
kind: task
status: done
---
# Réglage: Corrige les deux tests qui échouent : RogueRigs.RunFlow.EliteShooterKind (attend l'échelle 1,5, elle vaut 1,75 depuis task-564) ...: executor

- goal: Apply the setting change of the request and check it at light size.
- agent: executor
- depends_on: none
- inputs: request-families (vault/reference/agents/request-families.md), verification-levels (vault/reference/agents/verification-levels.md)
- expected_output: see done_when
- done_when: A1 to A3 of the global pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-571
- usage: included in the executor run of task-571
- runs: 1
- milestone: M2
- started: 2026-11-20T16:22:10Z
- waiting_for: none
- result: RogueRigs.RunFlow.EliteShooterKind now expects visual scale 1.75 (task-564 value in RRRunFlowSubsystem), build OK, test 1/1 pass. RogueRigs.Cheats.LightHalo still fails (2 point lights on the miner, expected 1; 1 left after off, expected 0): the extra light is BP_Miner FloorWallLight (task-425, 2026-11-04), no 2026-11-20 commit touched BP_Miner, the cheat code or its test, so it predates our changes and is reported to the owner, not fixed. Lint clean via task-next.

## Relations
- [[task-571-corrige-deux-tests-qui]] — parent global task.
