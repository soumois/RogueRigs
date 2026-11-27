---
id: task-608-01-mesh-reference-image
description: "Art: Flame turret icon variant without flame, fuel tank in barrel orange, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go"
parent: task-608-flame-turret-mesh-reference
kind: task
status: wait-answers
---
# Flame turret mesh reference image without flame, barrel-orange fuel tank: art

- goal: Flame turret icon variant without flame, fuel tank in barrel orange, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go
- agent: art
- depends_on: none
- inputs: flame-turret (vault/reference/gdd/weapons/flame-turret.md), barrel-asset (vault/reference/tech/pipelines/barrel-asset.md), color-code (vault/reference/gdd/art-audio/color-code.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), Art/Source/flame-turret-icon/20261126-142007-flame-turret-icon-1.png, Art/Source/flame-turret-icon/prompts/01-flame-turret.txt
- expected_output: Kept: the picked image on magenta, its keyed transparent PNG and its prompt in `Art/Source/flame-turret-icon/mesh-reference/`, the critic review next to them; the barrel colour value and where it was read written in the flame-turret `mesh_reference` line; nothing in `Art/UI/Icons/` or Content changed.
- done_when: Barrel body colour read from the in-game barrel material (or its validated source image if the material cannot be read) and recorded; GPT Image 2 image-to-image run with the source icon as image 1 and an edit instruction removing only the flame and recolouring only the fuel tank body to that colour (4 candidates requested; a provider refusal is never reworded: owner wait); style-guide critic checked A1 to A4 on each delivered candidate and picked one; the pick and its keyed PNG kept per A5, rejected ones in `Saved/Scratch/`; A6 holds; kept image shown to the owner as markdown links to absolute paths; owner go (a change request is an owner wait).
- editor_state: only if the barrel colour must be read from `MI_Barrel_body`; no asset is modified
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:08:40Z
- waiting_for: owner go on Art/Source/flame-turret-icon/mesh-reference/20261127-170936-flame-turret-mesh-reference-1.png
- result: Kept c1 of 4 image-to-image candidates (none refused; critic passed all four, picked c1); magenta PNG, keyed PNG (0 pink spill), prompt, run log and review in Art/Source/flame-turret-icon/mesh-reference/, flame-turret mesh_reference line lists them with barrel orange #FF6A00 read from MI_Barrel_body; rejects in Saved/Scratch/task-608/. Awaiting the owner go (a change request is a new owner wait); on go close with task-next.js and close the global.

## Relations
- [[task-608-flame-turret-mesh-reference]] — parent global task.
