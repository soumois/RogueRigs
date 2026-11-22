---
id: task-591-03-miner-stuck-backing-dig-doc
description: "Doc: Drone dig doc states the dig side rule"
parent: task-591-miner-stuck-backing-dig
kind: task
status: done
---
# Miner backing into rock gets it dug, never stuck: doc

- goal: Drone dig doc states the dig side rule
- agent: doc
- depends_on: task-591-02-miner-stuck-backing-dig-capture
- inputs: sys-drone-dig (vault/reference/tech/systems/combat/sys-drone/sys-drone-dig.md)
- expected_output: see done_when
- done_when: sys-drone-dig updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-591
- usage: included in the executor run of task-591
- runs: 1
- milestone: M2
- started: 2026-11-22T05:35:19Z
- waiting_for: none
- result: sys-drone-dig RequestArcDig entry: dig whatever the aim, dig side rule (IsPushingIntoRock, push ends a hack, StartHack refused while it lasts, contact without push keeps the hack), cause and test Dig.PushIntoRockAnyAim. Lint clean.

## Relations
- [[task-591-miner-stuck-backing-dig]] — parent global task.
