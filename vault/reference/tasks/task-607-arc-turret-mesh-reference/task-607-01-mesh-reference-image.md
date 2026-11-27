---
id: task-607-01-mesh-reference-image
description: "Art: Arc turret icon variant without electric arcs, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go"
parent: task-607-arc-turret-mesh-reference
kind: task
status: wait-answers
---
# Arc turret mesh reference image without electricity: art

- goal: Arc turret icon variant without electric arcs, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go
- agent: art
- depends_on: none
- inputs: arc-turret (vault/reference/gdd/weapons/arc-turret.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), Art/Source/arc-turret-icon/20261126-091506-arc-turret-icon-1.png, Art/Source/arc-turret-icon/prompts/01-arc-turret.txt
- expected_output: Kept: the picked image on magenta, its keyed transparent PNG and its prompt in `Art/Source/arc-turret-icon/mesh-reference/`, the critic review next to them; arc-turret `mesh_reference` line completed with the file names; nothing in `Art/UI/Icons/` or Content changed.
- done_when: GPT Image 2 image-to-image run with the source icon as image 1 and an edit instruction removing only the electric arcs (4 candidates requested; a provider refusal is never reworded: owner wait); style-guide critic checked A1 to A4 on each delivered candidate and picked one; the pick and its keyed PNG kept per A5, rejected ones in `Saved/Scratch/`; A6 holds; kept image shown to the owner as markdown links to absolute paths; owner go (a change request is an owner wait).
- editor_state: not needed (no import)
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T15:56:44Z
- waiting_for: owner go on Art/Source/arc-turret-icon/mesh-reference/20261127-165716-arc-turret-mesh-reference-1.png (and its -keyed.png)
- result: 4 candidates generated (all delivered, 24 credits), critic passed all four and picked c1; kept c1, its keyed PNG (0 pink spill), prompt, run log and review in Art/Source/arc-turret-icon/mesh-reference/, arc-turret mesh_reference line filled; rejects c2-c4 in Saved/Scratch/task-607/. Awaiting owner go; on go close task-607-01 with task-next.js and close the global; a change request is a new pass.

## Relations
- [[task-607-arc-turret-mesh-reference]] — parent global task.
