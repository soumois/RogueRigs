---
id: task-560-08-doc
description: "Doc: update the vault for every removed or merged item"
parent: task-560-project-cleanup
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++: doc

- goal: update the vault for every removed or merged item
- agent: doc
- depends_on: task-560-07-capture-after
- inputs: agent-doc (vault/reference/agents/agent-doc.md), code-review-m1 (vault/reference/tech/conventions/code-review-m1/code-review-m1.md), code-review-m1-plan (vault/reference/tech/conventions/code-review-m1/code-review-m1-plan.md), code-review-m1-deferred (vault/reference/tech/conventions/code-review-m1/code-review-m1-deferred.md), code-review-m1-hooks (vault/reference/tech/conventions/code-review-m1/code-review-m1-hooks.md), systems-index (vault/reference/tech/systems/systems-index.md), blueprints-index (vault/reference/tech/blueprints/blueprints-index.md), pipelines-index (vault/reference/tech/pipelines/pipelines-index.md), sys-automation-tests (vault/reference/tech/systems/tools/sys-automation-tests.md)
- expected_output: see done_when
- done_when: Every sys-*, bp-*, pipeline and asset node that named a removed or merged class, Blueprint, asset or file is updated; new shared classes are documented in the sys node of their system; code-review-m1 items fixed here are marked done with the task id; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-560
- usage: included in the executor run of task-560
- runs: 1
- milestone: M2
- started: 2026-11-15T06:40:13Z
- waiting_for: none
- result: Commit 604570c2 (vault), with two corrections of 06 found while documenting: 956348b7 restores 30 Content assets that bp and pipeline nodes keep as revert targets (BP_ShieldChaser v1 and its MI_ShieldChaser_*, M_ShieldChaser_Anim, SM_ShieldChaser_Meshy_Anim, T_ShieldChaserAnim, MI_RobotEye_ShieldChaser(Plain), MI_GB_ShieldShell; SM_Heavy/Kamikaze/Shooter_Meshy; T_HeavyAnim, T_HeavyAnimSlam, T_ShooterAnim, T_ChaserV2Anim, T_ChaserV2AnimRunV1, SM/T_ShieldChaserV2 *Anim and *AnimV1Clips; M_FloorPlates, MI_FloorPlates, T_Floor_Plates_D/N, MI_GB_Floor; MI_Space_Nebula), all 30 load headless; ccf75024 restores 13 duplicate Art files that gdd nodes name (burst rifle, drone, turret, console Meshy downloads; HUD prompt 05), since the doc subtask may not edit gdd nodes. Final deletions: 215 Content packages, 12 Art files. Updated nodes: sys-aim-indicator, sys-auto-fire, sys-drone, sys-drone-parts, sys-explosions, sys-weapons, gas-engine-facts, sys-damage, sys-gas-core, sys-level-up, sys-player, sys-player-classes, sys-upgrades, sys-cheats, sys-enemies-shield-chaser, sys-enemies-shooter, sys-enemies-shooter-elite, sys-enemy-ai, sys-spawner, sys-spawner-pool-prewarm, sys-hud, sys-hud-health-bar, sys-main-menu, sys-screen-entrance, sys-subtitles, sys-flow-field, sys-flow-field-updates, sys-gen-test-mode, sys-grid-api, sys-grid-barrels, sys-objectives, sys-objectives-console-chest, sys-objectives-run-flow, sys-objectives-secondary, sys-pickups, sys-actor-pool, sys-run, sys-run-layout, sys-run-lost, sys-run-shop, sys-run-transition, sys-run-log-writer, sys-automation-tests (pre-existing LightHalo failure recorded), sys-tests-classes; bp-miner, bp-arena-grid, bp-chaser, bp-heavy, bp-kamikaze, bp-shooter, bp-robot-eye-material, bp-robot-readability, bp-drone, bp-turret, bp-projectile, bp-extraction-shuttle, bp-objective-console (lamp merge), bp-bonus-chest, bp-pickup-heal (heal chunk merge), bp-pickup-ore, bp-pickup-xp, bp-pickup-sparkle (deleted Blueprint, history), bp-heal-ring, bp-extractor-rotor-wash, bp-shot-impact-spark, blueprints-fx-index, wbp-health-status, wbp-intermission, wbp-options, wbp-shop-screen, wbp-upgrade-choice, wbp-weapons, wbp-xp-status, hud-refactor-audit(-core), ui-shared-pieces; build-toolchain, chaser-meshy-pipeline, miner-mixamo-clips; code-review-m1 (D1, D2, D3 done, H4 partly), code-review-m1-deferred (R14, R15 done). Not edited (gdd, outside the executor's rights), stale mentions left for the owner: art-prompts-hud-unified-mockup, art-prompts-level-end-screen-mockup, art-prompts-options-screen-mockup, art-prompts-pause-menu-mockup, art-prompts-shop-screen-mockup (deleted unused T_HUD_*, T_LevelEnd_Divider*, T_Shop_Panel), color-code (MI_PickupXPBig, deleted unused). Task nodes left as history. Lint clean.

## Relations
- [[task-560-project-cleanup]] — parent global task.
