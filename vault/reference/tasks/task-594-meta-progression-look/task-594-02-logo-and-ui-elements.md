---
id: task-594-02-logo-and-ui-elements
description: "Art: kept assets from the validated mockups: logo, slot card, trash and bar, modal frame, upgrade tile, 12 upgrade icons, Riftstone icon."
parent: task-594-meta-progression-look
kind: task
status: done
---
# Meta-progression look: game logo, title, saves, modal and upgrades screen look, upgrade icons, Riftstone look: art

- goal: Kept assets from the validated mockups: the logo, slot card, trash button and bar, modal frame, upgrade tile, the 12 upgrade icons and the Riftstone icon.
- agent: art
- depends_on: task-594-01-look-preview
- inputs: kie-image-workflow (vault/reference/tech/pipelines/kie-image-workflow.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md)
- expected_output: see done_when
- done_when: Each element is in Art/Source and imported, listed in a vault node; existing sprites reused where one matches.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 10, cache write 35610, cache read 94199, output 6920
- usage: turns 5, context start 8k peak 36k, resumes 1 (message x1), 1 min, units 0.09 M, USD 0.34
- runs: 1
- milestone: M2
- started: 2026-11-24T17:07:29Z
- waiting_for: none
- result: 9 Kie.ai images (54 credits) after the validated mockups, critic 9 pass 0 fail (notes: tile frame mid-side plates, delete plate red ends, magazine reads near a notepad). Cut by Art/Source/meta-progression-ui/scripts/cut_ui.js into Art/UI/Meta: T_Meta_Logo, PanelFrame, TileFrame, HeaderPlate, ButtonDelete, 12 T_Meta_Icon_* (11 upgrades + Trash) and T_Meta_Icon_Riftstone; imported in /Game/RogueRigs/UI/Meta; reused T_Shop_ButtonContinue and T_Icon_Ore (Starting Duskite). Listed in meta-progression-ui-assets. C++ hook MaxedFrame on the upgrade tile added early (144c070a) for the mockup gold max frame.

## Relations
- [[task-594-meta-progression-look]] — parent global task.
