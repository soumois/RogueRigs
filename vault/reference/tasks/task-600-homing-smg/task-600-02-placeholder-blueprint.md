---
id: task-600-02-placeholder-blueprint
description: "Bp: Homing SMG weapon Blueprint, its bullet look and the simple lock marker."
parent: task-600-homing-smg
kind: task
status: done
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: bp

- goal: Homing SMG weapon Blueprint, its bullet look and the simple lock marker.
- agent: bp
- depends_on: task-600-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE lock markers show on the locked robots and bullets curve to them.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-600
- usage: included in the executor run of task-600
- runs: 1
- milestone: M2
- started: 2026-11-26T12:27:42Z
- waiting_for: none
- result: BP_HomingSmg (ARRHomingSmg; ProjectileClass BP_HomingSmgBullet, LockMarkerClass BP_LockMarker), BP_HomingSmgBullet (copy of BP_Projectile on ARRHomingBullet, 11 uu player-green shot, 110 x 11 uu trail), BP_LockMarker (ARRLockMarker + Plane 150 uu with MI_LockMarker, teal M_GroundRing), BP_Miner catalogue entry; built headless by Tools/unreal/setup_homing_smg.py, compiled, saved, read back. RogueRigs.Integration.StartLoadout pass. -game check (Saved/Captures/task600-02-curve/contact_sheet.png): teal rings under the locked robots during the lock, then green bullets fanning out to 5 robots in different directions, 12 on each.

## Relations
- [[task-600-homing-smg]] — parent global task.
