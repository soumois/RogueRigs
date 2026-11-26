---
id: task-602-03-icon-image
description: "Art: 2D icon of the flame turret: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-602-flame-turret
kind: task
status: done
---
# Flame turret: placed turret with a flamethrower: art

- goal: 2D icon of the flame turret: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-602-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the flame turret in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 10, cache write 36314, cache read 97183, output 3632
- usage: turns 5, context start 9k peak 36k, resumes 1 (message x1), 1 min, units 0.07 M, USD 0.27
- runs: 1
- milestone: M2
- started: 2026-11-26T13:19:51Z
- waiting_for: none
- result: GPT Image 2 image-to-image (style ref: turret launcher icon), 4 requested, 4 delivered, none refused. style-guide: c1-c3 pass, c4 fail A4 (slab base, not the tripod); pick c1 (owner away). Kept Art/Source/flame-turret-icon/20261126-142007-flame-turret-icon-1.png + prompt + run log + review; keyed Art/UI/Icons/T_Icon_flame_turret.png 256x166, no pink spill; listed in placeholder-weapon-icons; c2-c4 in Saved/Scratch/flame-turret-icon only. ALERT resumed x1: the style-guide hand-back arrived as a message, no extra executor work.

## Relations
- [[task-602-flame-turret]] — parent global task.
