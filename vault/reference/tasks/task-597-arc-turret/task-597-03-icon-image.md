---
id: task-597-03-icon-image
description: "Art: 2D icon of the arc turret: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-597-arc-turret
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look: art

- goal: 2D icon of the arc turret: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-597-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the arc turret in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 26372, cache read 54994, output 4670
- usage: turns 4, context start 8k peak 26k, resumes 1 (message x1), 1 min, units 0.06 M, USD 0.24
- runs: 1
- milestone: M2
- started: 2026-11-26T08:14:35Z
- waiting_for: none
- result: b39c2e2c: 4 GPT Image 2 candidates (image-to-image, turret launcher icon as style reference, prompt Art/Source/arc-turret-icon/prompts/01-arc-turret.txt); style-guide: c1 pass, c2-c4 fail A4 (tall pillar, no low wide tripod); kept c1 (executor pick, owner away), keyed to Art/UI/Icons/T_Icon_arc_turret.png 235x256 (no pink spill), listed in placeholder-weapon-icons; rejected in Saved/Scratch/arc-turret-icon. Critic notes: front view while the kept icons are side views; arcs may thin at slot size (checked in game in 04). Budget ALERT carried from 02 (cause there).

## Relations
- [[task-597-arc-turret]] — parent global task.
