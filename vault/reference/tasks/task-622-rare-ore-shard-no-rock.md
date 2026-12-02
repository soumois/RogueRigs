---
id: task-622-rare-ore-shard-no-rock
description: "Global task: the pickable rare ore shard loses its lilac rock nub, becoming emerald crystals alone; colours, vein and gameplay unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Rare ore shard: emerald crystals alone, no rock

- request: Owner words 2026-12-02 (relayed by the main session, family visuel, after task-579-rare-ore-dig-objective and task-620-rare-ore-vein-faces-tips were done), with an in-game capture of the shard on the floor: C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\bc506188-a710-413f-a47a-5d5b5ae350c4\images\3.png (temp file; copy it to Saved/Scratch/task-622/ as the before frame if still present), verbatim: "C'est quoi ce truc mauve ( violet )". The main session explained it is the rock block of the shard (BP_PickupRareOreShard, mesh SM_RareOreShard_01) and offered (a) remove the rock, (b) darken it. Owner answer, verbatim: "Retirer la roche". Main-session reading, adopted: the shard becomes a small group of emerald crystals alone, no rock; same colour rule already approved (deep emerald body, tips nearly identical to the body, core one step lighter, never white or light mint, current materials kept); readable on the red floor; low-poly with visible facets; no Meshy; the vein unchanged. No design question left: the owner decided, so this answer confirms the plan; the preview stays an owner go.
- goal: The rare ore shard the miner picks up is a small cluster of deep emerald crystals with no rock part, still findable on the floor and on a wall top.
- acceptance: A1 seen from the game camera, the shard shows no lilac, violet or grey rock part: only emerald crystals with their slightly lighter core; A2 colours unchanged from task-620: deep emerald body, tips barely apart from the body, core one step lighter with a low glow, nothing white or light mint, no bloom halo, current shard materials kept; A3 low-poly with visible flat facets, coherent with the vein and the Duskite chunk, built by the Blender script (no Meshy, no image-to-3D), about the size of a Duskite chunk, resting on its base without floating or sinking; A4 readable and findable on the red floor and on top of a rock wall cell; A5 vein mesh and materials unchanged; gameplay unchanged: dig, shard pop, pickup on contact, RARE ORE count; A6 the owner gave his go at the preview; A7 the capture shows C1..C4.
- gdd_check: Read color-code, objective-variants, art-prompts-rare-ore, and task-620-rare-ore-vein-faces-tips (named by the request). Conflict resolved by owner decision "Retirer la roche": color-code, objective-variants and art-prompts-rare-ore described the shard as a rock nub with crystals; edited 2026-12-02 (color-code row, objective-variants shard line, art-prompts-rare-ore SM_RareOreShard_01 line marked for rewrite by the doc subtask). Also corrected in objective-variants two stale texts against decisions already recorded in color-code: "pale mint glowing core" (now lighter emerald, never white or mint, task-620 Q3) and the white beacon on rare ore veins (removed, owner 2026-12-02). No open value. Size: no new value; default kept about the size of a Duskite chunk as written. Rules versus rendering: gameplay unchanged. Milestone M2 as task-579. No code or asset read.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-12-02, "Retirer la roche": the owner decided, no question left; preview go still required)
- milestone: M2
- next_step: none
- started: 2026-12-02T20:14:54Z
- waiting_for: none
- executor_tokens: input 200, cache write 339066, cache read 7907022, output 48919
- executor_usage: runs 2, turns 96, context start 17k peak 145k, resumes 1, 135 min, units 1.46 M, USD 4.26
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Shard rebuilt as emerald crystals alone (no rock, 118 tris), owner go at preview; Blueprint scale 1.53 -> 0.92 (owner 'taille reduite'), about a Duskite chunk on screen; pickup and RARE ORE count unchanged; vein unchanged; docs updated. A4 wall top waived (owner 'Mur abandonne'). Critic findability fail at camera arm 1500 (dark small specks, no visible glow) left as is: owner kept the glow; reported. Budget ALERT: 96 turns / 1.46 M units over the standard 90 turns, cause: owner wait and resume after 622-02 (C2 and size questions) plus 8 capture launches for the debug-shard magnet.

## Subtasks
1. task-622-01-shard-no-rock-preview (vault/reference/tasks/task-622-rare-ore-shard-no-rock/task-622-01-shard-no-rock-preview.md) — 3d: shard mesh rebuilt as emerald crystals alone, reimported, one in-game preview capture of the shard on the floor, owner go
2. task-622-02-shard-no-rock-capture (vault/reference/tasks/task-622-rare-ore-shard-no-rock/task-622-02-shard-no-rock-capture.md) — capture: game captures of rare ore shards on the floor and on a wall top after the change, compared with the owner before frame
3. task-622-03-shard-no-rock-doc (vault/reference/tasks/task-622-rare-ore-shard-no-rock/task-622-03-shard-no-rock-doc.md) — doc: rare ore art and system nodes updated to the shard without rock

## Relations
- [[tasks-done-index]] — parent index.
- [[task-622-01-shard-no-rock-preview]] — step 1, 3d.
- [[task-622-02-shard-no-rock-capture]] — step 2, capture.
- [[task-622-03-shard-no-rock-doc]] — step 3, doc.
