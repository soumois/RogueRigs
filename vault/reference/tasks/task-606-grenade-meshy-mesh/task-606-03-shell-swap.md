---
id: task-606-03-shell-swap
description: "Agent-bp: BP_GrenadeShell shows the new mesh at the Q1 size with the tumble on, through the rerunnable grenade setup"
parent: task-606-grenade-meshy-mesh
kind: task
status: in-progress
---
# Grenade: owner Meshy mesh replaces the teal sphere, chaotic tumble in flight: agent-bp

- goal: BP_GrenadeShell shows the new mesh at the Q1 size with the tumble on, through the rerunnable grenade setup
- agent: agent-bp
- depends_on: task-606-02-tumble-cpp
- inputs: bp-grenade (vault/reference/tech/blueprints/player/bp-grenade.md), bp-grenade-launcher (vault/reference/tech/blueprints/player/bp-grenade-launcher.md), grenade (vault/reference/gdd/weapons/grenade.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md)
- expected_output: see done_when
- done_when: BP_GrenadeShell compiles and saves with the new mesh and material in place of the sphere, about 32 uu longest side, NoCollision, no overlap events, no cast shadow, tumble on with the Q2 values; BP_GrenadeLauncherShell and MI_GB_GrenadeLauncherShell unchanged (Q3); the headless setup rerun reproduces it and reads the values back; commit.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:36:04Z
- waiting_for: none
- result: open

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
