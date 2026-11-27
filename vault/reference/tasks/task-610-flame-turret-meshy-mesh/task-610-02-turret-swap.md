---
id: task-610-02-turret-swap
description: "Agent-bp: BP_FlameTurret shows the base fixed and the top on the turning head at the Q1 size, flame apex at the new nozzle tip (Q4), through the rerunnable flame turret setup"
parent: task-610-flame-turret-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-610
- usage: included in the executor run of task-610
- runs: 1
- milestone: M2
- started: 2026-11-27T17:06:15Z
- waiting_for: none
- result: Q1 size taken from its nozzle value: flame_turret_meshy.py rerun with --nozzle-z 50 so the nozzle tip centre sits at the turret ShotHeight 50 (no C++ or ShotHeight change, flame apex height unchanged): 74.1 cm tall, 92.6 cm long, base footprint 72 x 62 cm (placeholder 56 x 56 base, 80 cm long); junction 28.79, nozzle tip from the top pivot (44.79, 0.99, 21.21); reimported. setup_flame_turret.py (headless, rerun twice, values read back): FlameBaseMesh = SM_FlameTurretBase under Root at the origin, new FlameTopMesh = SM_FlameTurretTop under HeadPivot at (0,0,28.79), both scale 1, material M_FlameTurretBody (no override), NoCollision, no overlap, no cast shadow; placeholder FlameNozzleMesh (cylinder) removed and the cube replaced; Muzzle (cone apex) under HeadPivot at (44.79, 0.99, 50); HeadPivot at the root origin on the mesh yaw axis; FlameMaterial M_FlamePuff, launcher and catalogue unchanged. MI_GB_ArcTurretBody untouched; MI_GB_FlameTurretNozzle left in place, unused. C++: only the StartLoadoutRifleOnly test expectations (FlameTopMesh on HeadPivot, base off the head). build OK; RogueRigs.Integration.StartLoadoutRifleOnly 1/1, RogueRigs.Turret 12/12 (Flame.Launcher, Flame.Cone included). Commit a4aa3fb1.

## Relations
- [[task-610-flame-turret-meshy-mesh]] — parent global task.
