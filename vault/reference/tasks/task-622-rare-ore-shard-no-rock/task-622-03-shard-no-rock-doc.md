---
id: task-622-03-shard-no-rock-doc
description: "Doc: rare ore art and system nodes updated to the shard without rock"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: done
---
# Rare ore shard: emerald crystals alone, no rock: doc

- goal: rare ore art and system nodes updated to the shard without rock
- agent: doc
- depends_on: task-622-02-shard-no-rock-capture
- inputs: art-prompts-rare-ore (vault/reference/gdd/art-audio/art-prompts-rare-ore.md), sys-objectives-rare-ore (vault/reference/tech/systems/world/sys-objectives/sys-objectives-rare-ore.md)
- expected_output: see done_when
- done_when: art-prompts-rare-ore describes the built shard (tris, slots, shard_rock removed or reassigned, captures, critic verdict) and sys-objectives-rare-ore points to the task-622 captures; the bp doc node of BP_PickupRareOreShard is updated only if that Blueprint changed; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-622
- usage: included in the executor run of task-622
- runs: 1
- milestone: M2
- started: 2026-12-02T20:19:19Z
- waiting_for: none
- result: art-prompts-rare-ore (shard line: 118 tris, 25x25x27 cm, slots body/tip/core, shard_rock removed, scale 0.92; task-622 captures and critic incl. the findability fail left by owner choice), sys-objectives-rare-ore (task-622 captures), bp-pickup-rare-ore-shard (scale 0.92, slots) updated; lint clean.

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
