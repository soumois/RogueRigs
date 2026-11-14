---
id: armored-crate-asset
description: "The armored crate secondary objective item as built (task-557): mockup, prompts, Blender script, FBX, Unreal mesh and slots. Open before touching its look."
parent: pipelines-index
kind: doc
---
# Armored crate asset

Look approved by the owner at the preview, 2026-11-14 ("Go"). Rules: [[objective-variants]] (armored crates). Built with [[blender-asset-route]] (simple prop, no Meshy credit; art-3d-lessons: Meshy is not the default).

## Files
- Mockup (keep): `Art/Source/armored-crate/20261114-171825-armored-crate-1.png`, in-game view and three-quarter view; run log `.json`, critic review `.review.json`. Prompts `Art/Source/armored-crate/prompts/01-preview-mockup.txt` (first image, temporary, in `Saved/Scratch/armored-crate/`) and `02-preview-beacon-white.txt` (correction: white beacon, gunmetal bands). Kie.ai, GPT Image 2 image-to-image, 2 runs.
- Script: `Tools/art/blender/armored_crate.py` (`-- --preview <png>` renders the barrel preview view). Scene unit scale 0.01 so the FBX holds centimetres.
- Mesh: `Art/Meshes/armored-crate/SM_ArmoredCrate.fbx` and `.report.json`: 2208 triangles, 130.2 x 130.2 x 100 cm (2 x 2 cells of 67 cm = 134), bottom-centre pivot, UV0 `UVMap` (smart project) and UV1 `LightMap` (lightmap pack).
- Unreal: `/Game/RogueRigs/Art/ArmoredCrate/SM_ArmoredCrate`, imported headless with `Tools/unreal/import_armored_crate.py` (legacy FBX path, no materials, no generated lightmap UVs); bounds (-65.1, -65.1, 0) to (65.1, 65.1, 100).

## Shape and slots
- Squat dark steel crate: lower body, lid with a slight overhang, plinth, two crossed riveted bands over the lid and down every side, eight chunky corner caps, round beacon housing at the band crossing.
- Slots: `steel` (dark gunmetal panels), `band` (lighter gunmetal bands, caps, rivets, housing), `seam` (Duskite violet glow: ring between body and lid, two vertical seams per side), `beacon` (white light cap, the blinking beacon of secondary objective items). Materials: [[task-557-armored-crates]] Blueprint subtask.

## Relations
- [[pipelines-index]] — parent index.
- [[objective-variants]] — the armored crate rules and look.
- [[blender-asset-route]] — how the mesh is built.
- [[task-557-armored-crates]] — the task that made it.
