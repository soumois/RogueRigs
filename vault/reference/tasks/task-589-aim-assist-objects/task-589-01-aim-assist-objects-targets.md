---
id: task-589-01-aim-assist-objects-targets
description: "Cpp: Barrels, special barrels and black boxes become aim assist candidates per Q3, with tests"
parent: task-589-aim-assist-objects
kind: task
status: done
---
# Aim assist also targets barrels, special barrels and black boxes: cpp

- goal: Barrels, special barrels and black boxes become aim assist candidates per Q3, with tests
- agent: cpp
- depends_on: none
- inputs: miner (vault/reference/gdd/player/miner.md), objective-variants (vault/reference/gdd/run/objective-variants.md), barrel (vault/reference/gdd/terrain/barrel.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: A1 to A5 pass; RogueRigs.Weapons tests green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-589
- usage: included in the executor run of task-589
- runs: 1
- milestone: M2
- started: 2026-11-22T04:56:15Z
- waiting_for: none
- result: Commit 67b9b3b7. RRAimAssist::FindAssistedDirection takes barrels and special barrels (round collision: plain barrel within its drawn body, special barrel within its widened collision, ARRArenaGrid::GetBarrelCollisionRadius) and black boxes (square of the 2 x 2 cells, new EdgeAimPointBox) from FShotQuery::Grid as candidates beside robots, same distance cone, smallest turn to the centre wins, aim point = nearest outline point + AimEdgeInset toward the centre; a turned shot must meet that object first; a straight shot meeting a robot, barrel or black box is never turned; armored crates and other blocks are never candidates. ARRWeapon::GetAimAssistedRotation fills the grid (miner's grid, else the world's) and reports the full choice (RRAimAssist::FAssistTarget). New test RogueRigs.Weapons.AimAssistObjects (A1 plain barrel, special barrel, black box hit at the edge point; A2 armored crate; A3 robot vs barrel both ways; A4); RogueRigs.Weapons 20/20 green.

## Relations
- [[task-589-aim-assist-objects]] — parent global task.
