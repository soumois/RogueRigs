---
id: task-576-01-point-blank-test
description: "Cpp: Look at the owner video at the misses, then write the automated point-blank test of A2 and record, per suspect, whether it causes misses"
parent: task-576-point-blank-robot-hits
kind: task
status: in-progress
---
# Burst rifle shots must hit robots very close to the miner: cpp

- goal: Look at the owner video at the misses, then write the automated point-blank test of A2 and record, per suspect, whether it causes misses
- agent: cpp
- depends_on: none
- inputs: burst-rifle (vault/reference/gdd/weapons/burst-rifle.md), miner (vault/reference/gdd/player/miner.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4
- expected_output: see done_when
- done_when: What the video shows at the misses is written in the subtask result; the point-blank test exists and runs, covering chaser and heavy, contact to 100 uu, on the aim line and offset each side; its hit counts per case and a verdict per suspect (Muzzle side offset, aim assist at short range, overlap at the start of the sweep) are written in the result; the test fails on the cases that miss today (or, if none miss, the result says so and how the video misses differ from the test).
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T19:33:34Z
- waiting_for: none
- result: open

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
