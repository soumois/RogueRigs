---
id: task-563-02-doc
description: "Doc: update the sys/bp nodes that state the elite health"
parent: task-563-elite-health-half
kind: task
status: done
---
# Elites: health -50 %: doc

- goal: update the sys/bp nodes that state the elite health
- agent: doc
- depends_on: task-563-01-cpp-health
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: Every sys-* or bp-* node that states the elite health gives the new value; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-563
- usage: included in the executor run of task-563
- runs: 1
- milestone: M2
- started: 2026-11-20T11:29:21Z
- waiting_for: none
- result: sys-objectives-elite data line: MaxHealth 3000 for heavy and shooter, about 20 s at the 2026-11-13 level-2 DPS, was 6000 (40 s), link to task-563. No other sys/bp node of the elite (sys-enemies-heavy, -shooter, -shooter-elite, sys-cheats, sys-hud-events, bp-heavy, bp-shooter, wbp-elite-health-bar) states the value. Lint clean. Commit fd133279.

## Relations
- [[task-563-elite-health-half]] — parent global task.
