---
id: task-593-08-riftstone-hud-and-end-lines
description: "Bp: Riftstone run stock on the HUD beside Duskite, and the kept or earned line on the run-lost and run-won screens."
parent: task-593-meta-progression-save
kind: task
status: in-progress
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: bp

- goal: Riftstone run stock on the HUD beside Duskite, and the kept or earned line on the run-lost and run-won screens.
- agent: bp
- depends_on: task-593-07-upgrades-screen
- inputs: ore-economy (vault/reference/gdd/run/ore-economy.md), death-screen (vault/reference/gdd/run/death-screen.md), umg-layout (vault/reference/tech/conventions/umg-layout.md)
- expected_output: see done_when
- done_when: The HUD shows the run stock live during a run; the run-lost recap shows "Riftstone kept: N (80 %)" and the run-won screen "Riftstone earned: N (+20 %)" with the credited N; doc nodes updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-24T16:16:30Z
- waiting_for: none
- result: open

## Relations
- [[task-593-meta-progression-save]] — parent global task.
