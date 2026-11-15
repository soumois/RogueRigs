---
id: task-560-project-cleanup
description: "Global task: Project-wide cleanup: remove unused resources, merge duplicated resources, remove dead C++ and replace duplicated C++ with shared code, gameplay and look unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++

- request: Owner (verbatim): "Ok, il faudrait faire une revision du projet, voir les ressources devenues inutiles, voir les ressources dupliquées et les mettre en commune. Au niveau du refactoring du code, profite en pour vérifier qu'il n'y ait plus du code inutile, qu'il n'y ait pas de code dupliqué inutilement ( si c'est le cas, il faut utiliser du code commun )." Relay words: "gros Révision du projet : repérer les ressources (assets, contenus Unreal, Art/Source) devenues inutiles et les ressources dupliquées à mutualiser ; refactoring du code C++ (Source/RogueRigs/) pour supprimer le code mort et le code dupliqué en le remplaçant par du code commun." Relay scope: resources in Content/, Art/Source/ and other asset folders (unused ones removed, duplicates merged into shared ones with references and redirectors fixed); C++ in Source/RogueRigs/ (dead code removed, duplicated code merged into shared code); Blueprint changes update their bp-* nodes. Relay constraint: the unrelated working-tree changes present at planning (CLAUDE.md, one external actor of L_ArenaM1, vault/scripts/usage-snapshot.json modified; HOW_TO_PLAY.md untracked) are not touched or committed by this task. Owner answer 2026-11-15 (relayed by the main session, verbatim): "et c'est ok pour les questions" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5 accepted.
- goal: The project holds no resource and no C++ that nothing uses, and no duplicated resource or duplicated code that could be shared; the game builds, plays and looks the same as before.
- acceptance: A1 Every Content/ asset removed had no referencer (Unreal reference viewer or asset registry, C++ hard paths, config .ini, data tables, tools scripts) at removal time; no redirector is left in Content/ after a fix-up. A2 Each merged group of duplicated assets (materials, textures, meshes, Niagara, widgets) keeps one shared asset (or one parent material with instances) and every former user points at it. A3 Art/Source and other asset folders: a file is removed only when no vault node and no game asset references it, per the decision of Q2; every file left is either listed in a vault node or reported. A4 C++: unused classes, functions, members, includes and files are removed; code duplicated in two or more places is replaced by one shared function, component or base class; test hooks, cheats and stress tooling stay (Q4). A5 The project builds (Development Editor and Development game), every automation test passes (only expectations broken by a requested change are updated), L_ArenaM1 and every map in use open and run without missing-reference or load warnings added by the task. A6 Gameplay and look unchanged: a -game run of the arena before and after shows the same miner, robots, weapons, terrain, objectives and HUD (capture sheet, per Q5). A7 Vault: every sys-*, bp-*, pipeline and asset node naming a removed or merged item is updated, the code-review-m1 items fixed by this task are marked done, and the task result lists what was removed, what was merged and what was kept on doubt.
- gdd_check: Nodes read: root, _navigation, agent-planner, orchestration-protocol, orchestrator-lessons, task-spec, tasks-to-do-index (no task in progress), verification-levels, tech-index (descend), code-review-m1 (index only: lists dead code in code-review-m1-hooks, duplication findings F1-F12, ranked plan R1-R7 and deferred R8-R16; read to see whether a code-cleanup reference already exists). No gdd node touched: the request changes no game rule, entity or look, so no GDD conflict and no open value needed. Scope: project hygiene, inside the current milestone work. Point split: the relay asked one global for both points (resources and code), kept as one global with separate subtasks. No code, test or asset read. Decisions: see questions Q1-Q5 and their defaults.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-15, "et c'est ok pour les questions")
- milestone: M2
- next_step: none
- started: 2026-11-15T05:25:08Z
- waiting_for: none
- executor_tokens: input 654, cache write 618359, cache read 111260635, output 216756
- executor_usage: runs 1, turns 327, context start 16k peak 618k, resumes 0, 82 min, units 12.98 M, USD 29.68
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done 2026-11-15. Removed C++: Variant_TwinStick template (24 files) and its content, URRGameplayAbility, ARRMiner::GuaranteedWeaponClasses, about 95 unused getters/setters (SetGoalActor, SetPathProvider, SetDeathEnabled, SetLayoutProvider, HUD pull getters, icon helpers and others), write-only members, ARRArenaGrid OreMaterial/HealOreMaterial, the legacy intermission shop binding, 24 unused includes (02 e09ecfa4). Merged C++: weapon shot checks (CanFireShot, MakeShotDamageSpec), URRGE_InstantDamage base for the three damage effects, RRInputModes (9 copies), RRWorld lookups (4 loops), RRCheats::FindCheatGrid (3), run transition ReleaseGameplayHold/CompleteLevelStart/LogLiveEffectsAtLevelStart, ReleaseOrDestroyEffect, RRPickupInit::XPCube, RRGridItemPlacement::PlaceSpread and GetObjectiveRunLevel, RRStress::WrapPassOffset, test harness SpawnRobot/Health/StopMinerWeapons (44 copies)/PossessWithPlayerController (03 9dd8ecf9, 04 45f69520). Resources: 215 unused Content packages deleted (Mannequin and LevelPrototyping template content, old chaser v1 meshes and materials, GreyBox materials, unused UI textures, FX), material instances merged MI_ConsoleLampOther into MI_ConsoleLampAntenna and MI_HealChunk_Bright into MI_HealCrystal_Bright, 12 duplicate Art files removed (de88f848, 956348b7, ccf75024); no redirector. Kept on doubt: 30 Content assets that vault nodes keep as revert targets (BP_ShieldChaser v1 and its materials, old robot meshes and animation textures, floor plates, nebula), 13 duplicate Art files named by gdd nodes, FRRWaveDirectorConfig::MakeLastLevel, MaxPlayRate, RRChaser clip constants, miner anim variants V1-V3, ARRArmoredCrate/ARRBlackBox shared base (BP Open event), ARREnemy/ARRMiner combat base (R10). Checks: editor and game builds, non-unity build, full suite 314/315 after each code and asset step (RogueRigs.Cheats.LightHalo fails before and after: BP_Miner FloorWallLight, task-445/473, not fixed); maps load with 0 map-check errors; before/after -game sheet unchanged (Saved/Captures/t560_after/compare_sheet.png). Docs: 604570c2; gdd nodes with stale names left for the owner (art-prompts-*-mockup, color-code). Budget: executor run far over the standard budget (about 330 turns, 13 M units): a project-wide sweep of about 105k lines of C++ and 788 packages, two non-unity builds, six full test suites, two corrections of the asset deletion.

