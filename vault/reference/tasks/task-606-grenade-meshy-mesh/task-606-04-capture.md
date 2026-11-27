---
id: task-606-04-capture
description: "Agent-capture: one -game capture of the thrown grenade in flight and at landing in the standard level"
parent: task-606-grenade-meshy-mesh
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:37:16Z
- waiting_for: none
- result: open

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
