---
id: task-560-04-cpp-dedup-world-ui
description: "Cpp: replace duplicated C++ in grid, objectives, pickups, pools, spawner, UI and tools with shared code"
parent: task-560-project-cleanup
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++: cpp

- goal: replace duplicated C++ in grid, objectives, pickups, pools, spawner, UI and tools with shared code
- agent: cpp
- depends_on: task-560-03-cpp-dedup-gameplay
- inputs: code-review-m1-systems (vault/reference/tech/conventions/code-review-m1/code-review-m1-systems.md), code-review-m1-plan (vault/reference/tech/conventions/code-review-m1/code-review-m1-plan.md), code-review-m1-deferred (vault/reference/tech/conventions/code-review-m1/code-review-m1-deferred.md), systems-world-index (vault/reference/tech/systems/world/systems-world-index.md), systems-ui-index (vault/reference/tech/systems/ui/systems-ui-index.md), systems-tools-index (vault/reference/tech/systems/tools/systems-tools-index.md), ui-shared-pieces (vault/reference/tech/ui-shared-pieces.md), cpp-standard (vault/reference/tech/conventions/cpp-standard.md)
- expected_output: see done_when
- done_when: Same criteria as cpp-dedup-gameplay for these systems (lookups, cell searches, CSV loading, widgets helpers included); builds; all automation tests pass; the result lists each merge.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-560
- usage: included in the executor run of task-560
- runs: 1
- milestone: M2
- started: 2026-11-15T06:08:42Z
- waiting_for: none
- result: Commit 45f69520. Merges: (1) input mode switches copied in ARRPlayerController (run-lost, pause menu, restore), URRRunFlowSubsystem::EnterEndPause, URRRunLostSubsystem::PauseForScreen, URRLevelUpComponent (enter/exit), URRRunTransitionSubsystem, ARRMainMenuPlayerController (2) -> new Player/RRInputModes (ShowUICursor, SetUIOnly, PauseWithUICursor, RestoreGameInput, IsCursorShownByDefault); (2) grid and miner lookup loops in RRPacingBotSubsystem, RRVisualCheckCommands FindGrid, URRHUDWidget minimap, URRSecondaryObjectiveSubsystem -> RRWorld::FindArenaGrid / FindMiner; (3) three identical FindGrid in the crate, black box and special barrel debug commands -> RRCheats::FindCheatGrid; (4) URRRunTransitionSubsystem FinishLoading and ClearTransition hold release -> ReleaseGameplayHold; level start tails of map travel and same-world starts -> LogLiveEffectsAtLevelStart and CompleteLevelStart; (5) Niagara release-or-destroy copied in ARRBonusChest and URRNiagaraPoolSubsystem -> URRNiagaraPoolSubsystem::ReleaseOrDestroyEffect; (6) XP cube init lambda x2 in URRPickupSubsystem -> RRPickupInit::XPCube; (7) spread placement loop of armored crates, black boxes, special barrels -> Grid/RRGridItemPlacement.h PlaceSpread (same seeded order, same spacing passes), run level lookup x2 -> ARRArenaGrid::GetObjectiveRunLevel; (8) stress wrap offset x2 -> RRStress::WrapPassOffset; (9) tests: weapon stop-fire loop x44 in 38 files -> RRTestHarness::StopMinerWeapons, player-controller possess x9 -> PossessWithPlayerController (one test message now 'player controller spawned'). Dead code found on the way: URRIntermissionWidget legacy shop binding (GetShop, HandleShopChanged, OnShopRefreshed, NativeConstruct; WBP_Intermission uses none). Kept: ARRArmoredCrate/ARRBlackBox display actors (same constructor and Open, about 25 lines; a shared reflected base moves the Open BlueprintNativeEvent used by BP_ArmoredCrate/BP_BlackBox, kept on doubt), FRRLayoutGenerator CarveDisc/StampRock loops (port of Tools/layout_gen, parity with the JS reference), black box Goto/Reach command heads (7 lines), run flow vs shuttle debug logs. Checks: non-unity and unity editor builds, game build, full suite 314/315 (pre-existing LightHalo failure only). Budget overrun continues (cause in 02/03).

## Relations
- [[task-560-project-cleanup]] — parent global task.
