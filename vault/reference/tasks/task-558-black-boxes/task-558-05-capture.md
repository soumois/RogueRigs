---
id: task-558-05-capture
description: "Capture: Black box objective -game capture"
parent: task-558-black-boxes
kind: task
status: done
---
# Secondary objective type: buried black boxes to dig out: capture

- goal: Black box objective -game capture
- agent: capture
- depends_on: task-558-04-wreck-bp
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a wreck top with its beacon shows on a wall; C2 the drone digs it and a magenta chip pops; C3 the BLACK BOXES counter goes up on pickup; each point seen, not seen or ambiguous.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-558
- usage: included in the executor run of task-558
- runs: 1
- milestone: M2
- started: 2026-11-14T20:47:36Z
- waiting_for: none
- result: 1 launch (Saved/Captures/t558_05, -RRSecondaryObjective=2, L_ArenaM1 1920x1080, black box 2) plus the look runs of 04. C1 seen: wreck top with its white beacon in the rock top of a wall (cA_00.png; beacon on/off/on in Saved/Captures/t558_04c/c1zoom.png). C2 seen: after rr.BlackBox.Reach 2 the drone digs it (shake and debris, c2crop-b1..b3), then the wreck is gone and the magenta data chip pops (c2crop-b4.png); log: opened by Drone, data chip popped (8 XP). C3 seen: counter BLACK BOXES 0/3 -> 1/3 on pickup (c3crop.png), the 8 XP chip also levels the miner up. Nothing ambiguous. Budget ALERT already noted (standard 90 turns / 1.5 M passed at 03).

## Relations
- [[task-558-black-boxes]] — parent global task.
