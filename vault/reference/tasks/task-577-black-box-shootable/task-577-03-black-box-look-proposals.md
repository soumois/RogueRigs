---
id: task-577-03-black-box-look-proposals
description: "Art: four black box look proposals, owner pick, turnaround sheet for his Meshy generation"
parent: task-577-black-box-shootable
kind: task
status: done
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
- model: opus
- tokens: input 16, cache write 59348, cache read 88974, output 10820
- usage: turns 7, context start 8k peak 31k, resumes 1 (message x1), 4 min, units 0.14 M, USD 0.53
- runs: 2
- milestone: M2
- started: 2026-11-21T16:44:14Z
- waiting_for: none
- result: Done. Four proposals (A pod, B walker, C sled, D station; critic: A pass, D pass flagged as turret-like, B fail violet slot, C fail crate-like core); owner pick A 2026-11-21 ('A pour la boîte'), others in Saved/Scratch/black-box/. Turnaround from A: first sheet failed the critic (middle view three-quarter), one correction gave the side profile (run 20261121-152550, Art/Source/black-box/20261121-152550-black-box-1.png); remaining small critic fails (lamp lens front and side, views slightly from above, struts taller) left to the owner, who generated his Meshy mesh from this sheet as it was (his go). Prompts in Art/Source/black-box/prompts/, node art-prompts-black-box. 36 credits. Budget ALERT carried (see global).

## Relations
- [[task-577-black-box-shootable]] — parent global task.
