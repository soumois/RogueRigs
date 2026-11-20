---
id: task-572-01-corrige-roguerigs-cheats-lighthalo
description: "Executor: Apply the setting change of the request and check it at light size."
parent: task-572-corrige-roguerigs-cheats-lighthalo
kind: task
status: done
---
# Réglage: Corrige RogueRigs.Cheats.LightHalo : le test doit compter seulement la lumière de halo ajoutée par le cheat, ...: executor

- goal: Apply the setting change of the request and check it at light size.
- agent: executor
- depends_on: none
- inputs: request-families (vault/reference/agents/request-families.md), verification-levels (vault/reference/agents/verification-levels.md)
- expected_output: see done_when
- done_when: A1 to A3 of the global pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-572
- usage: included in the executor run of task-572
- runs: 1
- milestone: M2
- started: 2026-11-20T17:39:30Z
- waiting_for: none
- result: Test only: RogueRigs.Cheats.LightHalo counts the miner point lights before the cheat (Blueprint FloorWallLight, task-425) and expects that count +1 while on and the same count after off. Build OK, RogueRigs.Cheats 3 passed 0 failed. No asset, no system, no gameplay code changed.

## Relations
- [[task-572-corrige-roguerigs-cheats-lighthalo]] — parent global task.
