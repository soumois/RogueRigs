---
id: task-601-03-icon-image
description: "Art: 2D icon of the flamethrower: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-601-flamethrower
kind: task
status: done
---
# Flamethrower: short continuous cone toward the aim: art

- goal: 2D icon of the flamethrower: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-601-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the flamethrower in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 29047, cache read 59502, output 3191
- usage: turns 4, context start 8k peak 29k, resumes 1 (message x1), 1 min, units 0.06 M, USD 0.22
- runs: 1
- milestone: M2
- started: 2026-11-26T13:00:13Z
- waiting_for: none
- result: Flamethrower icon: GPT Image 2 image-to-image (burst rifle icon as style ref), 4 requested, 2 refused by the provider content policy (no reworded retry), 2 delivered; style-guide pass c1 and c2, pick c1 (review Art/Source/flamethrower-icon/20261126-140034.review.json; orange pilot flame noted as an allowed detail). Kept Art/Source/flamethrower-icon/ (prompt, run log, c1), keyed Art/UI/Icons/T_Icon_flamethrower.png 256x106 no pink spill, listed in placeholder-weapon-icons; c2 in Saved/Scratch only. Slot-size read checked in game at 04/05. ALERT causes: the resume is the style-guide critic hand-back message, not an owner turn; the executor run passed the standard budget (1.52 M units at 61 turns) because the global holds C++ with a reusable cone helper and look component, 5 new tests, a material built headless, one flame colour correction and two -game captures.

## Relations
- [[task-601-flamethrower]] — parent global task.
