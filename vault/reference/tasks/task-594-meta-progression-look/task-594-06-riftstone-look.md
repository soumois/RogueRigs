---
id: task-594-06-riftstone-look
description: "Bp: Riftstone deposits, pickups and HUD icon in the chosen colour on the Duskite meshes."
parent: task-594-meta-progression-look
kind: task
status: done
---
# Meta-progression look: game logo, title, saves, modal and upgrades screen look, upgrade icons, Riftstone look: bp

- goal: Riftstone deposits, pickups and HUD icon in the chosen colour on the Duskite meshes.
- agent: bp
- depends_on: task-594-05-upgrades-screen-look
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md)
- expected_output: see done_when
- done_when: Riftstone reads apart from Duskite in a level; color-code row added; doc nodes updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-594
- usage: included in the executor run of task-594
- runs: 1
- milestone: M2
- started: 2026-11-24T18:38:29Z
- waiting_for: none
- result: Riftstone sapphire (owner pick A): MI_RiftstoneDeposit_Crystal Color (0.01,0.045,0.6), Glow (0.03,0.09,0.85) x0.6; chunks Bright/Dark at glow 1.5/1 (first try at the old glow read ice-blue, lowered once); _Temp instances renamed, OreTypes.csv DepositMaterial updated, BP_PickupRiftstone repointed; HUD RiftstoneIcon = T_Meta_Icon_Riftstone. Seen -game 1920x1080: deposit and chunks blue beside violet Duskite crystals and pale Duskite chunks, HUD icon blue (Saved/Captures/T594_L_pick/l1_00.png, T594_L_1080). color-code Riftstone row added; sys-riftstone, wbp-ore-counter updated (924747bf). Tests RogueRigs.Riftstone 2/2, RogueRigs.MetaUpgrade 2/2.

## Relations
- [[task-594-meta-progression-look]] — parent global task.
