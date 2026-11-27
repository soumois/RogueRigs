---
id: task-610-03-capture
description: "Agent-capture: one -game capture of the placed flame turret turning toward robots with the flame, in the standard level, with the before look"
parent: task-610-flame-turret-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-610
- usage: included in the executor run of task-610
- runs: 3
- milestone: M2
- started: 2026-11-27T17:10:31Z
- waiting_for: none
- result: -game runs in L_ArenaM1 at 1920x1080, slomo 0.3: Saved/Captures/FlameTurret610 (28 frames, Heavy at yaw 35 then 2 chasers; the miner also used the second charge, so two turrets), FlameTurret610b (paused by focus loss, unused), FlameTurret610c (20 frames, Heavy at yaw 100 then a Heavy at yaw -80, explicit pause resume). Owner sheets: FlameTurret610c/before_after.png (before = task-602-05 grey cube + orange cylinder), FlameTurret610c/frames.png, FlameTurret610c/turret.png. C1 seen: rusty white/blue legs and column, white body with blue plate, orange tank, dark nozzle with orange flare, no grey cube. C2 seen: about the miner's height and a little longer than the placeholder (74 cm tall, nozzle at 50). C3 seen: run c f04 top idle facing screen-up, f10 nozzle to the left at the locked Heavy, f13 and f19 left-down; run 1 f12 nozzle right; the legs keep the same orientation on all of them. C4 seen: puffs start at the nozzle mouth (f10, f13, run 1 f12) and reach the robot. C5 seen: 4-damage numbers over the robots in the cone. C6 seen: the top sits on the column at every angle, no gap or overlap visible. Owner settings after the runs: 1920x1080 and pause on focus loss on (GameUserSettings.ini read).

## Relations
- [[task-610-flame-turret-meshy-mesh]] — parent global task.
