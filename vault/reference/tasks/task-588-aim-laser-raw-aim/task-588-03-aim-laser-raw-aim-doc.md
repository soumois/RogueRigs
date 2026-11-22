---
id: task-588-03-aim-laser-raw-aim-doc
description: "Doc: Aim indicator and weapon docs state that the laser shows the raw aim only"
parent: task-588-aim-laser-raw-aim
kind: task
status: done
---
# Aim laser never moved by the aim assist; only the bullets turn: doc

- goal: Aim indicator and weapon docs state that the laser shows the raw aim only
- agent: doc
- depends_on: task-588-02-aim-laser-raw-aim-capture
- inputs: sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: sys-aim-indicator and sys-weapons updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-588
- usage: included in the executor run of task-588
- runs: 1
- milestone: M2
- started: 2026-11-22T04:54:43Z
- waiting_for: none
- result: Commit 64263279: sys-aim-indicator (direction = raw aim only, task-576 snap explained, rr.Debug.AimCursor), sys-weapons (GetShotAimYaw, robot point under the cursor, flight from the miner axis for a hugging robot, AimEdgeInset 10 uu, PointBlank figures), sys-weapons-aim-assist (EdgeAimPoint rule 4, FindAssistedDirection EdgeInset, AimEdge test, A1 edge yaw); lint clean.

## Relations
- [[task-588-aim-laser-raw-aim]] — parent global task.
