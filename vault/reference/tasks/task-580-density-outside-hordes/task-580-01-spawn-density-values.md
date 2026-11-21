---
id: task-580-01-spawn-density-values
description: "Cpp: baseline measure, then the decided spawn band, heading split, front detour filter and level 1 pauses in effect; last-level profile frozen."
parent: task-580-density-outside-hordes
kind: task
status: in-progress
---
# Moins de robots collés au mineur entre les hordes: cpp

- goal: Measure the baseline, then set the decided spawn band, heading split, front detour filter and level 1 pauses where L_ArenaM1 takes them, last-level profile frozen.
- agent: cpp
- depends_on: none
- inputs: enemies-current-values (vault/reference/gdd/enemies/enemies-current-values.md), enemies-spawn-rules (vault/reference/gdd/enemies/enemies-spawn-rules.md), enemies-tuning-history (vault/reference/gdd/enemies/enemies-tuning-history.md), sys-spawner (vault/reference/tech/systems/enemies/sys-spawner.md), sys-spawner-director (vault/reference/tech/systems/enemies/sys-spawner-director.md), sys-spawner-director-defaults (vault/reference/tech/systems/enemies/sys-spawner-director/sys-spawner-director-defaults.md), bp-enemy-spawner (vault/reference/tech/blueprints/world/bp-enemy-spawner.md)
- expected_output: see done_when
- done_when: Before any edit, one -game run of L_ArenaM1 gives the baseline: average robots within about 1500 uu of the miner between the first pack and the first horde lull, recorded in result. Then the values of the global acceptance A1 are in effect at run time (read back), every non-horde spawn and relocation in an after run is logged inside the new band, the same average is measured again, existing spawner and director tests whose expectations broke are updated and RogueRigs.Spawner* pass, committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T01:45:24Z
- waiting_for: none
- result: open

## Relations
- [[task-580-density-outside-hordes]] — parent global task.
