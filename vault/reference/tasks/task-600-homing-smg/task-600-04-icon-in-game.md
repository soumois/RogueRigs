---
id: task-600-04-icon-in-game
description: "Bp: Import the homing SMG icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-600-homing-smg
kind: task
status: done
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: bp

- goal: Import the homing SMG icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-600-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the homing SMG owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 10, cache write 20167, cache read 75788, output 3501
- usage: turns 5, context start 8k peak 24k, resumes 0, 1 min, units 0.05 M, USD 0.19
- runs: 1
- milestone: M2
- started: 2026-11-26T12:35:04Z
- waiting_for: none
- result: T_Icon_homing_smg imported headless (Tools/unreal/import_homing_smg_icon.py, settings of T_Icon_carbine: UI group, EditorIcon, no mips, 256x139); WBP_Weapons GetWeaponIcon Homing SMG branch (MCP write_graph_dsl, compiled, saved); C++ mapping already in URRIconSettings (01). Card lore line wpn_homing_smg in weapon_texts.json + RRTextContentLibrary id, style-guide pass. Card icon test in RogueRigs.Upgrades.WeaponCardsDefaults (card name Homing SMG maps to T_Icon_homing_smg): WeaponCards 5/5, RogueRigs.Text 6/6. HUD slot 2 shows the icon in -game (Saved/Captures/task600-05-smg/hud.png). Editor closed with --kill after the save (a save prompt for unrelated dirty packages). ALERT cause: see 03.

## Relations
- [[task-600-homing-smg]] — parent global task.
