---
id: task-599-02-placeholder-blueprint
description: "Bp: Carbine weapon Blueprint and its bullet look (tracer placeholder)."
parent: task-599-carbine
kind: task
status: done
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: bp

- goal: Carbine weapon Blueprint and its bullet look (tracer placeholder).
- agent: bp
- depends_on: task-599-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE carbine bullets leave the Muzzle with their own tracer look.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-599
- usage: included in the executor run of task-599
- runs: 1
- milestone: M2
- started: 2026-11-26T08:49:50Z
- waiting_for: none
- result: BP_Carbine (parent ARRCarbine, ProjectileClass BP_CarbineBullet) and BP_CarbineBullet (copy of BP_Projectile reparented to ARRCarbineBullet: ShotMesh 48 x 20 uu streak with MI_CarbineShot, TrailMesh 360 x 20 uu with MI_CarbineShotTrail, both Glow x2 of the player laser green; green impact burst kept), BP_Miner catalogue entry, built headless by Tools/unreal/setup_carbine.py (compiled, saved, read back). -game check (Saved/Captures/task599-02-tracer): BP_CarbineBullet_C shots leave the Muzzle (ShotFirstFrame dist 0) every 1.25 s, wider and brighter than the rifle bullet. RogueRigs.Integration.StartLoadout pass.

## Relations
- [[task-599-carbine]] — parent global task.
