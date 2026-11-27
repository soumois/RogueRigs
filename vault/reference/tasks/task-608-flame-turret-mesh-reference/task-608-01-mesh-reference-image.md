---
id: task-608-01-mesh-reference-image
description: "Art: Flame turret icon variant without flame, fuel tank in barrel orange, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go"
parent: task-608-flame-turret-mesh-reference
kind: task
status: done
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
- model: opus
- tokens: input 8, cache write 34730, cache read 66186, output 3367
- usage: turns 4, context start 8k peak 35k, resumes 0, 1 min, units 0.07 M, USD 0.25
- runs: 1
- milestone: M2
- started: 2026-11-27T16:26:18Z
- waiting_for: none
- result: Owner go 2026-11-27 (implied: he built his Meshy mesh from this image and asked only for the top to pivot like the turret). Kept c1 of 4 image-to-image candidates (none refused; critic passed all four, picked c1): magenta PNG, keyed PNG (0 pink spill), prompt, run log and review in Art/Source/flame-turret-icon/mesh-reference/; flame-turret mesh_reference lists them with barrel orange #FF6A00 read read-only from MI_Barrel_body (linear 1.0/0.1441/0.0); rejects in Saved/Scratch/task-608/; Art/UI/Icons and Content untouched.

## Relations
- [[task-608-flame-turret-mesh-reference]] — parent global task.
