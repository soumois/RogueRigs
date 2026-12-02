---
id: task-621-02-drones-swap
description: "Agent-bp: BP_OrbitDrones shows the robot mesh at the Q2 size, upright, facing along the orbit, no ring, via the rerunnable setup; tests pass."
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: in-progress
---
# Escort drones: owner Meshy robot mesh replaces the white placeholder discs: agent-bp

- goal: BP_OrbitDrones shows the new robot mesh and material at the Q2 size, upright and facing along the orbit (Q1), no ring (Q4), through the rerunnable orbit drones setup; tests still pass
- agent: agent-bp
- depends_on: task-621-01-import-mesh
- inputs: bp-orbit-drones (vault/reference/tech/blueprints/player/bp-orbit-drones.md), orbit-drones (vault/reference/gdd/weapons/orbit-drones.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: BP_OrbitDrones uses the new mesh and material; every drone is upright with its front along its direction of travel while orbiting, no tilt, no extra animation (Q1); largest width seen from above 60 uu, same flight height, no collision, no cast shadow (Q2); no ring drawn (Q4); the white disc is gone from the drones; orbit, touch, damage, cooldown, crit and drone count unchanged; the setup reruns headless; existing tests pass with only expectations broken by the swap updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T13:30:53Z
- waiting_for: none
- result: open

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
