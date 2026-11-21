---
id: art-prompts-rare-ore
description: "Rare ore vein and shard look proposals (sapphire spikes, sapphire seam, frost geode, emerald seam, amber nuggets): prompt files, runs, critic verdicts, owner pick, turnaround."
parent: art-prompts
kind: note
---
# Rare ore — vein and shard look proposals

Owner request (2026-11-20, [[task-579-rare-ore-dig-objective]]): rare ore veins dug by the drone in walls along paths, each popping one shard the miner picks up; main colour one not yet used in [[color-code]], clearly apart from Duskite and heal ore; the owner picks one proposal and generates the vein and shard meshes in Meshy himself. Choice: open (waiting for the owner pick).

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
- Labels: the five proposal images and their run logs are temporary until the owner pick; the picked image and its turnarounds become keep, the others move to `Saved/Scratch/rare-ore/`. Prompt files stay as the record.

## Turnaround
open: front, side and back of the vein and of the shard on plain white (A17), made from the picked proposal for the owner's Meshy generation; the chosen colour is then written in [[color-code]].

## Relations
- [[art-prompts]] — parent: prompt method and chains.
- [[task-579-rare-ore-dig-objective]] — the task that asked for these proposals.
- [[ore-blocks]] — Duskite, the ore the rare ore must not resemble.
- [[heal-ore]] — heal ore, the other ore to stay apart from.
- [[objective-variants]] — the rare ore veins secondary objective rules.
