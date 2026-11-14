---
id: task-557-04-hud-counter
description: "Bp: Secondary objective HUD counter and completion banner"
parent: task-557-armored-crates
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions: bp

- goal: Secondary objective HUD counter and completion banner
- agent: bp
- depends_on: task-557-03-objective-core
- inputs: umg-layout (vault/reference/tech/conventions/umg-layout.md)
- expected_output: see done_when
- done_when: Counter and banner visible in a -game run; widget doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 4, cache write 14512, cache read 7735, output 1810
- usage: turns 2, context start 8k peak 15k, resumes 0, 0 min, units 0.03 M, USD 0.11
- runs: 1
- milestone: M2
- started: 2026-11-14T17:40:42Z
- waiting_for: none
- result: WBP_SecondaryObjective (parent URRSecondaryObjectiveWidget) placed in WBP_HUD (z 7): counter ARMORED CRATES n/3 on a riveted T_HUD_AlertFrame plate top right, gold banner ARMORED CRATES COMPLETE  +3 LUCK under the alert bar for 4 s. Seen in -game 1920x1080 (Saved/Captures/t557_crate2: 0/3, 1/3, 2/3, 3/3 and banner); first try overflowed the plate (text 22/28 pt), fixed to 18/22 pt and larger plates. style-guide: both strings pass. Docs wbp-secondary-objective, wbp-hud, sys-objectives-secondary (draft, completed in the doc subtask).

## Relations
- [[task-557-armored-crates]] — parent global task.
