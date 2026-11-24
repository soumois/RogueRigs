---
id: task-593-03-riftstone-ore-and-rules
description: "Cpp: Riftstone deposits in levels, pickup into a run stock, credited to the slot at run end: 80 % lost run, x1.2 won run."
parent: task-593-meta-progression-save
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T15:31:44Z
- waiting_for: none
- result: OreTypes.csv row Riftstone (Ore cells, 5 single 2x2 deposits = 20 Riftstone on each of the 4 run layouts; new columns PickupClass and DepositMaterial) on the Duskite meshes with temporary amber MI_RiftstoneDeposit_Crystal_Temp, dropping BP_PickupRiftstone (child of BP_PickupOre, bRiftstone, MI_RiftstoneChunk_*_Temp). Pickup adds to the run stock (URROreBankSubsystem, URRRunFlowSubsystem::GetRiftstoneRunStock/OnRiftstoneChanged), not to Duskite. Run end: CreditRiftstoneAtRunEnd floor(0.8 x stock) on run-lost screen (Recap.RiftstoneKept) and pause Exit, floor(1.2 x stock) on run won (GetLastRiftstoneCredit), factors in URRRunSettings; quitting mid-run credits nothing; stock reset with the run. Commit c50b6dd9. Build OK; RogueRigs.Riftstone 2/2, Ore 5/5 (Duskite-only helper), Dig 20/20 (material check skips Riftstone visuals), Pickups 6/6, PickupPool 9/9, RareOre 2/2, PulseDesync 1/1, RunFlow 5/5, 3 run-end Integration tests pass.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
