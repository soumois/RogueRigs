---
id: task-600-03-icon-image
description: "Art: 2D icon of the homing SMG: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-600-homing-smg
kind: task
status: done
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: art

- goal: 2D icon of the homing SMG: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-600-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the homing SMG in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 27044, cache read 33909, output 2976
- usage: turns 3, context start 8k peak 27k, resumes 0, 0 min, units 0.05 M, USD 0.20
- runs: 1
- milestone: M2
- started: 2026-11-26T12:32:19Z
- waiting_for: none
- result: Kept Art/Source/homing-smg-icon/20261126-133237-homing-smg-icon-1.png (prompt prompts/01-homing-smg.txt, run log, review json), keyed Art/UI/Icons/T_Icon_homing_smg.png 256x139 no pink spill; GPT Image 2 i2i from the burst rifle icon, 4 requested, 1 refused by the provider (content policy, not retried), 3 delivered; style-guide: c1, c2, c3 pass, pick c1 (clearest lock-on sensor with 5 green lamps, outline stubbier than the rifle at 64 px); c2, c3 in Saved/Scratch only; listed in placeholder-weapon-icons. ALERT cause (from 02): a new weapon with its own targeting, homing movement and 4 tests plus 2 -game checks went over the standard budget.

## Relations
- [[task-600-homing-smg]] — parent global task.
