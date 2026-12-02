---
id: task-622-03-shard-no-rock-doc
description: "Doc: rare ore art and system nodes updated to the shard without rock"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T20:19:19Z
- waiting_for: none
- result: open

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
