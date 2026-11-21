---
id: task-578-01-special-barrel-look-proposals
description: "Art: four non-barrel explosive object proposals, owner pick, turnaround for his Meshy generation"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
---
# Special barrel: new explosive object mesh, rules unchanged: art

- goal: four non-barrel explosive object proposals, owner pick, turnaround for his Meshy generation
- agent: art
- depends_on: none
- inputs: art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), art-prompts-console (vault/reference/gdd/art-audio/art-prompts-console.md), color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md), barrel (vault/reference/gdd/terrain/barrel.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: Four proposals of an orange explosive object whose silhouette is clearly not a cylinder barrel, readable from the top-down camera, were shown to the owner and he picked one; a front/side/back turnaround of his pick is saved as keep in Art/Source/special-barrel/ and its prompts recorded in an art-prompts node; rejected variants go to Saved/Scratch/. Ends on the owner go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 16, cache write 58877, cache read 109539, output 11718
- usage: turns 7, context start 8k peak 38k, resumes 1 (message x1), 3 min, units 0.14 M, USD 0.55
- runs: 3
- milestone: M2
- started: 2026-11-21T16:19:38Z
- waiting_for: none
- result: Four non-barrel proposals (A gas cluster, B fuel cell, C cell pack, D sphere tank; critic: A B C pass, D fail A1 twice, kept with the fail stated); owner picked C 2026-11-21 ('C pour le baril'); C kept, others to Saved/Scratch/special-barrel/; turnaround Art/Source/special-barrel/20261121-152344-special-barrel-1.png (critic fail A17, views inconsistent; the correction was refused by the provider content filter and not reworded); owner go: he used it as it was for Meshy. Prompts 03-09 and node art-prompts-special-barrel. 8 Kie runs, 2 refused.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
