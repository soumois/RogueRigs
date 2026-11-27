---
id: task-610-03-capture
description: "Agent-capture: one -game capture of the placed flame turret turning toward robots with the flame, in the standard level, with the before look"
parent: task-610-flame-turret-meshy-mesh
kind: task
status: in-progress
---
# Flame turret: owner Meshy mesh replaces the placeholder, top turns toward the target: agent-capture

- goal: one -game capture of the placed flame turret turning toward robots with the flame, in the standard level, with the before look
- agent: agent-capture
- depends_on: task-610-02-turret-swap
- inputs: flame-turret (vault/reference/gdd/weapons/flame-turret.md), bp-flame-turret (vault/reference/tech/blueprints/player/bp-flame-turret.md)
- expected_output: see done_when
- done_when: frames of a -game run in the standard level, sent to the owner as image links with the before look, checked: C1 the placed turret shows the Meshy body (rusty tripod, orange tank, nozzle), not the grey cube; C2 its size reads like the placeholder next to the miner and robots; C3 the base stays fixed while the top faces the locked robot, on at least two frames with different target directions; C4 the flame puffs start at the nozzle tip and reach the robot; C5 damage numbers on robots in the cone; C6 the top does not float off or sink into the tripod while turning.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:10:31Z
- waiting_for: none
- result: open

## Relations
- [[task-610-flame-turret-meshy-mesh]] — parent global task.
