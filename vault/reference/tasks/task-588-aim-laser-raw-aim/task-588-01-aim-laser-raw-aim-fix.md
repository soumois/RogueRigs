---
id: task-588-01-aim-laser-raw-aim-fix
description: "Cpp: Watch the owner video, then make the laser follow the raw aim only while bullets keep the assist and robot-under-cursor aim, with tests"
parent: task-588-aim-laser-raw-aim
kind: task
status: in-progress
---
# Aim laser never moved by the aim assist; only the bullets turn: cpp

- goal: Watch the owner video, then make the laser follow the raw aim only while bullets keep the assist and robot-under-cursor aim, with tests
- agent: cpp
- depends_on: none
- inputs: C:/Users/soumo/Videos/2026-11-22 04-57-39.mp4, miner (vault/reference/gdd/player/miner.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), task-576-point-blank-robot-hits (vault/reference/tasks/task-576-point-blank-robot-hits.md)
- expected_output: see done_when
- done_when: A1 to A4 pass; RogueRigs.Weapons tests green, the point-blank cursor test still 768/768.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T04:37:57Z
- waiting_for: none
- result: open

## Relations
- [[task-588-aim-laser-raw-aim]] — parent global task.
