---
id: task-603-03-icon-image
description: "Art: 2D icon of the grenade launcher: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-603-grenade-launcher
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade: art

- goal: 2D icon of the grenade launcher: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-603-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the grenade launcher in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 32403, cache read 63332, output 3440
- usage: turns 4, context start 9k peak 32k, resumes 0, 1 min, units 0.06 M, USD 0.24
- runs: 1
- milestone: M2
- started: 2026-11-26T13:39:28Z
- waiting_for: none
- result: commit 0817f037: 4 GPT Image 2 candidates requested (image-to-image, burst rifle icon as style reference), 1 refused by the provider (content policy, not retried), 3 delivered; style-guide pass c1-c3, pick c2 (review Art/Source/grenade-launcher-icon/20261126-143946.review.json); kept Art/Source/grenade-launcher-icon/20261126-143946-grenade-launcher-icon-2.png with prompt, keyed Art/UI/Icons/T_Icon_grenade_launcher.png 256x134 no spill; listed in placeholder-weapon-icons; c1, c3 in Saved/Scratch/task603.

## Relations
- [[task-603-grenade-launcher]] — parent global task.
