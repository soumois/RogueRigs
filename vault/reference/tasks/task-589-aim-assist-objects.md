---
id: task-589-aim-assist-objects
description: "Global task: barrels and the shootable secondary objectives join the aim assist candidates, same angles, no priority."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Aim assist also targets barrels, special barrels and black boxes

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the third point (barrels and objectives to destroy as aim assist targets).
- goal: The burst rifle aim assist bends shots toward barrels, special barrels and black boxes as it does toward robots.
- acceptance: A1 a shot passing within the assist angle of a normal barrel, a special barrel or a black box, with no rock between, is deflected to it and hits it; A2 targets per Q3: armored crates, rare ore veins, console and chests are never assist targets; A3 between a robot and an object the one needing the smallest correction is chosen (Q3); A4 a shot that would already hit any of these targets is not deflected; A5 the existing aim assist, point-blank and weapon tests pass, only expectations about barrels never being targets updated.
- gdd_check: Read miner (aim assist: "Barrels are never assist targets"), objective-variants (black box 150 health shootable, special barrel 20 health, armored crate not damaged by shots, rare ore dug), barrel, task-576 Q8. Conflict: the GDD excludes barrels; the owner asks to include them: rule replaced, edits on miner. Targets limited to what shots can destroy (Q3 default). The cursor-on-robot aim of task-576 stays robots only (not requested). Not seen in play (the assist has no visual feedback): tests only. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: no (plan and questions handed back 2026-11-22)
- milestone: M2
- next_step: task-589-01-aim-assist-objects-targets
- started: open
- waiting_for: owner answer to Q3 and plan confirmation
- result: open

## Questions
Asked 2026-11-22, each with a default; open until the owner answers.
- Q3 Cibles et priorité. Défaut : barils rouges, barils spéciaux (caisses orange) et boîtes noires deviennent des cibles de l'aide comme les robots, mêmes angles ; pas de priorité, la cible qui demande la plus petite correction gagne ; les caisses blindées (les tirs ne les abîment pas), les filons de minerai rare, la console et les coffres ne sont jamais ciblés. (Autre choix : les robots passent toujours avant les objets.)

## Subtasks
1. task-589-01-aim-assist-objects-targets (vault/reference/tasks/task-589-aim-assist-objects/task-589-01-aim-assist-objects-targets.md) — cpp: Barrels, special barrels and black boxes become aim assist candidates per Q3, with tests
2. task-589-02-aim-assist-objects-doc (vault/reference/tasks/task-589-aim-assist-objects/task-589-02-aim-assist-objects-doc.md) — doc: Weapon system doc lists the aim assist targets

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-589-01-aim-assist-objects-targets]] — step 1, cpp.
- [[task-589-02-aim-assist-objects-doc]] — step 2, doc.
