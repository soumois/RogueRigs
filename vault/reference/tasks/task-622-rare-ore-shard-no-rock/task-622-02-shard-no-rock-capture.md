---
id: task-622-02-shard-no-rock-capture
description: "Capture: game captures of rare ore shards on the floor and on a wall top after the change, compared with the owner before frame"
parent: task-622-rare-ore-shard-no-rock
kind: task
status: in-progress
---
# Rare ore shard: emerald crystals alone, no rock: capture

- goal: game captures of rare ore shards on the floor and on a wall top after the change, compared with the owner before frame
- agent: capture
- depends_on: task-622-01-shard-no-rock-preview
- inputs: agent-capture (vault/reference/agents/agent-capture.md), sys-objectives-rare-ore (vault/reference/tech/systems/world/sys-objectives/sys-objectives-rare-ore.md)
- expected_output: see done_when
- done_when: C1 a shard on the red floor shows emerald crystals only, no lilac or violet rock, and is findable at game zoom; C2 a shard on top of a rock wall cell reads apart from the violet rock and the vein crystals, resting without floating or sinking; C3 no white, light mint or bloom on the shard tips or core; C4 a rare ore vein next to it looks as in the task-620 captures (unchanged); sheet with the owner before frame.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T19:37:24Z
- waiting_for: none
- result: open

## Relations
- [[task-622-rare-ore-shard-no-rock]] — parent global task.
