---
id: task-621-03-capture
description: "Agent-capture: one -game capture of the three robots orbiting the miner in the standard level, with the before look"
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: wait-answers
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
- waiting_for: owner go on the in-game look: Saved/Captures/task621-03-compare/before_after_zoom.png
- result: Captures Saved/Captures/task621-03-od (md_00..04, game camera, chasers at 450) and task621-03-od-hits (me_00..04, chasers at 220), sheets Saved/Captures/task621-03-compare/before_after.png and before_after_zoom.png (before = task604-05 od_00 white discs). C1 seen (3 robots evenly spaced, no white disc), C2 seen (thrusters along the radius, visor toward travel, clockwise on screen), C3 seen (60 uu wide, readable, smaller-looking than the round discs because 37 uu deep), C4 seen (white and teal, dark dome; rust faint at this size), C5 seen (no ring), C6 seen (damage numbers 10 and 15 on touched chasers). Settings restored 1920x1080, pause on focus loss ON. Remains: owner go on the look, then close 03 and do 04 doc.

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
