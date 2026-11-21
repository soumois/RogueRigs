---
id: task-576-03-point-blank-game-check
description: "Capture: One -game run with robots against the miner, shot at contact, frames to the owner"
parent: task-576-point-blank-robot-hits
kind: task
status: in-progress
---
# Burst rifle shots must hit robots very close to the miner: capture

- goal: One -game run with robots against the miner, shot at contact, frames to the owner
- agent: capture
- depends_on: task-576-02-point-blank-fix
- inputs: burst-rifle (vault/reference/gdd/weapons/burst-rifle.md)
- expected_output: see done_when
- done_when: C1 the cursor on a chaser in contact with the miner, shot, shows a hit (damage number or impact burst) on the frame; C2 the cursor on a heavy in contact below the miner on screen, shot, shows a hit; C3 the shot or its muzzle flash is at the rifle Muzzle, not ahead of the miner centre; C4 the aim laser points as Q7 decides while the cursor is on a robot; frames sent to the owner, unverified points said plainly.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T01:32:29Z
- waiting_for: none
- result: open

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
