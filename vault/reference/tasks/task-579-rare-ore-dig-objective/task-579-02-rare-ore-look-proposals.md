---
id: task-579-02-rare-ore-look-proposals
description: "Art: four rare vein and shard look proposals, owner pick, turnaround sheets for his Meshy generation"
parent: task-579-rare-ore-dig-objective
kind: task
status: done
---
# New secondary objective: rare ore veins dug and picked up: art

- goal: four rare vein and shard look proposals, owner pick, turnaround sheets for his Meshy generation
- agent: art
- depends_on: task-579-01-rare-ore-objective-logic
- inputs: art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), art-prompts-rock (vault/reference/gdd/art-audio/art-prompts-rock.md), rock-look-reference (vault/reference/gdd/art-audio/rock-look-reference.md), color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), heal-ore (vault/reference/gdd/terrain/heal-ore.md)
- expected_output: see done_when
- done_when: Four proposals of a rare vein in a rock wall with its shard, each with a main colour not yet used in color-code and clearly different from Duskite ore and heal ore, were shown to the owner and he picked one; front/side/back turnarounds of the vein and the shard are saved as keep in Art/Source/rare-ore/ and the prompts recorded in an art-prompts node; rejected variants go to Saved/Scratch/; the chosen colour is written in color-code. Ends on the owner go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 22, cache write 82122, cache read 134907, output 16398
- usage: turns 10, context start 9k peak 38k, resumes 1 (message x1), 5 min, units 0.20 M, USD 0.77
- runs: 1
- milestone: M2
- started: 2026-11-21T14:23:41Z
- waiting_for: none
- result: Owner pick 2026-11-21: C emerald seam (green kept knowing the critic fail on the Shooter and player shot green family, a deviation he chose; ore set into the rock and readable from above). A, A2, B, D moved to Saved/Scratch/rare-ore/. Colour written in color-code. Turnarounds: shard pass after one correction; vein fail A17 minor twice (stray emerald patch at the lower-left of the side view; front and back clean, usable alone in Meshy), owner decides. Prompts 06-09 and node art-prompts-rare-ore. Closed 2026-12-02 by the planner: the owner dropped Meshy ("il va falloir que tu crées le mesh toi-même"), so no turnaround go is needed; the pick C and the turnarounds stay the look reference of task-579-03, and the side-view A17 flaw is moot.

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
