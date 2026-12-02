---
id: art-prompts-rare-ore
description: "Rare ore vein and shard: look proposals, owner pick C emerald, turnarounds, crew-built meshes (no Meshy) and how to regenerate them, critic verdicts."
parent: art-prompts
kind: note
---
# Rare ore — vein and shard look proposals

Owner request (2026-11-20, [[task-579-rare-ore-dig-objective]]): rare ore veins dug by the drone in walls along paths, each popping one shard the miner picks up; main colour one not yet used in [[color-code]], clearly apart from Duskite and heal ore; the owner picks one proposal; the meshes were to be his Meshy generations, replaced on 2026-12-02 by meshes the crew builds itself (no Meshy, below). Choice (owner 2026-11-21, verbatim: "pour le minerai, j'aime bien le fait d'intégrér le minerai à la roche ( ça sera surement une amélioration future pour le minerai de vie et mauve actuel, mais il faut qu'on puisse le voir d'au dessus aussi, va pour le vert sinon"): proposal C, emerald seam, the ore set into the rock and readable from above; green kept despite the critic fail (green family of the Shooter and the player shots), a deviation he chose. Integrating Duskite and heal ore the same way is a future idea, not part of this task. Colour in [[color-code]].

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
- The turnarounds stay as the look reference only: Meshy was dropped (owner 2026-12-02).

## Crew-built meshes (task-579-03)
Meshy dropped (owner 2026-12-02, "il va falloir que tu crées le mesh toi-même"); Blender route ([[blender-asset-route]]), no image-to-3D. Shape after two owner previews: emerald crystals growing out of the rock, not plates in a seam (owner refusal of flat plates "posé à plat sur la roche"); the blinking beacon removed (owner "retire juste la light qui clignote"); colour darkened (owner "Go + foncer").
- `SM_RareOreVein_01` (retouch [[task-620-rare-ore-vein-faces-tips]], owner 2026-12-02 "pas de cristaux sur le versant"): 227 tris, 9 chunky faceted hexagonal crystals in one cluster growing out of the top of the grid's own rock cell (67 x 67, rock top 153; the grid draws the rock) from a dark seam, leans capped at 30 degrees so nothing hangs over an edge; the four faces are plain rock (no face crystal, nothing floating). The random quarter turn (Q8) is kept. Pivot cell centre on the floor top, +X = the face to the floor. Slots emerald_body, emerald_tip, emerald_seam.
- `SM_RareOreShard_01` ([[task-622-rare-ore-shard-no-rock]], owner 2026-12-02 "Retirer la roche"): 118 tris, 25 x 25 x 27 cm, five emerald crystals cut flat at z=0 (rests on its base), no rock; slots shard_body, shard_tip, shard_core (shard_rock removed; the stale asset with that slot is deleted by the import script). In game at Blueprint scale 0.92 (owner "taille réduite", was 1.53): about a Duskite chunk on screen ([[bp-pickup-rare-ore-shard]]).
- materials (all on M_DepositCrystalGlow, the Duskite crystal material, [[bp-deposit-crystal-material]]): MI_RareOreVein_Face and MI_RareOreShard_Body deep emerald; MI_RareOreVein_Tip and MI_RareOreShard_Tip one step lighter than the body with a body-level glow (owner "la pointe doit variée trés peu"; the earlier pale mint strong glow came from the critic, not the owner); MI_RareOreShard_Core a slightly lighter emerald with a low glow, never white or mint (owner Q3, then at the preview "il y en a un qui a encore une surface extremement clair": the first core, glow 2.0 light mint, was dimmed again); shard crystals roughness 0.7 (critic: a near-white specular facet); MI_RareOreVein_Seam dark emerald. Values in the import script.
- regenerate: 1) mesh: `"$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/rare_ore.py` (seed 579; writes `Art/Meshes/rare-ore/SM_RareOre*_01.fbx`, `.report.json`, previews in `Art/Meshes/rare-ore/preview/`, source `Art/Source/rare-ore/rare_ore.blend`); 2) Unreal, editor closed: `node Tools/unreal/ue.js py Tools/unreal/import_rare_ore_mesh.py` (reimport into `/Game/RogueRigs/Art/RareOre/`, material instances, slot assignment, `BP_PickupRareOreShard`; prints RAREOREMESH read-backs, rerunnable). Colours are changed in the import script, shapes in the Blender script.
- critic (style-guide, `Art/Source/rare-ore/t579_03_slice*.review.json`, then `task-620-01-vein-faces-tips-preview.review.json` and `task-620-02-vein-faces-tips-capture.review.json`): task-620 final frames pass the colour code and A1 (plain faces, top cluster, no white, no bloom, shard findable on the floor). The mint tip patch note of task-579 is gone with the near-body tips. Note left as is: a popping shard seen small and blurred can show its core as rounded lumps (it is the same low-poly prism as the other crystals).
- seen in game (task-620-02): `Saved/Captures/t620_02_capture`, `Saved/Captures/t620_02_shard`, sheet with the owner before frame `Saved/Scratch/task-620/t620_02_sheet.png` (temporary).
- shard without rock (task-622): preview `Saved/Scratch/task-622/preview-sheet.png` (owner go), captures `Saved/Captures/t622_02_vein`, `t622_02_vein0`, `t622_02_floorwall2`, then after the size change `t622_02_size` and `t622_02_pick` (sheet `Saved/Scratch/task-622/size2-sheet.png`, temporary). Critic: no rock, colours, vein unchanged and size pass; findability fail at camera arm 1500 (dark 12-15 px specks, no visible glow on the dark red floor; suggestion one step more core emissive or a faint floor glow), not applied: the owner kept the glow as is. The wall-top check was waived (owner "Mur abandonné"): a dug vein always ejects the shard to the floor.
- in game: [[sys-objectives-rare-ore]].

## Relations
- [[art-prompts]] — parent: prompt method and chains.
- [[task-579-rare-ore-dig-objective]] — the task that asked for these proposals.
- [[ore-blocks]] — Duskite, the ore the rare ore must not resemble.
- [[heal-ore]] — heal ore, the other ore to stay apart from.
- [[objective-variants]] — the rare ore veins secondary objective rules.
- [[sys-objectives-rare-ore]] — the built objective that shows these meshes.
- [[task-620-rare-ore-vein-faces-tips]] — the retouch: no face crystals, softer tips and shard core.
- [[task-622-rare-ore-shard-no-rock]] — the shard without rock and its smaller scale.
- [[bp-pickup-rare-ore-shard]] — the shard Blueprint and its scale.
