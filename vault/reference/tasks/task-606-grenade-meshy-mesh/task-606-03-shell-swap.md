---
id: task-606-03-shell-swap
description: "Agent-bp: BP_GrenadeShell shows the new mesh at the Q1 size with the tumble on, through the rerunnable grenade setup"
parent: task-606-grenade-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-606
- usage: included in the executor run of task-606
- runs: 1
- milestone: M2
- started: 2026-11-27T16:36:04Z
- waiting_for: none
- result: setup_grenade.py (headless, rerun twice): BP_GrenadeShell GrenadeMesh = SM_Grenade with override M_Grenade, scale 1 (bounds -15.0,-10.4,-16.0 .. 15.0,10.4,16.0, longest side 32 uu, pivot centre), NoCollision, overlap events off, cast shadow off; CDO tumble true, TumbleSpeedMin 180, TumbleSpeedMax 360, TumbleAxisDrift 90 read back. MI_GB_Grenade no longer used or written (asset left in place). BP_GrenadeLauncherShell and MI_GB_GrenadeLauncherShell untouched (not in the diff; native bTumble false). Commit see global log.

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
