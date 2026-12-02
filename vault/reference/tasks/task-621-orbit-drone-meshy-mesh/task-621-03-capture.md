---
id: task-621-03-capture
description: "Agent-capture: one -game capture of the three robots orbiting the miner in the standard level, with the before look"
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: in-progress
---
# Escort drones: owner Meshy robot mesh replaces the white placeholder discs: agent-capture

- goal: one -game capture of the three robots orbiting the miner in the standard level, with the before look
- agent: agent-capture
- depends_on: task-621-02-drones-swap
- inputs: orbit-drones (vault/reference/gdd/weapons/orbit-drones.md), bp-orbit-drones (vault/reference/tech/blueprints/player/bp-orbit-drones.md)
- expected_output: see done_when
- done_when: C1 three robots visible around the miner, evenly spaced, no white disc left; C2 each robot upright, its front facing its direction of travel along the orbit; C3 size readable from the game camera, about the old disc width, not hidden by rocks; C4 Meshy texture visible (teal and white with rust), no default or missing material; C5 no ring drawn; C6 damage numbers appear on robots the drones touch; the frames are compared with the before look (task604 white disc frames) and sent to the owner as markdown links.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T13:34:46Z
- waiting_for: none
- result: open

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
