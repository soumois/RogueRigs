---
id: task-591-03-miner-stuck-backing-dig-doc
description: "Doc: Drone dig doc states the dig side rule"
parent: task-591-miner-stuck-backing-dig
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T05:35:19Z
- waiting_for: none
- result: open

## Relations
- [[task-591-miner-stuck-backing-dig]] — parent global task.
