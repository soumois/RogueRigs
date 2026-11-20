---
id: task-566-01-preview
description: "Bp: one in-game slice of the dotted arc on one elite shot, one capture, owner go"
parent: task-566-elite-shooter-lob-aim
kind: task
status: done
---
# Elite shooter: dotted arc aim toward the circle centre: bp

- goal: one in-game slice of the dotted arc on one elite shot, one capture, owner go
- agent: bp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: One capture at game camera shows the dotted arc from the elite shooter to the centre of its danger circle; ends with the owner go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 31057, cache read 34595, output 5553
- usage: turns 3, context start 8k peak 31k, resumes 0, 1 min, units 0.07 M, USD 0.27
- runs: 1
- milestone: M2
- started: 2026-11-20T12:23:36Z
- waiting_for: none
- result: Commit c59f0320. AimArc instanced red dots (MI_GB_Laser, engine Sphere, 16 uu every 60 uu) along the shell path from the cannon to the circle centre, shown with the circle, gone at impact. Preview Saved/Captures/t566_01_preview.png (side shot curves; top-of-screen shot foreshortened to a straight dotted line). style-guide: colour-code fail (static dotted red reads like the miner aim laser) -> owner 2026-11-20 'Points qui avancent': go with dots marching from cannon to impact (~one step per 0.25 s); path kept along the trajectory; end dots more readable.

## Relations
- [[task-566-elite-shooter-lob-aim]] — parent global task.
