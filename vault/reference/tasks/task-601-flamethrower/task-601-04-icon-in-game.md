---
id: task-601-04-icon-in-game
description: "Bp: Import the flamethrower icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-601-flamethrower
kind: task
status: done
---
# Flamethrower: short continuous cone toward the aim: bp

- goal: Import the flamethrower icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-601-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the flamethrower owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 18668, cache read 50984, output 2668
- usage: turns 4, context start 8k peak 23k, resumes 0, 0 min, units 0.04 M, USD 0.16
- runs: 1
- milestone: M2
- started: 2026-11-26T13:03:13Z
- waiting_for: none
- result: T_Icon_flamethrower imported headless (Tools/unreal/import_flamethrower_icon.py, settings of T_Icon_carbine, 256x106); WBP_Weapons GetWeaponIcon Flamethrower branch (MCP write_graph_dsl, compiled, saved); C++ mapping in URRIconSettings since 01. Card lore line wpn_flamethrower in weapon_texts.json + RRTextContentLibrary id, style-guide pass. Card icon test in RogueRigs.Upgrades.WeaponCardsDefaults (card name Flamethrower maps to T_Icon_flamethrower): WeaponCards 5/5, RogueRigs.Text 6/6. HUD slot 2 shows the icon in -game (Saved/Captures/task601-05-flame/hud.png). Editor closed cleanly. ALERT cause (run over budget): see 03.

## Relations
- [[task-601-flamethrower]] — parent global task.