## Questions
Decided 2026-11-15 (owner "et c'est ok pour les questions"): every default below is accepted; values provisional, owner 2026-11-15.
- Q1 Validation avant suppression : faut-il que tu valides la liste avant toute suppression d'asset ? Default: pas de validation intermédiaire ; l'exécuteur supprime seul ce qui n'a aucune référence (Unreal, C++, .ini, scripts, vault) et garde tout cas douteux, listé dans le rapport final pour ta décision.
- Q2 Art/Source (images, prompts, .blend, FBX sources) : que faire des sources ? Default: on garde les sources « keep » des assets encore en jeu et des assets dont un nœud du vault documente l'historique ; on supprime seulement les fichiers qu'aucun nœud du vault ni aucun asset ne référence ; les doublons exacts (même contenu) sont fusionnés en un seul fichier avec les références du vault mises à jour.
- Q3 Le code du template Unreal Variant_TwinStick (environ 1 900 lignes dans Source/RogueRigs/) : le supprimer s'il n'est plus utilisé par aucune map, Blueprint ni config ? Default: oui, supprimé s'il n'a aucune référence.
- Q4 Code de test, cheats (RRCheats) et outils de stress : ce n'est pas du code mort même si le jeu normal ne l'appelle pas. Default: on les garde ; on retire seulement leurs parties devenues inutiles (tests de systèmes supprimés, commandes cheat sans effet) et on factorise leurs doublons.
- Q5 Vérification visuelle : une capture -game de l'arène avant le nettoyage et une après, comparées sur une planche, pour prouver que rien de visible n'a changé. Default: oui, une seule planche avant/après (pas de bot run ni de session de captures en plus).

## Subtasks
1. task-560-01-capture-before (vault/reference/tasks/task-560-project-cleanup/task-560-01-capture-before.md) — capture: reference -game capture of L_ArenaM1 before any change
2. task-560-02-cpp-dead-code (vault/reference/tasks/task-560-project-cleanup/task-560-02-cpp-dead-code.md) — cpp: remove dead C++ across Source/RogueRigs (unused classes, functions, members, includes, files; Variant_TwinStick per Q3)
3. task-560-03-cpp-dedup-gameplay (vault/reference/tasks/task-560-project-cleanup/task-560-03-cpp-dedup-gameplay.md) — cpp: replace duplicated C++ in player, weapons, projectiles, combat and enemies with shared code
4. task-560-04-cpp-dedup-world-ui (vault/reference/tasks/task-560-project-cleanup/task-560-04-cpp-dedup-world-ui.md) — cpp: replace duplicated C++ in grid, objectives, pickups, pools, spawner, UI and tools with shared code
5. task-560-05-resources-audit (vault/reference/tasks/task-560-project-cleanup/task-560-05-resources-audit.md) — bp: inventory of unused and duplicated resources in Content/, Art/Source/ and other asset folders, after the code cleanup
6. task-560-06-resources-cleanup (vault/reference/tasks/task-560-project-cleanup/task-560-06-resources-cleanup.md) — bp: delete the unused resources and merge the duplicate groups of the inventory
7. task-560-07-capture-after (vault/reference/tasks/task-560-project-cleanup/task-560-07-capture-after.md) — capture: after -game capture of L_ArenaM1 compared with capture-before on one sheet
8. task-560-08-doc (vault/reference/tasks/task-560-project-cleanup/task-560-08-doc.md) — doc: update the vault for every removed or merged item

## Relations
- [[tasks-done-index]] — parent index.
- [[task-560-01-capture-before]] — step 1, capture.
- [[task-560-02-cpp-dead-code]] — step 2, cpp.
- [[task-560-03-cpp-dedup-gameplay]] — step 3, cpp.
- [[task-560-04-cpp-dedup-world-ui]] — step 4, cpp.
- [[task-560-05-resources-audit]] — step 5, bp.
- [[task-560-06-resources-cleanup]] — step 6, bp.
- [[task-560-07-capture-after]] — step 7, capture.
- [[task-560-08-doc]] — step 8, doc.
