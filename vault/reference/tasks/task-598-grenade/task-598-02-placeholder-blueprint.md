---
id: task-598-02-placeholder-blueprint
description: "Bp: Weapon and grenade projectile Blueprints with the simple-shape placeholder and the sized cartoon explosion."
parent: task-598-grenade
kind: task
status: done
---
# Grenade: click-thrown grenade exploding in a radius: bp

- goal: Weapon and grenade projectile Blueprints with the simple-shape placeholder and the sized cartoon explosion.
- agent: bp
- depends_on: task-598-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE the grenade sphere flies its arc and the explosion matches Radius.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-598
- usage: included in the executor run of task-598
- runs: 1
- milestone: M2
- started: 2026-11-26T08:36:05Z
- waiting_for: none
- result: BP_GrenadeShell (ARRGrenadeShell, GrenadeMesh = engine Sphere 32 uu, MI_GB_Grenade player teal, no collision/shadow), BP_Grenade (ARRGrenadeWeapon, GrenadeClass = BP_GrenadeShell), BP_Miner catalogue gains BP_Grenade (d8ed5d29), via headless Tools/unreal/setup_grenade.py; rr.Debug.UseClick added for captures. -game check Saved/Captures/Grenade02b: teal sphere seen mid-flight above the throw line, barrel cartoon explosion ring at the landing point about Radius, chaser inside hit for 60; second throw toward the left rock logged 'stopped by a block'. Integration 35/35, Upgrades 16/16, Weapons.Grenade 3/3.

## Relations
- [[task-598-grenade]] — parent global task.
