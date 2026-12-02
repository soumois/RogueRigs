---
id: task-621-03-capture
description: "Agent-capture: one -game capture of the three robots orbiting the miner in the standard level, with the before look"
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-621
- usage: included in the executor run of task-621
- runs: 1
- milestone: M2
- started: 2026-12-02T14:06:39Z
- waiting_for: none
- result: Owner go 2026-12-02 ("Oui, go"). Captures Saved/Captures/task621-03-od and task621-03-od-hits, sheets Saved/Captures/task621-03-compare/before_after(.png, _zoom.png) vs task604-05 white discs. C1 to C6 seen: 3 robots evenly spaced, no white disc; visor toward travel, thrusters radial; 60 uu wide, readable (37 deep, smaller-looking than discs); white/teal texture, dark dome; no ring; damage numbers 10 and 15 on touched chasers. Settings restored 1920x1080, pause on focus loss ON.

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
