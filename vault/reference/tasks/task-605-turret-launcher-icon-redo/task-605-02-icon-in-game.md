---
id: task-605-02-icon-in-game
description: "Art: Key, size and reimport the picked icon over T_Icon_turret_launcher, record it in placeholder-weapon-icons"
parent: task-605-turret-launcher-icon-redo
kind: task
status: done
---
# Redo the turret launcher icon: art

- goal: Key, size and reimport the picked icon over T_Icon_turret_launcher, record it in placeholder-weapon-icons
- agent: art
- depends_on: task-605-01-candidates
- inputs: placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), Art/UI/Icons/T_Icon_turret_launcher.png
- expected_output: see done_when
- done_when: Art/UI/Icons/T_Icon_turret_launcher.png is the keyed new icon (keep aspect, longest side 256, no pink spill) and the existing texture asset /Game/RogueRigs/UI/Icons/T_Icon_turret_launcher is reimported from it with the same settings as before; no change to the weapon-to-icon mapping; placeholder-weapon-icons has the redo row and bullet (source, review, pick, final size) and its 'Use' size of the launcher updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-605
- usage: included in the executor run of task-605
- runs: 1
- milestone: M2
- started: 2026-11-27T14:13:05Z
- waiting_for: none
- result: Picked c2 keyed with ui_icon_prepare.js --keep-aspect to Art/UI/Icons/T_Icon_turret_launcher.png (256x207, was 256x170; no pink spill, no magenta), reimported headless over /Game/RogueRigs/UI/Icons/T_Icon_turret_launcher with Tools/unreal/reimport_turret_launcher_icon.py (UI group, EditorIcon, no mips, sRGB read back unchanged); no mapping change. placeholder-weapon-icons: redo row, bullet and Use size updated.

## Relations
- [[task-605-turret-launcher-icon-redo]] — parent global task.
