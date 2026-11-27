---
id: task-614-lob-ground-aim-zone
description: "Global task: ground aim zone for the grenade and grenade launcher: teal strip along the aim line and a landing circle per weapon."
parent: tasks-done-index
kind: task
status: done
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle

- request: Grenade, fait la passer à 50, qu'à 1 munition, recharge 2.5 sec. Cela se lance automatiquement comme le lance grenade. Il faudrait lorsqu'on a une arme de visée comme ça, qu'on ait une zone au sol ( le long de la ligne d'AIM pour indiquer où ça va attérir ). La zone au sol peut aller plus loin que la portée, sera bloqué par les murs comme le AIM laser, mais les munitions seront bridés par leur propre portées. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
Shotgun 3 munitions
Carabine damage 45 et portée 2000
Homing SMG ne doit pas tirer sur un robot si on sait qu'un autre verrouillage va tuer le robot ( pas d'overkill ). (Owner 2026-11-27, one message; split by the Planner into one global per point: shotgun task-611 and carbine task-612 are réglage globals, grenade auto task-613, ground aim zone task-614, homing SMG no overkill task-615.) This global: the ground zone point ("Il faudrait lorsqu'on a une arme de visée comme ça, qu'on ait une zone au sol ( le long de la ligne d'AIM pour indiquer où ça va attérir ). La zone au sol peut aller plus loin que la portée, sera bloqué par les murs comme le AIM laser, mais les munitions seront bridés par leur propre portées").
- goal: When the miner owns the grenade or the grenade launcher, the floor shows where their grenades will land: a strip along the aim line up to what stops a throw, brighter within range, and one landing circle per such weapon at its real landing point, sized to its Radius; the grenades themselves stay capped by their Range.
- acceptance: A1 The zone is an opt-in per weapon, on for the grenade and the grenade launcher only; with neither owned nothing is drawn. A2 The strip lies flat on the floor along the aim line from the miner, follows the aim continuously, stops on rock, ore, arena walls and barrels like a throw, is never drawn over a wall, is not stopped by robots, and runs past the screen edge when nothing stops it; brighter up to the longest Range of the owned opted-in weapons, dimmer beyond. A3 One landing circle per owned opted-in weapon, radius its Radius, at the point its next grenade lands (cursor capped at Range, in front of the first block; gamepad Range ahead); a grenade thrown lands inside its circle. A4 Look per the aim-indicator Ground aim zone line: teal, unlit, static, semi-transparent, no 2D art; the red aim laser unchanged. A5 Shown while the miner is alive, reloads included; hidden at death. A6 One -game capture showing the strip, the dimmer part past range, both circles and a strip stopped at a wall.
- gdd_check: Read: aim-indicator (it says weapon-specific feedback may come later as a separate layer: this is that layer, no conflict; the laser stays weapon-agnostic and unchanged), grenade, grenade-launcher. Reused rules: the laser stop rule for rock and walls (aim-indicator Length) and the throw stop rule (grenade throw: rock, ore, barrel). Owner wording "bloqué par les murs comme le AIM laser": the laser also stops on robots, the throw does not; default Q2 follows the throw. No open value needed; look values are placeholders proposed in Q4. Depends on task-613 (grenade as an auto weapon) for the grenade case.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T17:48:21Z
- waiting_for: none
- executor_tokens: input 124, cache write 190522, cache read 8744509, output 53045
- executor_usage: runs 1, turns 61, context start 18k peak 204k, resumes 1, 12 min, units 1.38 M, USD 3.76
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Ground aim zone shipped: URRGroundAimZoneComponent on the miner, opt-in on the grenade and grenade launcher, strip stopped by the throw stop rule (not robots), brighter to the longest Range, one ring per weapon at its ComputeThrow landing; M_GroundAimZone placeholder; A1-A6 checked (test RogueRigs.Weapons.GroundAimZone, captures Zone614b/c, sheet Saved/Captures/task614-sheet/sheet.png); docs sys-ground-aim-zone, bp-ground-aim-zone-material.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Armes : option par arme, activée pour la grenade et le lance-grenades seulement (une future arme lobée pourra l'activer). Default: oui.
- Q2 Blocage : la bande s'arrête sur ce qui arrête un lancer : blocs de roche et de minerai, murs et falaises de bordure, barils ; les robots ne l'arrêtent pas (la grenade passe au-dessus), contrairement au laser rouge qui s'arrête sur un robot. Sans obstacle, elle va jusqu'au bord de l'écran. Default: oui.
- Q3 Forme : une bande au sol le long de la ligne de visée, plus vive jusqu'à la portée (la plus longue des armes concernées) et plus pâle au-delà ; plus un cercle d'atterrissage par arme concernée possédée, de rayon son Radius (200 grenade, 150 lance-grenades), là où sa prochaine grenade tombera (curseur plafonné à sa portée et arrêté devant le premier bloc ; manette : à portée devant). Default: oui.
- Q4 Look et affichage : placeholder sarcelle (teal, couleur côté joueur comme l'anneau de verrouillage de la mitraillette), plat au sol, sans éclairage, fixe, sans pulsation : bande d'environ 16 uu à environ 25 % d'opacité dans la portée et 10 % au-delà ; cercle en anneau d'environ 4 uu à 60 % avec un remplissage léger à 10 % ; affiché tant que le mineur est vivant, recharges comprises, caché à la mort ; le laser rouge ne change pas. Default: oui.

## Subtasks
1. task-614-01-zone-logic (vault/reference/tasks/task-614-lob-ground-aim-zone/task-614-01-zone-logic.md) — cpp: Per-weapon opt-in and the zone geometry: strip end, range split and landing points
2. task-614-02-zone-look (vault/reference/tasks/task-614-lob-ground-aim-zone/task-614-02-zone-look.md) — bp: Placeholder material and placement of the strip and circles
3. task-614-03-capture (vault/reference/tasks/task-614-lob-ground-aim-zone/task-614-03-capture.md) — capture: One -game capture of the ground aim zone
4. task-614-04-doc (vault/reference/tasks/task-614-lob-ground-aim-zone/task-614-04-doc.md) — doc: Doc of the ground aim zone

## Relations
- [[tasks-done-index]] — parent index.
- [[task-614-01-zone-logic]] — step 1, cpp.
- [[task-614-02-zone-look]] — step 2, bp.
- [[task-614-03-capture]] — step 3, capture.
- [[task-614-04-doc]] — step 4, doc.
