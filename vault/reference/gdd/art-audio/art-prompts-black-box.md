---
id: art-prompts-black-box
description: "Black box new look: four Rig wreck proposals, prompts, critic verdicts, owner pick A (crashed recorder pod), turnaround sheet for his Meshy mesh."
parent: art-prompts
kind: note
---
# Black box — look proposals and turnaround

Owner request (2026-11-20, [[task-577-black-box-shootable]]): the black box gets a new look from a proposal he picks; he generates the mesh in Meshy himself. Rules: [[objective-variants]] (black boxes).

## Proposals
GPT Image 2 on Kie.ai through `Tools/art/kie_image.js`, text-to-image, 1:1, 1K, 6 credits per run. Prompt files in `Art/Source/black-box/prompts/`.

| Proposal | Prompt file | Run | Critic |
|---|---|---|---|
| A crashed recorder pod | `01-proposal-a-pod.txt` | `20261121-032923` | pass |
| B wrecked Rig walker | `02-proposal-b-walker.txt` | `20261121-033027` | fail colour code: data slot violet, not magenta; may read as a dead robot |
| C broken cargo sled | `03-proposal-c-sled.txt` | `20261121-033130` | fail A6: the dark strapped core dominates from above and reads as the armored crate |
| D toppled survey station | `04-proposal-d-mast.txt` | `20261121-033234` | pass, may read as a turret or gun from above |

Owner pick (2026-11-21, verbatim): "A pour la boîte". A is keep (`Art/Source/black-box/20261121-032923-black-box-1.png`); B, C, D and their run logs are temporary, in `Saved/Scratch/black-box/`.

## Turnaround (keep)
- First sheet, image-to-image from A, 16:9: `05-turnaround-a-pod.txt`, run `20261121-152344`. Critic fail: the middle view was a three-quarter view, not a 90 degree profile; body rounder than A. Kept in `Art/Source/black-box/` as the first step of the chain.
- Correction (Image 1 = first sheet, Image 2 = A): `06-turnaround-side-fix.txt`, run `20261121-152550-black-box-1.png`, the sheet for Meshy: front, side profile (elongated capsule, nozzle at the back, one strut at each end), back. Critic: side profile pass, the three views describe one object; three small fails left for the owner to accept or correct: the top lamp lens faces both front and side (Meshy may muddle it; fix: a round white dome seen from front and sides), all views seen slightly from above (not level), struts taller and more upright than in A.
- Credits: 36 (six runs).
- Owner go on the sheet (2026-11-21, relayed): he generated the Meshy mesh from this sheet as it was, the lamp fix not asked.
- Meshy export: `Art/Source/black-box/Meshy_AI_Rustbucket_Scout_Drone_20261121_texture_fbx.zip`; cleanup and import in [[black-box-mesh]].

## Relations
- [[art-prompts]] — parent: prompt method and chains.
- [[task-577-black-box-shootable]] — the task that asked for this look.
- [[black-box-wreck-asset]] — the previous wreck it replaces.
- [[black-box-mesh]] — the game mesh made from the owner's Meshy export.
- [[objective-variants]] — the black box rules.
