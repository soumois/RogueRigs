---
id: task-577-03-black-box-look-proposals
description: "Art: four black box look proposals, owner pick, turnaround sheet for his Meshy generation"
parent: task-577-black-box-shootable
kind: task
status: wait-answers
---
# Black box destroyed by shots, readable damage, more space, new look: art

- goal: four black box look proposals, owner pick, turnaround sheet for his Meshy generation
- agent: art
- depends_on: task-577-02-black-box-free-space
- inputs: art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), art-prompts-console (vault/reference/gdd/art-audio/art-prompts-console.md), color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: Four proposals of a 2 × 2 Rig black box wreck (Rigs side palette, readable from the top-down camera, does not read as the armored crate) were shown to the owner and he picked one; a front/side/back turnaround of his pick is saved as keep in Art/Source/black-box/ and its prompts recorded in an art-prompts node; rejected variants go to Saved/Scratch/. Ends on the owner go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T02:28:39Z
- waiting_for: owner pick among four black box look proposals A pod, B walker, C sled, D station (sheet Saved/Scratch/black-box/proposals-sheet.png; images Art/Source/black-box/20261121-032923, -033027, -033130, -033234 -black-box-1.png, untracked until the pick: the pick is kept, the others go to Saved/Scratch/black-box/). Critic: A pass, D pass but may read as a turret or gun from the top, B fail (data slot violet, not magenta), C fail (dark strapped core dominates the top view and reads as the armored crate); a picked B or C gets that one correction before the turnaround. Then the owner generates the Meshy mesh from the turnaround and drops it in Art/Source/black-box/.
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
