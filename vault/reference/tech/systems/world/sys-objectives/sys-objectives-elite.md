---
id: sys-objectives-elite
description: "Elite robot objective as built: elite levels, trigger at 0.8, off-screen spawn, MakeElite stats, pause, locator, health events, open chest. Open to change elites."
parent: sys-objectives
kind: doc
---
# Objectives — elite robot

- responsibility: the mandatory objective of elite levels (task-555): an existing robot reinforced, killed instead of hacking a console; shared with the shooter elite of [[task-556-elite-shooter]].
- main_classes: `URRRunFlowSubsystem` (`Objectives/RRRunFlowSubsystem.*`), config `FRRRunFlowConfig` and `FRREliteKind` (`RRRunFlowConfig.h`; the config constructor lives in `RRRunFlowSubsystem.cpp` because it names `ARRHeavy`), `ARREnemy::MakeElite` (`Enemies/RREnemy.*`, [[sys-enemies-heavy]] for the heavy part), `ARRBonusChest::OpenAsReward` ([[sys-objectives-console-chest]]), panel `URREliteHealthBarWidget` (`UI/RREliteHealthBarWidget.*`, [[wbp-elite-health-bar]]), debug `Debug/RREliteDebugCommands.cpp`.
- flow: `IsEliteLevel` = cheat `rr.Elite.Force` when >= 0 (1 always, 0 never), else `EliteKinds` not empty and the run level (`URRRunSubsystem::GetLevelIndex`, 0 outside a run: console) in `EliteLevels`. `GetMandatoryAlertThreshold` = `EliteAlertThreshold` on an elite objective, else `ConsoleAlertThreshold`; the choice is latched (`bObjectiveIsElite`) when the bar reaches it (`IsEliteObjective`). Then the alert is clamped there and paused (`bConsoleTriggered` / `bConsoleDone` now mean "mandatory objective"), one kind is drawn (`RandomStream`), its class resolved to the spawner's Blueprint (`ARREnemySpawner::ResolveRobotClass`: BP_Heavy), spawned on a random `GetSpawnCandidates` cell (off screen; no spawner = the console ring), outside the spawner: no pool, not in the class caps (at most 3 heavies), never recycled, overtime health not applied. `MakeElite(MaxHealth, VisualScale, AttackRangeScale, KnockbackResistance)`. Retried every tick until a cell exists (state `Arriving`).
- while alive (`Alive`): `TickElite` broadcasts `OnEliteHealthChanged(Health, MaxHealth)` on change and moves the locator target `ERRLocatorTarget::Elite` (re-sent past 10 uu); alert-bar event `ERRAlertBarEventType::Elite` at the threshold replaces the console one.
- death (`Killed`): dead or destroyed elite = objective done, the bar resumes; `DropEliteChest` spawns `EliteChestClass` (None = `BonusChestClass`) on the nearest cell within 12 whose footprint is reachable floor (else the death cell, warning), `InitializeConsole`, then `OpenAsReward(ERRUpgradeSource::Elite)`: opening sequence and the chest reward (5 Duskite, 3 big XP chips, a 3-card choice from `UpgradeRarities.csv` column `EliteWeight`, [[sys-upgrades]]). `OnEliteChanged(nullptr, Name)` hides the bar. `SkipToExtraction` destroys a living elite without reward. `ResetForNextLevel` destroys elite and chest.
- entry_points: `IsEliteLevel`, `IsEliteObjective`, `GetMandatoryAlertThreshold`, `GetElite`, `GetEliteState` (`ERREliteState` None, Arriving, Alive, Killed), `GetEliteDisplayName`, `GetEliteHealth`, `GetEliteChest`; delegates `OnEliteChanged(Elite, DisplayName)`, `OnEliteHealthChanged(Health, MaxHealth)`; cheats `SkipToElite`, `SetEliteHealthFraction`.
- data: `FRRRunFlowConfig` on the game mode: `EliteLevels` {2, 4}, `EliteAlertThreshold` 0.8, `EliteChestClass` None, `EliteKinds` = heavy: `EnemyClass` ARRHeavy, `DisplayName` ELITE HEAVY, `MaxHealth` 3000, `VisualScale` 1.5, `AttackRangeScale` 1.5, `KnockbackResistance` 1; shooter (task-556): ARRShooter, ELITE SHOOTER, 3000, `VisualScale` 1.75 (was 1.5; owner 2026-11-20, provisional, [[task-564-elite-own-colours]]), `AttackRangeScale` 1 (firing range unchanged, its zone has its own radius, [[sys-enemies-shooter-elite]]), 1 (provisional, owner 2026-11-14). The kind is drawn with `RandomStream` unless the cheat `rr.Elite.Kind` (-1 random, 0 heavy, 1 shooter) forces it. Health: about 20 s at the owner's level-2 weapon damage of Saved/RunLogs/20261113-112823.json (35280 in 234.6 s = 150 per second); was 6000 (40 s), halved for both kinds by the owner 2026-11-20, provisional ([[task-563-elite-health-half]]).
- depends_on: [[sys-objectives-run-flow]], [[sys-enemies]], [[sys-hud-events]], [[sys-run-log]] (event `elite` killed / not_killed).
- implements: [[objective-variants]] (elite), [[level-flow]] (alternation).
- gotchas: the auto-aim prefers near robots, so a far elite at low health can live several seconds. Its body overlaps rock edges since only the look grows. Test `RogueRigs.RunFlow.EliteObjective`. Debug: `rr.Elite.Force`, `rr.Elite.Skip`, `rr.Elite.Health <fraction>` ([[sys-cheats]]).

## Relations
- [[sys-objectives]] — parent hub.
- [[sys-objectives-run-flow]] — the alert bar and pause it reuses.
- [[sys-objectives-console-chest]] — the chest it drops open.
- [[sys-enemies-heavy]] — the heavy as an elite.
- [[sys-enemies-shooter-elite]] — the shooter as an elite: its ground shot.
- [[wbp-elite-health-bar]] — the top health bar.
- [[objective-variants]] — the design it implements.
- [[task-555-elite-heavy]] — the task that built it.
- [[task-564-elite-own-colours]] — own main colours and the 1.75 shooter scale.
