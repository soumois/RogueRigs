---
id: task-562-01-preview
description: "Bp: In-game preview: trail on the burst rifle bullets only, one capture sheet compared with the current shots, owner go."
parent: task-562-player-laser-shot-trail
kind: task
status: wait-answers
---
# Trail on the player laser shots (burst rifle, turrets): bp

- goal: In-game preview: trail on the burst rifle bullets only, one capture sheet compared with the current shots, owner go.
- agent: bp
- depends_on: none
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md), Art/Source/muzzle-flash/owner-ref-green-laser-muzzle-2026-11-05.webp
- expected_output: see done_when
- done_when: Seen in a -game capture sheet next to the before look: burst rifle bullets in flight with their green tapering trail, trail gone shortly after impact, impact burst and damage number readable; trail values written in color-code as provisional if changed. Ends with the owner go on the capture.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-18T07:20:33Z
- waiting_for: owner go on Saved/Scratch/task562/task562-preview-sheet.png and Saved/Scratch/task562/task562-preview-front.png
- result: open

## Relations
- [[task-562-player-laser-shot-trail]] — parent global task.
