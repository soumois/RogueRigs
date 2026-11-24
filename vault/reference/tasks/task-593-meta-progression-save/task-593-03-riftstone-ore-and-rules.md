---
id: task-593-03-riftstone-ore-and-rules
description: "Cpp: Riftstone deposits in levels, pickup into a run stock, credited to the slot at run end: 80 % lost run, x1.2 won run."
parent: task-593-meta-progression-save
kind: task
status: in-progress
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: cpp

- goal: Riftstone in runs: its deposits in generated levels, pickup into a run stock, credit to the slot at run end with 80 % on a loss and x1.2 on a win.
- agent: cpp
- depends_on: task-593-02-meta-upgrades-core
- inputs: ore-economy (vault/reference/gdd/run/ore-economy.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), run-structure (vault/reference/gdd/run/run-structure.md), death-screen (vault/reference/gdd/run/death-screen.md), extraction (vault/reference/gdd/run/extraction.md)
- expected_output: see done_when
- done_when: Generated levels hold Riftstone deposits (about 20 per layout, own OreTypes row), mined and picked up like Duskite with a temporary colour; the run stock is exposed for the HUD; run lost (death, missed shuttle, pause Exit) credits floor(0.8 x stock), run won floor(1.2 x stock), quitting mid-run nothing; Duskite behaviour unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-24T15:31:44Z
- waiting_for: none
- result: open

## Relations
- [[task-593-meta-progression-save]] — parent global task.
