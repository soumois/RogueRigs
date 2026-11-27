---
id: task-606-02-shell-swap
description: "Agent-bp: BP_GrenadeShell shows the new mesh at the Q1 size with the Q2 tumble in flight, through the rerunnable grenade setup"
parent: task-606-grenade-meshy-mesh
kind: task
status: todo
---
# Grenade: owner Meshy mesh replaces the teal sphere: agent-bp

- goal: BP_GrenadeShell shows the new mesh at the Q1 size with the Q2 tumble in flight, through the rerunnable grenade setup
- agent: agent-bp
- depends_on: task-606-01-import-mesh
- inputs: bp-grenade (vault/reference/tech/blueprints/player/bp-grenade.md), bp-grenade-launcher (vault/reference/tech/blueprints/player/bp-grenade-launcher.md), grenade (vault/reference/gdd/weapons/grenade.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md)
- expected_output: see done_when
- done_when: BP_GrenadeShell compiles and saves with the new mesh and material in place of the sphere, about 32 uu longest side, NoCollision, no overlap events, no cast shadow; tumble visual only (Q2); BP_GrenadeLauncherShell and MI_GB_GrenadeLauncherShell unchanged (Q3); no C++ gameplay change; the headless setup rerun reproduces it and reads the values back; commit.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: open
- waiting_for: none
- result: open

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
