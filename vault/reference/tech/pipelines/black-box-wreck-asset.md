---
id: black-box-wreck-asset
description: "The black box wreck secondary objective item as built (task-558): mockup, prompts, Blender script, FBX, Unreal mesh and slots. Open before touching its look."
parent: pipelines-index
kind: doc
---
# Black box wreck asset

Look approved by the owner at the preview, 2026-11-14 ("Go"). Rules: [[objective-variants]] (black boxes). Built with [[blender-asset-route]] (simple prop, no Meshy credit), as [[armored-crate-asset]].

## Files
- Mockup (keep): `Art/Source/black-box-wreck/20261114-185849-black-box-wreck-1.png`, in-game view and three-quarter view; run log `.json`, critic review `.review.json`. Prompts `Art/Source/black-box-wreck/prompts/01-preview-mockup.txt` (first image, temporary, in `Saved/Scratch/black-box-wreck/`) and `02-preview-no-cracks.txt` (correction: smooth rock top, magenta line). Kie.ai, GPT Image 2 image-to-image, 2 runs.
- Script: `Tools/art/blender/black_box_wreck.py` (`-- --preview <png>` renders the barrel preview view, ortho 230).
- Mesh: `Art/Meshes/black-box-wreck/SM_BlackBoxWreck.fbx` and `.report.json`: 1162 triangles, 130 x 108.5 x 196 cm (2 x 2 cells of 67 cm = 134), bottom-centre pivot on the floor; the rock top is at 153 (grid `BlockHeight`), so about the top 43 cm (shoulder plates, black box, arm, beacon) show above a rock mass. UV0 `UVMap`, UV1 `LightMap`.
- Unreal: `/Game/RogueRigs/Art/BlackBoxWreck/SM_BlackBoxWreck`, imported headless with `Tools/unreal/import_black_box_wreck.py` (legacy FBX path, no materials, no generated lightmap UVs); bounds (-65, -54.3, 0) to (65, 54.3, 196).

## Shape and slots
- Crashed Rig machine, slightly tilted: dark frame core, skirt plates (buried), faceted white and teal shoulder plates, a torn plate, a rust patch, a thruster ring on -X, a broken rusty arm with a gripper and a snapped piston on +X, a strapped black flight-recorder box with two magenta light bands on top, the beacon housing and white light dome on the box.
- Slots in order: `white`, `teal`, `metal`, `rust`, `box`, `chip` (magenta light, emissive), `beacon` (white light, the blinking beacon of secondary objective items). Materials: [[task-558-black-boxes]] Blueprint subtask.

## Relations
- [[pipelines-index]] — parent index.
- [[objective-variants]] — the black box rules and look.
- [[blender-asset-route]] — how the mesh is built.
- [[armored-crate-asset]] — the first secondary objective item, same route.
- [[task-558-black-boxes]] — the task that made it.
- [[black-box-mesh]] — the owner's pod mesh that replaced it in game (task-577).
