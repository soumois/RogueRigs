---
id: task-564-03-capture
description: "Capture: check both elite colours in game"
parent: task-564-elite-own-colours
kind: task
status: done
---
# Elites: own main colour each: capture

- goal: check both elite colours in game
- agent: capture
- depends_on: task-564-02-build
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 elite shooter shows its picked colour, not acid green; C2 elite heavy shows its picked colour, not steel blue; C3 eyes red and glowing, stripes glowing; C4 a regular shooter or heavy on the same frame keeps its colour.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-564
- usage: included in the executor run of task-564
- runs: 2
- milestone: M2
- started: 2026-11-20T11:53:58Z
- waiting_for: none
- result: 2 launches (rr.Elite.Kind 0 / 1, rr.Elite.Place, regular robot by SpawnNear), sheet Saved/Captures/t564_03_sheet.png. C1 seen: elite shooter copper, not green, log visual scale 1.75 (t564_03_kind1/el_00.png). C2 seen: elite heavy bordeaux, not steel blue (t564_03_kind0/el_02.png). C3: stripes glow seen; shooter eyes red and glowing seen; elite heavy eyes glow amber-yellow (unchanged task-555 glow instance), not red: left to the owner, who kept the eyes as they are. C4 seen: regular blue heavy and green shooter on the same frames. ALERT: executor over the standard budget (78 turns, 1.64 M units at 02 close): cause the preview round, the owner wait and the added shooter scale.

## Relations
- [[task-564-elite-own-colours]] — parent global task.
