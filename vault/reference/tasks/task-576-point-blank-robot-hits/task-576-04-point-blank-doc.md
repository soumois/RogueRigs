---
id: task-576-04-point-blank-doc
description: "Doc: Update the weapon system doc with the point-blank hit rule and the new test"
parent: task-576-point-blank-robot-hits
kind: task
status: in-progress
---
# Burst rifle shots must hit robots very close to the miner: doc

- goal: Update the weapon system doc with the point-blank hit rule and the new test
- agent: doc
- depends_on: task-576-03-point-blank-game-check
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), burst-rifle (vault/reference/gdd/weapons/burst-rifle.md)
- expected_output: see done_when
- done_when: sys-weapons describes how a point-blank robot is hit and names the new test; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T01:44:05Z
- waiting_for: none
- result: open

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
