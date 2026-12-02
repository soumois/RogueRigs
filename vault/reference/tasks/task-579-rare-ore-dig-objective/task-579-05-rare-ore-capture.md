---
id: task-579-05-rare-ore-capture
description: "Capture: game captures of the rare ore objective from vein to pickup"
parent: task-579-rare-ore-dig-objective
kind: task
status: in-progress
---
# New secondary objective: rare ore veins dug and picked up: capture

- goal: game captures of the rare ore objective from vein to pickup
- agent: capture
- depends_on: task-579-04-rare-ore-mesh-wire
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a rare vein in a wall (no beacon, owner 2026-12-02), told apart from Duskite and heal ore; C2 the drone digging it; C3 the shard on the floor; C4 after pickup RARE ORE is one higher on the HUD. Frames sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T11:49:10Z
- waiting_for: none
- result: open

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
