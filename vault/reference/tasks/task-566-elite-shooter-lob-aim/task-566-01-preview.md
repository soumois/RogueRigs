---
id: task-566-01-preview
description: "Bp: one in-game slice of the dotted arc on one elite shot, one capture, owner go"
parent: task-566-elite-shooter-lob-aim
kind: task
status: wait-answers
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T12:23:36Z
- waiting_for: owner go on Saved/Captures/t566_01_preview.png (style-guide: colour-code fail, static dotted red reads like the miner aim laser, esp. foreshortened top shot)
- result: open

## Relations
- [[task-566-elite-shooter-lob-aim]] — parent global task.
