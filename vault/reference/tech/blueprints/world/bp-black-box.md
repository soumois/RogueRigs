---
id: bp-black-box
description: "BP_BlackBox and the black box wreck materials: six instances of M_ArmoredCrate plus the shared objective beacon; open to change the black box look."
parent: blueprints-world-index
kind: doc
---
# BP_BlackBox

- asset_path: /Game/RogueRigs/Blueprints/Objectives/BP_BlackBox
- parent_class: ARRBlackBox (/Script/RogueRigs.RRBlackBox, task-558-03, [[sys-objectives-secondary]])
- purpose: the display of one black box, a Rig wreck buried in rock; spawned by the grid at each black box centre on the floor top (BP_ArenaGrid `BlackBoxClass`, [[bp-arena-grid]]), its top showing above the 153 uu rock top; hidden and destroyed when the black box opens (dug out or freed by an explosion).
- components: inherited from C++ only: Root, Body (SM_BlackBoxWreck, no collision, no light shadow). No blob shadow (it stands inside rock). No component added, no override.
- exposed_defaults: DestroyDelay 2 (C++ default).
- events: none (Open keeps its native implementation).
- logic_in_bp: none.
- assets (/Game/RogueRigs/Art/BlackBoxWreck/, task-558-04): the slot materials are set on SM_BlackBoxWreck itself ([[black-box-wreck-asset]]), all instances of M_ArmoredCrate ([[bp-armored-crate]]): white = MI_BlackBox_White (BaseColor linear 0.62 / 0.60 / 0.55), teal = MI_BlackBox_Teal (0.06 / 0.28 / 0.29), metal = MI_BlackBox_Metal (0.08 / 0.085 / 0.10, Metallic 0.1), rust = MI_BlackBox_Rust (0.28 / 0.11 / 0.05, Metallic 0.1), box = MI_BlackBox_Box (0.03 / 0.03 / 0.035), chip = MI_BlackBox_Chip (magenta 1 / 0.03 / 0.62, emissive same x 6, steady), beacon = MI_ObjectiveBeacon (shared white beacon, 1.25 Hz).
- made_by: `Tools/unreal/setup_black_box.py`, headless (`UnrealEditor-Cmd -run=pythonscript`, editor closed); rerunnable, it updates existing assets and prints read-back lines `BLACKBOXSETUP`.
- owner_agent: agent-bp
- verified: task-558-04: script read back the 7 slot materials and BP_ArenaGrid BlackBoxClass = BP_BlackBox_C, BlackBoxChipClass = BP_PickupXPBig_C. -game L_ArenaM1 1920 x 1080 with `-RRSecondaryObjective=2`: black box 0 seen in the rock top as a white and teal wreck with the magenta box, in a 2 x 2 opening with the rock's orange rim; the beacon on, off, on in frames 0.27 s apart (Saved/Captures/t558_04c/c1zoom.png); dug by the drone after `rr.BlackBox.Reach 0`, counter BLACK BOXES 1/3 on the chip pickup (Saved/Captures/t558_04).

## Relations
- [[blueprints-world-index]] — parent index.
- [[sys-objectives-secondary]] — the C++ black box actor and rules.
- [[bp-arena-grid]] — spawns it through BlackBoxClass.
- [[black-box-wreck-asset]] — the mesh and its slots.
- [[bp-armored-crate]] — M_ArmoredCrate and the shared beacon instance.
