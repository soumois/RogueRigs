---
id: task-556-04-doc
description: "Doc: Document the elite shooter attack"
parent: task-556-elite-shooter
kind: task
status: done
---
# Elite shooter: ground shots with a zone to leave, lobbed without line of sight: doc

- goal: Document the elite shooter attack
- agent: doc
- depends_on: task-556-03-capture
- inputs: sys-enemy-ai (vault/reference/tech/systems/enemies/sys-enemy-ai.md)
- expected_output: see done_when
- done_when: The sys and bp nodes touched describe the ground shot as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-556
- usage: included in the executor run of task-556
- runs: 1
- milestone: M2
- started: 2026-11-14T16:13:20Z
- waiting_for: none
- result: Commit 5d3d9a5f. New sys-enemies-shooter-elite (ground shot rule, shell, impact, tunables, tests, gotchas); sys-enemies child added; sys-enemies-shooter, sys-objectives-elite (shooter kind, rr.Elite.Kind), sys-cheats (rr.Elite.Kind, rr.Elite.Place), sys-enemy-ai (sight chooses straight or lobbed) updated; bp-elite-shell and bp-shooter written in subtask 02. Lint clean.

## Relations
- [[task-556-elite-shooter]] — parent global task.
