---
id: task-613-grenade-auto-weapon
description: "Global task: the grenade becomes an auto weapon like the grenade launcher, Damage 50, magazine 1, reload 2.5 s; leaves the click weapons."
parent: tasks-done-index
kind: task
status: done
---
# Grenade becomes an auto weapon: 50 damage, 1 grenade, reload 2.5 s

- request: Grenade, fait la passer à 50, qu'à 1 munition, recharge 2.5 sec. Cela se lance automatiquement comme le lance grenade. Il faudrait lorsqu'on a une arme de visée comme ça, qu'on ait une zone au sol ( le long de la ligne d'AIM pour indiquer où ça va attérir ). La zone au sol peut aller plus loin que la portée, sera bloqué par les murs comme le AIM laser, mais les munitions seront bridés par leur propre portées. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5 accepted.
Shotgun 3 munitions
Carabine damage 45 et portée 2000
Homing SMG ne doit pas tirer sur un robot si on sait qu'un autre verrouillage va tuer le robot ( pas d'overkill ). (Owner 2026-11-27, one message; split by the Planner into one global per point: shotgun task-611 and carbine task-612 are réglage globals, grenade auto task-613, ground aim zone task-614, homing SMG no overkill task-615.) This global: the grenade point ("Grenade, fait la passer à 50, qu'à 1 munition, recharge 2.5 sec. Cela se lance automatiquement comme le lance grenade.").
- goal: The grenade is an auto weapon: owned, it throws one grenade toward the aim on its own every 2.5 s with Damage 50, Radius 200 and Range 900 unchanged; it is no longer a click weapon, so the click-weapon set is turret launcher, arc turret, flame turret.
- acceptance: A1 WeaponStats.csv row Grenade: Damage 50, MagazineSize 1, ReloadTime 2.5; Radius 200, Range 900, FireRate 1 and the other columns unchanged. A2 Owned, the grenade throws on its own toward the aim with no click, one grenade then a 2.5 s reload, with the throw rules of task-598 (cursor point capped at Range, stopped in front of the first block, Meshy mesh and tumble, explosion on robots in Radius, never the miner, no block broken, no camera shake). A3 The grenade is not bound to a click and does not count as a click weapon: with two click weapons owned its card is still offered, and owning it leaves both clicks to click weapons; at most 4 weapons owned unchanged. A4 Its HUD slot shows it like the other auto weapons (no charge counter), and the click slots no longer show it. A5 Fire rate cards affect it; the card description is the Q4 text. A6 Tests the change breaks are updated and pass; no new test is added. A7 One -game capture: the grenade thrown on its own and its HUD slot, compared with the look before.
- gdd_check: Read: grenade, grenade-launcher, weapons-index, upgrades, WeaponStats.csv (targeted read, current values: Grenade 60/r200/range 900/3 charges/reload 4/FireRate 1). Conflicts: weapons-index lists the grenade as a click weapon (task-596) and grenade.md says it never fires on its own: the owner request overrides them; the edits rewrite both (provisional, owner 2026-11-27). Overlap noted: the grenade launcher (40 damage, r150, 3 rounds, reload 3 s) is now also an auto grenade weapon; it stays unchanged unless the owner says otherwise (Q5). No open value needed. Scope M2 as the grenade. Upgrades: the click-weapon card filter rule stays, the grenade simply leaves the set.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T17:40:48Z
- waiting_for: none
- executor_tokens: input 82, cache write 134234, cache read 3986611, output 23667
- executor_usage: runs 1, turns 39, context start 18k peak 147k, resumes 2, 7 min, units 0.68 M, USD 1.94
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. sys-weapons (ARRGrenadeWeapon auto on ARRWeapon, FireOnce throw, GetThrowCount; click-weapon set turret, arc turret, flame turret; HUD charges no longer for the grenade) and bp-grenade (description, parent, task-613 verification) updated; grenade gdd and sys-upgrades already match (generic click filter); lint clean.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Tir : la grenade se lance seule vers la visée exactement comme le lance-grenades (point du curseur, plafonné à la portée 900, arrêtée devant le premier bloc ; manette : portée devant) : 1 grenade puis 2,5 s de recharge ; FireRate 1 gardé, il ne sert que si une carte chargeur donne 2 grenades ou plus. Default: oui.
- Q2 Clic et HUD : la grenade quitte les armes à clic (il reste lance-tourelle, tourelle arc, tourelle lance-flammes) ; sa carte reste proposée même avec deux armes à clic, elle prend un emplacement d'arme ordinaire (4 armes max inchangé) et son emplacement HUD s'affiche comme les autres armes auto (plus de compteur de charges, recharge comme le lance-grenades). Default: oui.
- Q3 Améliorations : les cartes cadence de tir ont maintenant un effet sur la grenade (comme le lance-grenades) ; perforation sans effet ; le Radius jamais amélioré. Default: oui.
- Q4 Texte de carte : "Throws a grenade on its own toward your aim; it blasts every robot around where it lands." (était "Throws a grenade that blasts every robot around where it lands."). Default: ce texte.
- Q5 Le lance-grenades reste tel quel (40 dégâts, rayon 150, 3 grenades, recharge 3 s), même s'il devient proche de la grenade. Default: inchangé.

## Subtasks
1. task-613-01-auto-throw (vault/reference/tasks/task-613-grenade-auto-weapon/task-613-01-auto-throw.md) — cpp: Grenade becomes an auto weapon with the owner values; click-weapon set, card filter, HUD slot and card text follow
2. task-613-02-capture (vault/reference/tasks/task-613-grenade-auto-weapon/task-613-02-capture.md) — capture: One -game capture of the auto grenade and its HUD slot
3. task-613-03-doc (vault/reference/tasks/task-613-grenade-auto-weapon/task-613-03-doc.md) — doc: Doc of the grenade as an auto weapon

## Relations
- [[tasks-done-index]] — parent index.
- [[task-613-01-auto-throw]] — step 1, cpp.
- [[task-613-02-capture]] — step 2, capture.
- [[task-613-03-doc]] — step 3, doc.
