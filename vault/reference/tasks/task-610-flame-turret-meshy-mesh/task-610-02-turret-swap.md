---
id: task-610-02-turret-swap
description: "Agent-bp: BP_FlameTurret shows the base fixed and the top on the turning head at the Q1 size, flame apex at the new nozzle tip (Q4), through the rerunnable flame turret setup"
parent: task-610-flame-turret-meshy-mesh
kind: task
status: in-progress
---
# Flame turret: owner Meshy mesh replaces the placeholder, top turns toward the target: agent-bp

- goal: BP_FlameTurret shows the base fixed and the top on the turning head at the Q1 size, flame apex at the new nozzle tip (Q4), through the rerunnable flame turret setup
- agent: agent-bp
- depends_on: task-610-01-import-split-mesh
- inputs: bp-flame-turret (vault/reference/tech/blueprints/player/bp-flame-turret.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), flame-turret (vault/reference/gdd/weapons/flame-turret.md)
- expected_output: see done_when
- done_when: BP_FlameTurret shows the new base fixed and the new top under the turning head at about the placeholder size, upright, nozzle along the aim, no collision, no cast shadow; the grey cube and orange cylinder are no longer on it; the head pivot sits on the vertical axis of the top and the cone apex sits at the new nozzle tip; the setup is rerunnable headless and its values read back; MI_GB_ArcTurretBody is left as is; existing tests pass (only expectations broken by the swap updated); C++ is touched only if the pivot or apex cannot be set from the Blueprint.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:06:15Z
- waiting_for: none
- result: open

## Relations
- [[task-610-flame-turret-meshy-mesh]] — parent global task.
