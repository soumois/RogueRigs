---
id: task-598-03-icon-image
description: "Art: 2D icon of the grenade: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-598-grenade
kind: task
status: done
---
# Grenade: click-thrown grenade exploding in a radius: art

- goal: 2D icon of the grenade: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-598-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the grenade in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 27087, cache read 56477, output 3158
- usage: turns 4, context start 8k peak 27k, resumes 0, 1 min, units 0.06 M, USD 0.21
- runs: 1
- milestone: M2
- started: 2026-11-27T13:53:35Z
- waiting_for: none
- result: Owner-supplied grenade icon (Kie GPT Image 2 refused 4/4 by content policy; owner generated it outside from prompts/01-grenade.txt): kept in Art/Source/grenade-icon/ (webp + PNG + prompt + review), critic pass (owner-grenade-icon.review.json; notes warmer cream plates, flatter shading, no rule broken), keyed to Art/UI/Icons/T_Icon_grenade.png (236 x 256, ring hole keyed, no pink spill), listed in placeholder-weapon-icons.

## Relations
- [[task-598-grenade]] — parent global task.
