---
id: task-593-08-riftstone-hud-and-end-lines
description: "Bp: Riftstone run stock on the HUD beside Duskite, and the kept or earned line on the run-lost and run-won screens."
parent: task-593-meta-progression-save
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T16:16:30Z
- waiting_for: none
- result: HUD: RiftstoneIcon + RiftstoneText right of the Duskite plate (WBP_OreCounter), written by URRHUDWidget::HandleRiftstoneChanged; run-lost: RiftstoneKeptText 'Riftstone kept: N (80 %)' set in URRRunLostWidget::ShowRunLost; run won: EndRiftstoneText 'Riftstone earned: N (+20 %)' in WBP_AlertObjectives set by URRHUDWidget::ShowEndScreen. Checked -game 1920x1080: HUD 0 then 4 after breaking a Riftstone deposit, run-lost 'Riftstone kept: 3 (80 %)' and slot credited 3 (T593_Hud2), run won stock 10 -> 'Riftstone earned: 12 (+20 %)' and slot +12 (T593_RunWon). Docs wbp-ore-counter, wbp-run-lost, wbp-alert-objectives updated. Budget overrun: see 04.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
