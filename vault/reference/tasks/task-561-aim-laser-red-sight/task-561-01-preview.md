---
id: task-561-01-preview
description: "Cpp: In-game preview: red, thinner, transparent aim laser with its end dot, one capture sheet compared with the current lime laser, owner go."
parent: task-561-aim-laser-red-sight
kind: task
status: wait-answers
---
# Aim laser becomes a thin red laser sight with an end dot: cpp

- goal: In-game preview: red, thinner, transparent aim laser with its end dot, one capture sheet compared with the current lime laser, owner go.
- agent: cpp
- depends_on: none
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), Art/Source/aim-indicator/owner-capture-green-unlimited-2026-11-06.webp
- expected_output: see done_when
- done_when: Built and seen in a -game capture sheet next to the before look: C1 red laser from the Muzzle, thinner and more transparent than before, static; C2 red dot on a robot; C3 red dot on a barrel; C4 red dot on a rock or wall; C5 no dot in open space; C6 a frame with burst rifle fire: green shots and impacts distinct from the red laser; C7 a frame with a Shooter targeting laser or enemy shot next to the aim laser, both told apart. Values tuned within the aim-indicator defaults, any value changed written back there as provisional. Ends with the owner go on the capture.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-18T07:02:49Z
- waiting_for: owner go on Saved/Captures/task561-sheet/sheet-full.png and sheet-zoom.png
- result: open

## Relations
- [[task-561-aim-laser-red-sight]] — parent global task.
