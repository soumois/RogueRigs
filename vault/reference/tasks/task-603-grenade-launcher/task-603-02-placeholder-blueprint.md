---
id: task-603-02-placeholder-blueprint
description: "Bp: Grenade launcher weapon Blueprint with its tinted placeholder grenade."
parent: task-603-grenade-launcher
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade: bp

- goal: Grenade launcher weapon Blueprint with its tinted placeholder grenade.
- agent: bp
- depends_on: task-603-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE launched grenades fly and explode at the smaller Radius.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-603
- usage: included in the executor run of task-603
- runs: 1
- milestone: M2
- started: 2026-11-26T13:35:14Z
- waiting_for: none
- result: commit 9f7a9600: BP_GrenadeLauncher, BP_GrenadeLauncherShell (grenade sphere tinted player-side white; rust was tried first and read poorly on the red floor), MI_GB_GrenadeLauncherShell, BP_Miner catalogue entry, headless Tools/unreal/setup_grenade_launcher.py; Integration.StartLoadout 1/1. -game check (Saved/Captures/task603-02-gl2): auto throws every 2 s, shells fly and explode at radius 150 (log: 1 robot hit by the 2nd throw on two heavies), explosion seen on the heavy.

## Relations
- [[task-603-grenade-launcher]] — parent global task.
