---
id: task-604-04-icon-in-game
description: "Bp: Import the orbit drones icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-604-orbit-drones
kind: task
status: done
---
# Orbit drones: 3 drones circling the miner and damaging robots: bp

- goal: Import the orbit drones icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-604-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the orbit drones owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 4, cache write 13530, cache read 12106, output 1655
- usage: turns 2, context start 8k peak 18k, resumes 0, 0 min, units 0.03 M, USD 0.10
- runs: 1
- milestone: M2
- started: 2026-11-26T14:04:44Z
- waiting_for: none
- result: 173c46de: T_Icon_orbit_drones imported headless (import_orbit_drones_icon.py, UI group, EditorIcon, no mips, 256x81); WBP_Weapons GetWeaponIcon Escort drones branch (MCP write_graph_dsl, compiled, saved, read back; no Grenade branch, on purpose); card description and lore line wpn_orbit_drones (critic alternative 'gets in the way' to avoid echoing the flame turret line) both passed by style-guide; card icon test in Upgrades.WeaponCards (5/5), Text 6/6. HUD slot icon seen in game (Saved/Captures/task604-05-od/hud-hud.png: three drones on a ring, 3 magazine segments); the card itself is covered by the test (level-up screenshots after a pick are not written by the capture tool). Editor closed with --kill after WBP_Weapons was saved (prompt for the unrelated L_ArenaM1 actor).

## Relations
- [[task-604-orbit-drones]] — parent global task.
