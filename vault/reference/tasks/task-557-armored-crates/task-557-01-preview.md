---
id: task-557-01-preview
description: "Art: Armored crate look mockup with the white beacon, owner go"
parent: task-557-armored-crates
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions: art

- goal: Armored crate look mockup with the white beacon, owner go
- agent: art
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: One mockup labelled keep or temporary, shown to the owner; ends on the owner go (wait-answers until then).
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 16, cache write 50893, cache read 112439, output 9191
- usage: turns 8, context start 7k peak 28k, resumes 0, 1 min, units 0.12 M, USD 0.46
- runs: 1
- milestone: M2
- started: 2026-11-14T17:15:46Z
- waiting_for: none
- result: Mockup kept: Art/Source/armored-crate/20261114-171825-armored-crate-1.png (prompts 01, 02; 2 Kie runs, about 12 credits). Critic: crate pass after one correction (beacon white, bands gunmetal); context fails left (camera angle, miner, barrel sign, floor hue). Owner go 2026-11-14: Go.

## Relations
- [[task-557-armored-crates]] — parent global task.
