---
id: task-564-01-preview
description: "Bp: colour candidates on both elites in game, one capture, owner go"
parent: task-564-elite-own-colours
kind: task
status: done
---
# Elites: own main colour each: bp

- goal: colour candidates on both elites in game, one capture, owner go
- agent: bp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md)
- expected_output: capture sent to the owner, his choice recorded in request
- done_when: One capture shows each candidate colour on each elite in the arena at game camera, next to the regular shooter and heavy; ends with the owner go naming one colour per elite.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 25169, cache read 30002, output 4112
- usage: turns 3, context start 8k peak 25k, resumes 0, 1 min, units 0.06 M, USD 0.21
- runs: 2
- milestone: M2
- started: 2026-11-20T11:48:53Z
- waiting_for: none
- result: Preview Saved/Captures/t564_01_preview2/ep_01.png (BP_EliteColourPreview, EliteTint recolour in M_RobotMeshy, commit 6b55a190); critic: 0/6 pass (heavy elite eye amber, red/orange/gunmetal reservations), reported. Owner go 2026-11-20: H2 bordeaux heavy, S1 copper shooter, shooter a bit bigger; heavy eyes left as they are.

## Relations
- [[task-564-elite-own-colours]] — parent global task.
