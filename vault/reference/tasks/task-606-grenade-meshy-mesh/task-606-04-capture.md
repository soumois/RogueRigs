---
id: task-606-04-capture
description: "Agent-capture: one -game capture of the thrown grenade in flight and at landing in the standard level"
parent: task-606-grenade-meshy-mesh
kind: task
status: done
---
# Grenade: owner Meshy mesh replaces the teal sphere, chaotic tumble in flight: agent-capture

- goal: one -game capture of the thrown grenade in flight and at landing in the standard level
- agent: agent-capture
- depends_on: task-606-03-shell-swap
- inputs: agent-capture (vault/reference/agents/agent-capture.md), tool-capture (vault/reference/tech/pipelines/tool-capture.md), bp-grenade (vault/reference/tech/blueprints/player/bp-grenade.md)
- expected_output: see done_when
- done_when: C1 the grenade in flight shows the rusty teal Meshy mesh, not a sphere; C2 its size reads as before next to the miner (compare Saved/Captures/Grenade02b or Grenade05); C3 its orientation changes across the flight frames, and two throws do not turn the same way (Q2); C4 the explosion appears at the aimed spot as before; C5 a robot inside the radius shows a damage number; the sheet is sent to the owner as a markdown link to its absolute path.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-606
- usage: included in the executor run of task-606
- runs: 3
- milestone: M2
- started: 2026-11-27T16:37:16Z
- waiting_for: none
- result: Three -game runs in L_ArenaM1 (first one paused by focus loss, unusable). Saved/Captures/Grenade606 (real time, 1600x900) and Saved/Captures/Grenade606slow (slomo 0.15 for sharp flight frames, 1920x1080, two throws); sheets Saved/Captures/Grenade606slow/zoom.png (before Grenade05 sphere | after ga_01..04), flight-a.png, flight-b.png. C1 seen: the cream and teal Meshy grenade, irregular shape, no sphere. C2 seen: about the size of the old sphere next to the chaser. C3 seen: orientation changes frame to frame (teal patches move) and the second throw shows other faces (gb_01..06); per-throw randomness also covered by the Tumble test. C4 seen: both explode at the aimed spot (log X=8716 Y=8104, as the line of sight). C5 seen: damage number 90 (crit of 60) on the robot inside, Grenade606/ex_00..05. Note: the texture reads mostly cream at game scale, teal in patches. Captures use rr.Options.Set pauseonfocusloss 0 then 1 (saved settings restored, resolution put back to 1920x1080 by hand).

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
