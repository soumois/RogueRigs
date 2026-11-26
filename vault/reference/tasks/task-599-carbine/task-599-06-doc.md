---
id: task-599-06-doc
description: "Doc: Gdd node of the carbine under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-599-carbine
kind: task
status: in-progress
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: doc

- goal: Gdd node of the carbine under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-599-05-capture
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
- started: 2026-11-26T09:09:53Z
- waiting_for: none
- result: open

## Relations
- [[task-599-carbine]] — parent global task.
