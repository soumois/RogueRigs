---
id: task-555-elite-heavy
description: "Global task: An elite reinforced robot, starting with the heavy, replaces the console on levels 2 and 4: alert pause, top health bar, open-chest reward."
parent: tasks-done-index
kind: task
status: done
---
# Elite heavy as the mandatory objective of levels 2 and 4

- request: Owner framing (DRGS comparison, lead 4, verbatim): "Le 4 pourrait être un autre objective que le piratage ou en supplément, que proposes tu pour que ça ne soit pas trop compliqué à implémenter". Owner answer 2026-11-14 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5, Q6, Q7, Q8, Q9 accepted.
Main session proposal shown to him: "Je propose un heavy d'élite qui réutilise presque tout l'existant : - L'ennemi : le heavy actuel, agrandi (×1,5), teinté, avec beaucoup plus de PV. Il garde son IA et son télégraphe de frappe au sol. - Le déclenchement : au dernier palier de la barre d'alerte, comme un objectif obligatoire. La barre se met en pause, comme pour la console. - La récompense : à sa mort, il laisse tomber le coffre bonus déjà ouvert, avec un tirage violet minimum. - Ce qui est neuf : une barre de vie en haut de l'écran, un multiplicateur de taille et de PV, et le déclencheur. Je le mettrais en alternance avec le piratage (par exemple console aux niveaux 1 et 3, élite aux niveaux 2 et 4) plutôt qu'en supplément : un niveau doit durer 3 à 4 minutes, et cumuler les deux l'allongerait. Un point à trancher : le GDD dit aujourd'hui que « le heavy n'est pas un boss ». Une élite n'est pas le boss, mais il faudra l'écrire comme telle."
Owner answer (verbatim): "Piste 4 :
Tu peux aussi faire le tireur, juste il viserait au sol et on verrait une zone au sol qu'on aurait x temps pour sortir de la zone. S'il n' a pas de ligne de vue, il pourrait trier en cloche"
Owner, 2026-11-14 (verbatim): "Tu peux déjà poser les questions pour les pistes 4 et 5" — execution after task-552 to task-554.
DRGS reference (relay): the elite came when the level bar was full, health bar at the top of the screen, 33 s then 48 s of focused fire, death gave a loot crate of 3 epic cards.
- goal: On levels 2 and 4 the mandatory objective is to kill an elite robot (here the heavy) that arrives late in the level, pauses the alert bar and drops a high-rarity reward; the elite system is shared with task-556.
- acceptance: A1 Levels 1 and 3 keep the console; levels 2 and 4 have no console and an elite instead, drawn between the elite kinds available (only the heavy until task-556). A2 At 80 % of the alert bar the elite arrives off screen like the console; the bar stays paused until it dies; a letter E on the alert bar and the edge locator arrow point to it; extraction follows as after a console. A3 Elite heavy: 1.5 x on screen, collision radius unchanged so it passes every 3-cell corridor, slam radius 1.5 x, damage unchanged, immune to knockback, eyes and stripes glowing steadily, no new colour; it does not count in the at-most-3 heavies. A4 Its health is set for about 40 s of focused fire at the owner's level-2 damage per second of the run of 2026-11-13 (computed from Saved/RunLogs, the figure and its source written in the result). A5 A red health bar at the top centre, in the riveted HUD frame, named ELITE HEAVY, follows its health and goes when it dies; checked at the 4 resolutions of umg-layout. A6 On death it drops the bonus chest already open: 5 Duskite, 3 big XP chips and a 3-card choice purple or yellow only (75 / 25 before luck). A7 Build and existing tests pass, only expectations broken by the change updated.
- gdd_check: Read level-flow, objective-console, objective-variants, objective-bonus-chest, enemy-heavy, enemy-shooter, milestones, wishlist. Conflicts: level-flow and objective-console require at least one console per level (alternation replaces it, Q2); enemy-heavy says the heavy is not a boss (elite written as not the boss, Q8); enemy-heavy caps the collision radius at 80 uu for the 3-cell corridors (elite scaled on screen only, Q4). Open: elite kinds, trigger, stats, health, reward, health bar: defaults Q1 to Q7. Scope: milestones end with M3 (submission 2026-11-09): post-submission work, Q9. The owner's 'aussi fait le tireur' is read as a second elite kind, planned as task-556 (Q1). Owner word: no captures asked; captures kept because the HUD and robots change on screen (orchestrator-lessons 2026-10-16). No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-14T15:00:45Z
- waiting_for: none
- executor_tokens: input 408, cache write 565370, cache read 72971915, output 158136
- executor_usage: runs 1, turns 204, context start 17k peak 578k, resumes 0, 41 min, units 8.79 M, USD 20.59
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: Done. Levels 2 and 4 (EliteLevels) have no console; at 0.8 of the alert bar an elite heavy arrives off screen, the bar pauses until it dies, letter E on the bar, locator arrow and a red ELITE HEAVY bar at the top centre follow it; at its death the bonus chest drops already open (5 Duskite, 3 big XP chips, 3 cards purple or yellow, new UpgradeRarities.csv column EliteWeight 75/25 before luck). Elite heavy: body x1.5 on screen, root capsule unchanged, slam radius x1.5 (542 uu), damage unchanged, immune to knockback, eyes and yellow stripes lit steadily (new M_RobotMeshy StripeGlow parameter, 8 on the elite), not counted in the 3-heavy cap. Health 6000 = about 40 s at the owner's level-2 weapon damage of Saved/RunLogs/20261113-112823.json (35280 in 234.6 s = 150 per second). Seen in -game on level 2 reached by New Run: Saved/Captures/t555_04_level2*/ and the four resolutions in Saved/Captures/t555_02_bar/top.png. Tests: RunFlow (new EliteObjective), Upgrades, LevelUp, Heavy, Console, Extraction, HUD, Cheats pass except RogueRigs.Cheats.LightHalo, failing the same way alone, unrelated to this change. A1 for levels 1 and 3 rests on the config and the unchanged console path; level 1 was not replayed to the console. Budget: executor run far over the standard budget (about 204 turns, 8.8 M units against 90 turns, 1.5 M): a new system across the run flow, enemy, chest, upgrades and HUD code (large reads), three Blueprints and a material through MCP (one stray duplicate graph in ShowAlertIcons found and worked around), and five level-2 capture launches lost to level-up screens and a far low-health elite.

