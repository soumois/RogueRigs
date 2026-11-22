---
id: task-591-02-miner-stuck-backing-dig-capture
description: "Capture: One -game run of the miner backing into rock while aiming away"
parent: task-591-miner-stuck-backing-dig
kind: task
status: in-progress
---
# Miner backing into rock gets it dug, never stuck: capture

- goal: One -game run of the miner backing into rock while aiming away
- agent: capture
- depends_on: task-591-01-miner-stuck-backing-dig-fix
- inputs: drone (vault/reference/gdd/player/drone.md)
- expected_output: see done_when
- done_when: C1 miner aiming away from a wall and moving back against it: drone beam on the wall behind; C2 the blocks break and the miner passes; frames sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T05:30:38Z
- waiting_for: none
- result: open

## Relations
- [[task-591-miner-stuck-backing-dig]] — parent global task.
