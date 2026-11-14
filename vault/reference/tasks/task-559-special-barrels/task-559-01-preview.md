---
id: task-559-01-preview
description: "Art: Special barrel look mockup, owner go"
parent: task-559-special-barrels
kind: task
status: done
---
# Secondary objective type: special barrels to find and destroy: art

- goal: Special barrel look mockup, owner go
- agent: art
- depends_on: none
- inputs: barrel (vault/reference/gdd/terrain/barrel.md), barrel-asset (vault/reference/tech/pipelines/barrel-asset.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: One mockup labelled keep or temporary, shown to the owner; ends on the owner go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 12, cache write 49872, cache read 68027, output 7508
- usage: turns 6, context start 8k peak 29k, resumes 0, 1 min, units 0.11 M, USD 0.41
- runs: 1
- milestone: M2
- started: 2026-11-14T20:50:45Z
- waiting_for: none
- result: Mockup kept: Art/Source/special-barrel/20261114-215319-special-barrel-1.png (prompts 01, 02; 2 Kie runs, about 12 credits; first candidate temporary in Saved/Scratch/special-barrel). Critic: barrel pass after one correction (warning sign burst instead of a radiation trefoil); context fails left (camera angle A12, miner visor A6), same framing as the approved crate and black-box mockups. Owner go 2026-11-14: Go.

## Relations
- [[task-559-special-barrels]] — parent global task.
