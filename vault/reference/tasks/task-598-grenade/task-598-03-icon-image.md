---
id: task-598-03-icon-image
description: "Art: 2D icon of the grenade: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node."
parent: task-598-grenade
kind: task
status: wait-answers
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T08:42:09Z
- waiting_for: owner decision on the grenade icon: the image provider (Kie.ai GPT Image 2) refused all 4 candidates of the grenade prompt for OpenAI content policy; the executor did not reword the subject to get around the filter. Options: owner approves a reworded prompt (e.g. a stylised sci-fi throwable charge), another image route, or keep the name fallback for now
- result: Subtasks 01 and 02 done (code 8aa2db53, Blueprints d8ed5d29, in-game check Saved/Captures/Grenade02b). Icon run 20261126-094226 failed 4/4 on content policy (prompt and log in Saved/Scratch/task-598/, nothing kept in Art/Source). Remaining: icon (03), import and mapping in WBP_Weapons/text (04), capture C1-C4 (05), docs (06). Budget ALERT at 02: 81 turns, 1.92 M units over standard (two new classes with tests, Blueprint script, two captures).

## Relations
- [[task-598-grenade]] — parent global task.
