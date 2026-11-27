---
id: task-598-04-icon-in-game
description: "Bp: Import the grenade icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-598-grenade
kind: task
status: done
---
# Grenade: click-thrown grenade exploding in a radius: bp

- goal: Import the grenade icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-598-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the grenade owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 4, cache write 13926, cache read 11871, output 1644
- usage: turns 2, context start 8k peak 18k, resumes 0, 0 min, units 0.03 M, USD 0.10
- runs: 1
- milestone: M2
- started: 2026-11-27T13:55:06Z
- waiting_for: none
- result: T_Icon_grenade imported headless (236 x 256, UI group, EditorIcon, no mips; Tools/unreal/import_grenade_icon.py), WBP_Weapons GetWeaponIcon gains the Grenade branch (compiles, saved), lore line wpn_grenade added (critic pass) and card description reviewed (critic pass); RogueRigs.Upgrades.WeaponCards 5/5 (new grenade card name + icon T_Icon_grenade check) and RogueRigs.Text 6/6 pass. HUD slot icon checked at 05 C4. Budget ALERT carried from 02 (two new classes with tests, icon provider refusal and owner round trip).

## Relations
- [[task-598-grenade]] — parent global task.
