---
id: task-560-02-cpp-dead-code
description: "Cpp: remove dead C++ across Source/RogueRigs (unused classes, functions, members, includes, files; Variant_TwinStick per Q3)"
parent: task-560-project-cleanup
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++: cpp

- goal: remove dead C++ across Source/RogueRigs (unused classes, functions, members, includes, files; Variant_TwinStick per Q3)
- agent: cpp
- depends_on: task-560-01-capture-before
- inputs: code-review-m1-hooks (vault/reference/tech/conventions/code-review-m1/code-review-m1-hooks.md), code-review-m1 (vault/reference/tech/conventions/code-review-m1/code-review-m1.md), cpp-standard (vault/reference/tech/conventions/cpp-standard.md), cpp-bp-split (vault/reference/tech/conventions/cpp-bp-split.md), sys-automation-tests (vault/reference/tech/systems/tools/sys-automation-tests.md)
- expected_output: see done_when
- done_when: Every removed symbol had no caller in C++, no reference in Blueprints (reflected-name check of code-review-m1), config or tools; removed reflected classes or properties used by an asset get a CoreRedirect or the asset is fixed; editor and game targets build; all automation tests pass; the result lists what was removed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-560
- usage: included in the executor run of task-560
- runs: 1
- milestone: M2
- started: 2026-11-15T05:27:36Z
- waiting_for: none
- result: Commit e09ecfa4. Method: token scan of every header declaration (no C++ caller, no definition use), names checked in Content/RogueRigs .uasset name tables, Config, Tools; write-only members found after; include candidates verified by a non-unity build (-DisableUnity), the 28 still needed restored. Removed: Variant_TwinStick C++ (24 files, Q3) with Content/Variant_TwinStick and its external actors/objects (no reference outside the folder), Build.cs TwinStick include paths and StateTree modules; URRGameplayAbility (D2); ARRMiner::GuaranteedWeaponClasses (D3, always empty, its test accessor and 3 test checks); about 95 unused getters/setters (aim indicator, audio, camera shake, pacing/stress results, drone, spawner, shield chaser, shooter, wave director IsConsoleExpected, explosion FX, flow field SetGoalActor + bExplicitGoal, enemy movement SetPathProvider + OverrideProvider, health set SetDeathEnabled + bDeathEnabled, grid getters, menu, crate, chest, console, run flow, secondary objective, pickup, gen test, miner, player controller, elite shell, shop, run subsystem SetLayoutProvider, run transition, run log, settings, telegraph, subtitles, button hover, HUD GetWeaponSlot(s)/MakeWeaponSlot/GetTurretRechargeProgress/CanRerollUpgrade, icon library GetUpgradeCardIcon/GetLockedSlotIcon/GetWeaponIconByClass, intermission, minimap, options, run lost, secondary objective widget, auto fire, blob shadow, light mask); write-only members LaserOrigin, LoopFade, bBonusChestTriggered, bBannerShown; ARRArenaGrid OreMaterial/HealOreMaterial (set by BP_ArenaGrid, read nowhere; the BP drops them on resave); 3 unused test accessors, 1 unused test variable; 24 unused includes. Kept on doubt: FRRWaveDirectorConfig::MakeLastLevel (owner 2026-10-07 frozen last-level profile, unused), URRMinerAnimInstance::MaxPlayRate (owner Q4 2026-10-30 rule, off for now), RRChaser RunClipId/RunClipFrames/RunClipDuration (document the baked texture), URRLayoutGenCommandlet (command-line tool). Checks: editor and game targets build; non-unity build clean; full suite RogueRigs 314/315 pass, RogueRigs.Cheats.LightHalo fails on 'one halo light on the miner' 2 vs 1: pre-existing (BP_Miner FloorWallLight point light, task-445/473), not touched.

## Relations
- [[task-560-project-cleanup]] — parent global task.
