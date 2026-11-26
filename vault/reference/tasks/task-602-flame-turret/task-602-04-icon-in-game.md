---
id: task-602-04-icon-in-game
description: "Bp: Import the flame turret icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-602-flame-turret
kind: task
status: done
---
# Flame turret: placed turret with a flamethrower: bp

- goal: Import the flame turret icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-602-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the flame turret owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 4, cache write 13942, cache read 12097, output 1857
- usage: turns 2, context start 8k peak 18k, resumes 0, 0 min, units 0.03 M, USD 0.11
- runs: 1
- milestone: M2
- started: 2026-11-26T13:23:00Z
- waiting_for: none
- result: T_Icon_flame_turret imported headless (import_flame_turret_icon.py, 256x166, UI group, EditorIcon, no mips); WBP_Weapons GetWeaponIcon gains the 'Flame turret' branch (write_graph_dsl, all 8 returns read back), compiled and saved; C++ mapping URRIconSettings already added in 01. Card texts: description and lore line wpn_flame_turret ('Welded a smelter burner onto a spare turret post; it scorches whatever wanders close.'), style-guide pass on both. Tests Upgrades.WeaponCards 5/5 (card icon = T_Icon_flame_turret), Text 6/6. HUD slot icon seen in the 05 capture. ALERT cause if any: style-guide hand-back counted as a message.

## Relations
- [[task-602-flame-turret]] — parent global task.
