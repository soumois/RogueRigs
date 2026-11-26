---
id: task-599-04-icon-in-game
description: "Bp: Import the carbine icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-599-carbine
kind: task
status: done
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: bp

- goal: Import the carbine icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-599-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the carbine owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 18055, cache read 50410, output 2322
- usage: turns 4, context start 8k peak 22k, resumes 0, 0 min, units 0.04 M, USD 0.15
- runs: 1
- milestone: M2
- started: 2026-11-26T08:56:05Z
- waiting_for: none
- result: T_Icon_carbine imported from Art/UI/Icons (TEXTUREGROUP_UI, TC_EditorIcon, no mips, as the arc turret icon); WBP_Weapons GetWeaponIcon gains the Carbine branch (compiled, saved); the card uses the C++ mapping Carbine -> T_Icon_carbine (URRIconSettings, set in 01). Card lore line wpn_carbine 'Bored from an old core-sample drill; one slug goes clean through the whole line.' (style-guide pass) in weapon_texts.json + GetWeaponTextIds. HUD slot icon seen in game (Saved/Captures/task599-05-line/hud.png). Card icon checked by test (RogueRigs.Upgrades.WeaponCards: carbine card name Carbine -> GetWeaponIconByName = T_Icon_carbine), not seen on a frame: -game screenshots of the level-up screen after card picks are never written (engine logs them taken, no file), unverified visually. Build OK, RogueRigs.Text 6/6, Upgrades.WeaponCards 5/5. ALERT-free; style-guide hand-back arrived as a message turn.

## Relations
- [[task-599-carbine]] — parent global task.
