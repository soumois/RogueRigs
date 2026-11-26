---
id: task-599-03-icon-image
description: "Art: 2D icon of the carbine: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-599-carbine
kind: task
status: done
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: art

- goal: 2D icon of the carbine: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-599-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the carbine in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 25624, cache read 32337, output 2938
- usage: turns 3, context start 8k peak 26k, resumes 1 (message x1), 0 min, units 0.05 M, USD 0.19
- runs: 1
- milestone: M2
- started: 2026-11-26T08:53:03Z
- waiting_for: none
- result: GPT Image 2 image-to-image (burst rifle icon as style ref, side view), 4 requested: 2 refused by the provider content policy (not reworded), 2 delivered; style-guide passed both, pick c1 (review Art/Source/carbine-icon/20261126-095320.review.json). Kept Art/Source/carbine-icon/20261126-095320-carbine-icon-1.png + prompts/01-carbine.txt, keyed to Art/UI/Icons/T_Icon_carbine.png (256 x 84), listed in placeholder-weapon-icons; c2 in Saved/Scratch/task599-icon only. ALERT resumed x1: the style-guide hand-back arrived as a message turn, no extra work.

## Relations
- [[task-599-carbine]] — parent global task.
