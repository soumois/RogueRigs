---
id: task-602-02-placeholder-blueprint
description: "Bp: Weapon and turret Blueprints with the placeholder body and the flame effect."
parent: task-602-flame-turret
kind: task
status: done
---
# Flame turret: placed turret with a flamethrower: bp

- goal: Weapon and turret Blueprints with the placeholder body and the flame effect.
- agent: bp
- depends_on: task-602-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE a placed flame turret turns and flames robots.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-602
- usage: included in the executor run of task-602
- runs: 1
- milestone: M2
- started: 2026-11-26T13:15:51Z
- waiting_for: none
- result: Built headless by Tools/unreal/setup_flame_turret.py, compiled and saved: BP_FlameTurret (FlameBaseMesh cube 56x56x44 grey MI_GB_ArcTurretBody under Root; FlameNozzleMesh cylinder 18x52 orange MI_GB_FlameTurretNozzle under HeadPivot; Muzzle at (52,0,50); FlameMaterial M_FlamePuff), BP_FlameTurretLauncher (TurretClass BP_FlameTurret), BP_Miner catalogue entry. Integration.StartLoadout and Turret.Flame pass. -game frames Saved/Captures/task602-02-flameturret: placed turret's nozzle turns to the robot and its flame cone hits it (damage 4 numbers).

## Relations
- [[task-602-flame-turret]] — parent global task.
