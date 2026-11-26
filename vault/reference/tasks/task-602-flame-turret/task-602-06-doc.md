---
id: task-602-06-doc
description: "Doc: Gdd node of the flame turret under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-602-flame-turret
kind: task
status: in-progress
---
# Flame turret: placed turret with a flamethrower: doc

- goal: Gdd node of the flame turret under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-602-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:27:06Z
- waiting_for: none
- result: open

## Relations
- [[task-602-flame-turret]] — parent global task.
