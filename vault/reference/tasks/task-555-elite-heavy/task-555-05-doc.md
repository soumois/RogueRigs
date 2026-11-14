---
id: task-555-05-doc
description: "Doc: Document the elite system"
parent: task-555-elite-heavy
kind: task
status: done
---
# Elite heavy as the mandatory objective of levels 2 and 4: doc

- goal: Document the elite system
- agent: doc
- depends_on: task-555-04-capture
- inputs: sys-objectives-console-chest (vault/reference/tech/systems/world/sys-objectives/sys-objectives-console-chest.md)
- expected_output: see done_when
- done_when: The sys and bp nodes touched describe the elite as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-555
- usage: included in the executor run of task-555
- runs: 1
- milestone: M2
- started: 2026-11-14T15:39:57Z
- waiting_for: none
- result: Done (5c6fb59b). New sys-objectives-elite (elite levels, trigger 0.8, off-screen spawn outside the spawner, MakeElite, pause, locator, health events, open chest with the Elite source, data and gotchas). Updated sys-objectives (hub line and child), sys-objectives-console-chest (OpenAsReward, RewardSource), sys-upgrades (Elite source, EliteWeight), sys-hud-events (URREliteHealthBarWidget, new enum values), sys-enemies-heavy (MakeElite, OnEliteApplied), sys-run-log-writer (elite event), sys-cheats (rr.Elite.*). The bp nodes (wbp-elite-health-bar, wbp-hud, wbp-alert-objectives, wbp-minimap-locator, bp-heavy, bp-robot-meshy-material) were written in subtasks 02 to 04. Lint clean. Budget overrun: see subtask 01.

## Relations
- [[task-555-elite-heavy]] — parent global task.
