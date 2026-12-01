---
id: art-prompts-rare-ore
description: "Rare ore vein and shard: five look proposals, owner pick C emerald seam, turnaround sheets for his Meshy generation, prompt files, runs, critic verdicts."
parent: art-prompts
kind: note
---
# Rare ore — vein and shard look proposals

Owner request (2026-11-20, [[task-579-rare-ore-dig-objective]]): rare ore veins dug by the drone in walls along paths, each popping one shard the miner picks up; main colour one not yet used in [[color-code]], clearly apart from Duskite and heal ore; the owner picks one proposal and generates the vein and shard meshes in Meshy himself. Choice (owner 2026-11-21, verbatim: "pour le minerai, j'aime bien le fait d'intégrér le minerai à la roche ( ça sera surement une amélioration future pour le minerai de vie et mauve actuel, mais il faut qu'on puisse le voir d'au dessus aussi, va pour le vert sinon"): proposal C, emerald seam, the ore set into the rock and readable from above; green kept despite the critic fail (green family of the Shooter and the player shots), a deviation he chose. Integrating Duskite and heal ore the same way is a future idea, not part of this task. Colour in [[color-code]].

## Proposals
GPT Image 2 on Kie.ai through `Tools/art/kie_image.js`, 1:1, 1K, 6 credits per run (30 credits). Prompt files in `Art/Source/rare-ore/prompts/`; images and run logs in `Art/Source/rare-ore/`. Each image: the vein in one game wall block (lilac top, orange rim, violet sides, white beacon) and the shard beside it.

| Proposal | Prompt file | Run | Critic ([[agent-style-guide]]) |
|---|---|---|---|
| A sapphire spikes: radiating royal blue prisms | `01-proposal-a-sapphire-spikes.txt` | `20261121-040333` | fail [[color-code]]: spike cluster reads like the Duskite crystal clusters, white-cyan core near the XP cyan; blue itself is free |
| A2 sapphire seam: flat royal blue plates in a diagonal seam over the top edge, flat tablet shard | `05-proposal-a-sapphire-seam-fix.txt` (image-to-image from A) | `20261121-040936` | vein pass (free colour, apart from Duskite and heal ore); shard fail [[color-code]] as a reminder: cyan-turquoise centre and polygon outline near the cyan hex-nut XP pickup (hint: lighter royal blue centre, long clipped-corner tablet) |
| B frost geode: ice-white crystals in an open geode | `02-proposal-b-frost-geode.txt` | `20261121-040436` | fail [[color-code]]: white and lavender compete with the white beacon, marked rocks and rock debris; rim and sides off the rock look; shard barely glows |
| C emerald seam: deep green plates in a diagonal seam | `03-proposal-c-emerald-seam.txt` | `20261121-040539` | fail [[readability-rules]]: green family of the shooter and player shots; best shape separation; shard dark on the floor |
| D amber nuggets: glowing honey amber lumps | `04-proposal-d-amber-nuggets.txt` | `20261121-040658` | fail [[readability-rules]]: reads orange ("explodes"); shard reads as a bomb core |

- One correction round was made (A to A2), on the critic's advice; the second verdict still flags the A2 shard, so the owner decides (wall correction rule of [[agent-executor]]).
- Comparison sheet (temporary): `Saved/Scratch/rare-ore/task-579-02-proposals-sheet.png`, with the in-game placeholder frame `Saved/Captures/t579_01b/zoom-b.png`.
- Labels: C (`20261121-040539`) is keep in `Art/Source/rare-ore/`; A, A2, B, D and their run logs are temporary, moved to `Saved/Scratch/rare-ore/`. Prompt files stay as the record.

## Turnaround
Image-to-image from C, 16:9, 1K, 4 runs (24 credits). Keep (owner Meshy inputs, waiting for his go):
- Vein: `20261121-152748-rare-ore-1.png` (prompt `08-turnaround-vein-fix.txt`, correction of run `20261121-152354` from `06-turnaround-vein.txt`, whose side view was a thin slab with a seam band). The rock block with the emerald seam over the front face and a third of the top. Critic: fail A17 (minor) twice: a stray emerald patch at the lower-left edge of the side view, side view about 83 % of the front width; front and back clean and consistent (A18), so the owner may give Meshy only those two. Top readable from above.
- Shard: `20261121-152854-rare-ore-1.png` (prompt `09-turnaround-shard-fix.txt`, correction of run `20261121-152500` from `07-turnaround-shard.txt`, which had no glowing core). Critic: pass; the glow is painted, so the in-game core needs an emissive material.
- The first runs are temporary in `Saved/Scratch/rare-ore/`; sheet of both keeps: `Saved/Scratch/rare-ore/task-579-02-turnarounds-sheet.png`.
- In game the vein actor sits in the wall cell (67 uu, rock top 153 uu): the Meshy block can be used whole or reduced to the seam plates at import (subtask 03).

## Crew-built meshes (task-579-03)
Meshy dropped (owner 2026-12-02); Blender route, no image-to-3D. Script `Tools/art/blender/rare_ore.py` (seed 579), source `Art/Source/rare-ore/rare_ore.blend`, FBX, reports and previews in `Art/Meshes/rare-ore/`; import `Tools/unreal/import_rare_ore_mesh.py` (headless) into `/Game/RogueRigs/Art/RareOre/`.
- `SM_RareOreVein_01`: 2776 tris, emerald plates only, set into the faces and top of the grid's own rock cell (67 x 67 x 153, pivot cell centre on the floor top): a seam on each of the four faces (a quarter turn still shows one) and a band across the top. Slots `MI_RareOreVein_Face`, `MI_RareOreVein_Side` (M_DepositCrystalGlow).
- `SM_RareOreShard_01`: 42 tris, 35 x 26 x 20 cm faceted tablet; slots `MI_RareOreShard_Body`, `MI_RareOreShard_Core` (M_XPNutGlow); pickup `BP_PickupRareOreShard` (copy of BP_PickupXPBig).
- Critic: vein pass at round 2; shard fail twice (reads as one flat mint blob on the floor, core not visible), owner decides at the preview.

## Relations
- [[art-prompts]] — parent: prompt method and chains.
- [[task-579-rare-ore-dig-objective]] — the task that asked for these proposals.
- [[ore-blocks]] — Duskite, the ore the rare ore must not resemble.
- [[heal-ore]] — heal ore, the other ore to stay apart from.
- [[objective-variants]] — the rare ore veins secondary objective rules.
