---
id: task-603-04-icon-in-game
description: "Bp: Import the grenade launcher icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-603-grenade-launcher
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade: bp

- goal: Import the grenade launcher icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-603-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the grenade launcher owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 15953, cache read 29915, output 2172
- usage: turns 3, context start 8k peak 20k, resumes 0, 0 min, units 0.03 M, USD 0.13
- runs: 1
- milestone: M2
- started: 2026-11-26T13:42:13Z
- waiting_for: none
- result: bf4b4920: T_Icon_grenade_launcher imported headless (import_grenade_launcher_icon.py, UI group, EditorIcon, no mips, 256x134); WBP_Weapons GetWeaponIcon Grenade launcher branch (compiled, saved; no Grenade branch, on purpose); card description and lore line wpn_grenade_launcher both passed by style-guide; card icon test in Upgrades.WeaponCardsDefaults (5/5), Text 6/6. HUD slot icon seen in game (Saved/Captures/task603-05-gl2/hud.png); the card itself is covered by the test (level-up screenshots after a pick are not written by the capture tool).

## Relations
- [[task-603-grenade-launcher]] — parent global task.