## Questions
Decided 2026-11-14 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Élites : le tireur en plus du heavy, pas à la place ; à chaque niveau d'élite, l'un des deux est tiré au hasard. Le tireur d'élite est la tâche 556. Défaut : les deux.
- Q2 Place dans le niveau : en alternance avec la console (console aux niveaux 1 et 3, élite aux niveaux 2 et 4), pas en supplément, pour garder un niveau à 3-4 min. Défaut : alternance.
- Q3 Déclenchement : l'élite arrive quand la barre d'alerte atteint 80 %, hors de l'écran comme la console ; la barre reste en pause jusqu'à sa mort ; lettre E sur la barre d'alerte et flèche au bord de l'écran quand il est hors écran. Défaut : oui.
- Q4 Heavy d'élite : agrandi ×1,5 à l'écran mais collision inchangée (il passe toujours les couloirs de 3 cases), rayon de frappe ×1,5, dégâts inchangés, insensible au recul ; mêmes couleurs, yeux et bandes allumés en continu (pas de nouvelle couleur) ; il ne compte pas dans la limite de 3 heavies. Défaut : oui.
- Q5 PV : réglés pour environ 40 s de tir concentré (DRGS : 33 et 48 s) avec les dégâts par seconde de ta partie du 13/11 au niveau 2, calculés depuis le journal de partie, sans bot. Défaut : oui.
- Q6 Récompense : à sa mort il lâche le coffre bonus déjà ouvert : 5 Duskite, 3 grosses puces d'XP et 3 cartes violettes ou jaunes seulement (75/25 avant la chance). Défaut : oui.
- Q7 Barre de vie : en haut au centre, rouge, dans le même cadre riveté que le HUD, avec le nom ELITE HEAVY (ou ELITE SHOOTER) ; vérifiée aux 4 résolutions. Défaut : oui.
- Q8 GDD : « le heavy n'est pas un boss » reste vrai ; l'élite est une version renforcée d'un robot existant, le boss reste repoussé. Défaut : écrit ainsi.
- Q9 Hors jalons : le M3 était le rendu du 9/11 ; ces tâches sont du travail après rendu, comme 552 à 554. Défaut : on continue.

## Subtasks
1. task-555-01-elite-core (vault/reference/tasks/task-555-elite-heavy/task-555-01-elite-core.md) — cpp: Elite as mandatory objective of levels 2 and 4: trigger, alert pause, locator and letter, stats multipliers, health target, open-chest reward
2. task-555-02-health-bar (vault/reference/tasks/task-555-elite-heavy/task-555-02-health-bar.md) — bp: Elite health bar widget at the top centre of the HUD
3. task-555-03-heavy-look (vault/reference/tasks/task-555-elite-heavy/task-555-03-heavy-look.md) — bp: Elite heavy look: on-screen scale and steady glow
4. task-555-04-capture (vault/reference/tasks/task-555-elite-heavy/task-555-04-capture.md) — capture: Level 2 -game capture of the elite fight
5. task-555-05-doc (vault/reference/tasks/task-555-elite-heavy/task-555-05-doc.md) — doc: Document the elite system

## Relations
- [[tasks-done-index]] — parent index.
- [[task-555-01-elite-core]] — step 1, cpp.
- [[task-555-02-health-bar]] — step 2, bp.
- [[task-555-03-heavy-look]] — step 3, bp.
- [[task-555-04-capture]] — step 4, capture.
- [[task-555-05-doc]] — step 5, doc.
