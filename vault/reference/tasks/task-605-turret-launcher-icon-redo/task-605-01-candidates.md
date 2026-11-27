---
id: task-605-01-candidates
description: "Art: Preview: 4 GPT Image 2 candidates of the new turret launcher icon, style-guide pass and pick"
parent: task-605-turret-launcher-icon-redo
kind: task
status: in-progress
---
# Redo the turret launcher icon: art

- goal: Preview: 4 GPT Image 2 candidates of the new turret launcher icon, style-guide pass and pick
- agent: art
- depends_on: none
- inputs: turret (vault/reference/gdd/weapons/turret.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), Art/UI/Icons/T_Icon_arc_turret.png, Art/UI/Icons/T_Icon_flame_turret.png, Art/UI/Icons/T_Icon_turret_launcher.png, Art/Source/arc-turret-icon/, Art/Source/flame-turret-icon/
- expected_output: see done_when
- done_when: 4 candidates requested with the arc and flame turret icons as reference; the style-guide agent reviewed them against the art style guide and the two reference icons (proportions included) and picked one; the pick, its prompt and the review are in Art/Source/turret-launcher-icon/, rejected candidates only in Saved/Scratch/; a labelled sheet shows the candidates next to the two reference icons and the old launcher icon; preview go: the style-guide pick (owner away, Q1 default) or the owner go if Q1 is answered otherwise. A provider refusal is not reworded: owner wait.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T14:10:29Z
- waiting_for: none
- result: open

## Relations
- [[task-605-turret-launcher-icon-redo]] — parent global task.
