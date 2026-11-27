---
id: task-616-lob-ground-aim-marker
description: "Global task: replace the task-614 strip and landing circles by one small teal floor circle at the cursor distance on the aim line."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Ground aim marker: one small circle at the cursor distance on the aim line, replacing the strip and landing circles

- request: Il faut un cercle plus petit, c'est un viseur de où est la souris sur la ligne d'AIM, pas un indicateur du radius ( pourquoi deux cercle ? ) et pas de ligne au sol, il faut juste un petit cercle pour indiquer où on vise avec la souris ( car le AIM laser ne donne que la direction, mais pas la distance où se trouve le cursor ) (Owner 2026-11-27, about the ground aim zone shipped by task-614; relayed by the main session as family comportement, rework of task-614: no strip and no line on the floor, no Radius-sized circles, one single small circle showing where the mouse cursor is along the aim line, since the red laser gives only the direction.)
- goal: While the miner owns the grenade or the grenade launcher, one small teal circle on the floor shows the distance of the mouse cursor along the aim line, stopped by what stops a throw and dimmer beyond the longest owned Range; the strip and the per-weapon landing circles of task-614 are gone; the red laser and the grenades are unchanged.
- acceptance: A1 No floor strip, no line on the floor and no Radius-sized landing circle are drawn any more; with both the grenade and the grenade launcher owned there is exactly one marker. A2 Mouse: the marker is a small circle flat on the floor on the aim line at the cursor world point projected on that line, and follows the cursor continuously. A3 The marker stops at the first rock, ore block, arena wall or cliff, or barrel on the aim line (never drawn over or past a wall) and is not stopped by robots; it is not capped by Range. A4 Beyond the longest Range of the owned opted-in weapons the marker is visibly dimmer than within range. A5 Gamepad: the marker sits at the longest owned Range ahead, stopped at the first block. A6 Look per the aim-indicator Ground aim marker line: teal ring about 24 uu across with a faint fill, unlit, static, clearly smaller than the miner. A7 Shown while the miner is alive and owns an opted-in weapon, reloads included; hidden at death; with neither weapon owned nothing is drawn; independent of the Options aim indicator toggle. A8 Unchanged: the red aim laser, and the grenade and grenade launcher gameplay (they still land at min(Range, first block)). A9 The existing test RogueRigs.Weapons.GroundAimZone is updated to the marker and passes; RogueRigs.Weapons.Grenade* still pass. A10 One -game capture shows A1 to A4 and A7 death, compared with the task-614 sheet.
- gdd_check: Read: aim-indicator (Ground aim zone line, written by task-614 the same day: rewritten into the Ground aim marker line by the edits; the laser lines stay unchanged), color-code (Ground aim zone row: rewritten), task-614-lob-ground-aim-zone (the request reworks it: its Q1 opt-in and Q2 stop rule are kept, its Q3 strip and circles and Q4 strip and circle look are replaced), sys-ground-aim-zone (tech doc read because Q3 depends on it: the shipped zone has no stick distance and places gamepad circles at Range ahead). No conflict: the owner rejects his own decision of task-614 the same day; the laser stays weapon-agnostic. No open value needed: marker size, dimming and gamepad placement are placeholders proposed in Q1 to Q5. Ids: sys-ground-aim-zone, bp-ground-aim-zone-material, M_GroundAimZone and URRGroundAimZoneComponent keep their names (Q6). Milestone M2 like task-614.
- verification_level: standard
- family: comportement
- confirmed_by_owner: no (plan and questions handed back 2026-11-27)
- milestone: M2
- next_step: task-616-01-marker-logic
- started: open
- waiting_for: Owner answers to Q1 to Q6 (defaults proposed)
- result: open

## Questions
Asked 2026-11-27, each with a default; open until the owner answers.
- Q1 Position à la souris : le petit cercle est sur la ligne de visée, à la distance du curseur (le point du curseur au sol projeté sur la ligne) ; il s'arrête devant ce qui arrête un lancer (roche, minerai, murs et falaises, barils ; pas les robots, comme décidé en task-614) et n'est pas limité par la portée. Les grenades restent bridées par leur portée et tombent toujours à min(portée, premier bloc). Default: oui.
- Q2 Au-delà de la portée : quand le curseur est plus loin que la plus longue portée des armes lobées possédées, le cercle est plus pâle (environ moitié d'opacité), pour voir que la grenade tombera plus court. Default: oui.
- Q3 Manette : il n'y a pas de curseur ni de notion de distance au stick ; le cercle est placé à la plus longue portée devant le mineur, arrêté au premier bloc (là où la grenade tombe). Autre choix possible : caché à la manette. Default: à la portée devant.
- Q4 Taille et look : un seul anneau sarcelle (teal) d'environ 24 uu de diamètre (le point du laser fait 8 uu), trait d'environ 3 uu à 60 % d'opacité, remplissage léger à 10 %, plat au sol, sans éclairage, fixe, sans pulsation ; un seul cercle même avec les deux armes ; plus de bande au sol ni de cercles de rayon. Placeholder, valeurs provisoires. Default: oui.
- Q5 Affichage : tant que le mineur est vivant et possède la grenade ou le lance-grenades, recharges comprises ; caché à la mort ; indépendant de l'option "Aim indicator" ; le laser rouge ne change pas. Default: oui.
- Q6 Noms techniques : on garde les ids et noms existants (sys-ground-aim-zone, bp-ground-aim-zone-material, M_GroundAimZone, URRGroundAimZoneComponent) et on réécrit leur contenu pour le marqueur, pour ne pas casser les liens ; dans le gdd la ligne devient "Ground aim marker". Default: oui.

## Subtasks
1. task-616-01-marker-logic (vault/reference/tasks/task-616-lob-ground-aim-marker/task-616-01-marker-logic.md) — cpp: Single marker replaces the strip and per-weapon circles: cursor distance on the aim line, throw stop rule, range flag, gamepad placement
2. task-616-02-marker-look (vault/reference/tasks/task-616-lob-ground-aim-marker/task-616-02-marker-look.md) — bp: M_GroundAimZone adapted or reused for the small teal ring with faint fill and its dimmer beyond-range state
3. task-616-03-capture (vault/reference/tasks/task-616-lob-ground-aim-marker/task-616-03-capture.md) — capture: One -game capture of the ground aim marker
4. task-616-04-doc (vault/reference/tasks/task-616-lob-ground-aim-marker/task-616-04-doc.md) — doc: Doc of the ground aim marker

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-616-01-marker-logic]] — step 1, cpp.
- [[task-616-02-marker-look]] — step 2, bp.
- [[task-616-03-capture]] — step 3, capture.
- [[task-616-04-doc]] — step 4, doc.
