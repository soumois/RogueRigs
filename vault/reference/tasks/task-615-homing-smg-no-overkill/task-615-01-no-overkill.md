---
id: task-615-01-no-overkill
description: "Cpp: Committed-damage check before each homing SMG bullet"
parent: task-615-homing-smg-no-overkill
kind: task
status: done
---
# Homing SMG: no overkill, no bullet on a robot its bullets already kill: cpp

- goal: Committed-damage check before each homing SMG bullet
- agent: cpp
- depends_on: none
- inputs: homing-smg (vault/reference/gdd/weapons/homing-smg.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), task-600-homing-smg (vault/reference/tasks/task-600-homing-smg.md)
- expected_output: see done_when
- done_when: A1 to A5 hold; build green, broken tests updated and passing.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-615
- usage: included in the executor run of task-615
- runs: 1
- milestone: M2
- started: 2026-11-27T18:00:52Z
- waiting_for: none
- result: ARRHomingSmg: before each bullet the next round-robin slot whose robot is not doomed (committed non-crit damage of its SMG bullets in flight >= Health + Shield); a dead slot's replacement skips doomed robots; all doomed = magazine emptied, next lock starts. ARRHomingBullet::GetCommittedTarget (live target not yet hit; spent/destroyed bullets commit nothing). Log category LogRRHomingSmg (Verbose) per bullet. Build OK; RogueRigs.Weapons.HomingSmg 4/4 passed, no test needed changing (sturdy robots), none added.

## Relations
- [[task-615-homing-smg-no-overkill]] — parent global task.
