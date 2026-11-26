---
id: task-604-03-icon-image
description: "Art: 2D icon of the orbit drones: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-604-orbit-drones
kind: task
status: done
---
# Orbit drones: 3 drones circling the miner and damaging robots: art

- goal: 2D icon of the orbit drones: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
- agent: art
- depends_on: task-604-02-placeholder-blueprint
- inputs: agent-art (vault/reference/agents/agent-art.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), art-prompts (vault/reference/gdd/art-audio/art-prompts.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One kept icon of the orbit drones in Art/Source/<asset>/ with its prompt, listed in a vault node; style-guide verdict pass on the chosen one; it reads as this weapon at HUD slot size and matches the look of the kept HUD art; rejected candidates in Saved/Scratch/ only.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 10, cache write 31369, cache read 90514, output 4568
- usage: turns 5, context start 9k peak 31k, resumes 0, 1 min, units 0.07 M, USD 0.27
- runs: 1
- milestone: M2
- started: 2026-11-26T14:01:51Z
- waiting_for: none
- result: GPT Image 2 image-to-image (burst rifle icon as style ref), prompt Art/Source/orbit-drones-icon/prompts/01-orbit-drones.txt, 4 requested, 4 delivered (no refusal). style-guide: pass c1-c4, best c2 (review Art/Source/orbit-drones-icon/20261126-150214.review.json); critic note: the flat 4:1 orbit makes the icon shorter in the slot than the 2:1 weapon icons (no rule broken). Kept c2 Art/Source/orbit-drones-icon/20261126-150214-orbit-drones-icon-2.png, keyed to Art/UI/Icons/T_Icon_orbit_drones.png (256 x 81, no pink spill); c1, c3, c4 in Saved/Scratch/orbit-drones-icon/ only. Listed in placeholder-weapon-icons. HUD-size reading checked in game in task-604-04/05.

## Relations
- [[task-604-orbit-drones]] — parent global task.
