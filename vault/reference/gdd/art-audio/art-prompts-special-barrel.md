---
id: art-prompts-special-barrel
description: "Special barrel new explosive object: four non-barrel proposals (gas cluster, fuel cell, cell pack, sphere tank), prompt files, runs, critic verdicts, owner pick, turnaround."
parent: art-prompts
kind: note
---
# Special barrel — non-barrel explosive object proposals

Owner request (2026-11-20, [[task-578-special-barrel-new-mesh]]): the special barrel keeps its rules but needs a silhouette that never reads as the normal barrel; main colour orange kept (explodes, [[readability-rules]]); the owner picks one proposal and generates the mesh in Meshy himself. Choice: open (waiting for the owner pick).

## Proposals
GPT Image 2 on Kie.ai through `Tools/art/kie_image.js`, 1:1, 1K, 6 credits per run. Prompt files in `Art/Source/special-barrel/prompts/`; images and run logs in `Art/Source/special-barrel/`.

| Proposal | Prompt file | Image run | Top-down read | Critic |
|---|---|---|---|---|
| A gas cluster: four orange gas bottles in a square gunmetal cage, valve manifold | `03-proposal-a-gas-cluster.txt` | `20261121-033555` | four round tops in a square frame (critic: may read as four small barrels) | pass |
| B fuel cell: hexagonal orange cell, glowing core window, square base | `04-proposal-b-fuel-cell.txt` | `20261121-033659` | bright core in a hexagon on a square base (critic: close to the barrel lid read, glowing core echoes the kamikaze) | pass |
| C cell pack: strapped stack of orange cell blocks on a pallet, grey control box | `05-proposal-c-cell-pack.txt` | `20261121-034229` | square of blocks crossed by two straps; the critic's best top-down read | pass |
| D sphere tank: faceted orange sphere in a square cradle with four corner feet | `06-proposal-d-sphere-tank.txt`, corrected by `07-proposal-d-sphere-tank-fix.txt` (image-to-image from the first D) | `20261121-033905`, corrected `20261121-034454` | round tank framed by a square cradle | fail A1 twice: facets too fine; the image-to-image correction barely changed the sphere (critic: lower half still many small facets). Kept as a proposal with the fail stated; the owner decides (critic hint: "exactly 8 large flat side panels around and 4 bands, no small facets", or ask Meshy for a coarse sphere) |

- Prompt C as sent holds two design lines: the first wording (demolition charges, detonator) was refused by the provider content filter (run `20261121-033803`, log moved to `Saved/Scratch/special-barrel/`); the rerun kept that line by mistake and added the neutral "power cell pack" line. The image follows the second line.
- Comparison sheet (temporary): `Saved/Scratch/special-barrel/task-578-01-proposals-sheet.png`, with the normal barrel reference and the before frame `Saved/Captures/t559_04/c1_crop.png`.
- Labels: the four proposal images and their run logs are temporary until the owner pick; the picked image and its turnaround become keep, the others move to `Saved/Scratch/special-barrel/`. Prompt files stay as the record. Earlier files `01-preview-mockup.txt`, `02-preview-burst-sign.txt` and run `20261114-215319` belong to the replaced banded barrel look ([[task-559-special-barrels]]).

## Turnaround
open: made from the picked proposal (front, side, back on plain white, A17), for the owner's Meshy generation.

## Relations
- [[art-prompts]] — parent: prompt method and chains.
- [[task-578-special-barrel-new-mesh]] — the task that asked for these proposals.
- [[barrel]] — the normal barrel the new object must not resemble.
- [[barrel-asset]] — the normal barrel as built.
- [[objective-variants]] — the special barrels secondary objective rules.
