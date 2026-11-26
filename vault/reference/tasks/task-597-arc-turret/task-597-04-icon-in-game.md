---
id: task-597-04-icon-in-game
description: "Bp: Import the arc turret icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-597-arc-turret
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look: bp

- goal: Import the arc turret icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-597-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the arc turret owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 4, cache write 15909, cache read 11949, output 2550
- usage: turns 2, context start 8k peak 20k, resumes 0, 0 min, units 0.03 M, USD 0.13
- runs: 1
- milestone: M2
- started: 2026-11-26T08:17:58Z
- waiting_for: none
- result: f87491a7: T_Icon_arc_turret imported (UI group, no mips, sRGB, TC_EditorIcon like the launcher icon); WBP_Weapons GetWeaponIcon gets the 'Arc turret' branch (old chain rewritten, 11 orphan nodes deleted, compiled true, saved); cards use URRIconLibrary whose C++ map got 'Arc turret' in 01. Card lore: wpn_arc_turret added to weapon_texts.json and to the lore id list (RRTextContentLibrary, the loader rejected unknown ids), text passed style-guide. -game frames: HUD slot 4 shows the arc icon with 2 charge blocks (Saved/Captures/ArcCard3/hudzoom.png), new-weapon card shows icon, name, description and lore (Saved/Captures/ArcCard5). RogueRigs.Text 6/6. Over budget (cause: Niagara built through MCP and arc visibility diagnosis in 02, card capture timing retries here).

## Relations
- [[task-597-arc-turret]] — parent global task.
