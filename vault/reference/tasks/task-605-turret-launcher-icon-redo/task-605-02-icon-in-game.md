---
id: task-605-02-icon-in-game
description: "Art: Key, size and reimport the picked icon over T_Icon_turret_launcher, record it in placeholder-weapon-icons"
parent: task-605-turret-launcher-icon-redo
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T14:13:05Z
- waiting_for: none
- result: open

## Relations
- [[task-605-turret-launcher-icon-redo]] — parent global task.
