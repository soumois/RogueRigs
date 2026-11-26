---
id: task-596-click-weapons-groundwork
description: "Global task: Shared groundwork for the new weapons: at most two click weapons bound to left and right click, card filter, Radius weapon stat."
parent: tasks-done-index
kind: task
status: done
---
# Click weapons: two mouse-click slots, card filter, Radius stat

- request: "On va travaillé à l'ajout d'arme, on ne pourra avoir que deux armes qui demande un click souris ( click gauche/droit ). Dans cette liste que j'ai déjà en tête :. Owner answer 2026-11-26 (relayed by the main session, verbatim): "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là." = the plan and the defaults of Q1, Q2, Q3, Q4, Q5, Q6, Q7, Q8, Q9, Q10, Q11 accepted.
* Tourelle qui fait des dégats autour d'elle ( rendu electrique, même si pour l'instant ça sera des dégats normaux )
* Grenade
* Carabine ( lent/5 balles, beaucoup de dégat, 10 de perforation )
* Mitrailette auto guidée ( 15 balles, cible les 5 cibles les plus proches et vide son chargeur en un seul coup ( il faut 3 secondes pour ajuster les cibles et elles se font en décalage, si elle meurt une autre cible et prise, si l'ordre change ( un robot qui devient plus près, on ne change pas la visée ))
* Lance flamme
* Tourelle lance flamme
* Lance grenade ( un peu moins puissant que la grenade, mais se tire auto )
* 3 drones qui tournes autour de toi et qui font des dégats
Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.
Pour ce qui demande une représentation 3D, fait un place holder en shape simple pour l'instant, mais l'image 2D doit déjà être bonne."
Owner additions relayed during planning (2026-11-26): "Découpe par arme pour l'executionner par contre" (one global per weapon, shared groundwork first) and "Et il faut rajouter la valeur \"Radius\" pour certaines armes ( pour les explosions grenade, lance grenade )".
Relay: famille gros morceau; owner away, questions answered by defaults.
- goal: Weapons split into auto weapons and click weapons. The miner owns at most two click weapons, the first acquired on the left mouse click, the second on the right one; the turret launcher becomes a click weapon. Weapon data gains a Radius value for area weapons. Every weapon global (597 to 604) builds on this.
- acceptance: A1 a weapon can be declared a click weapon in its data or class; the turret launcher is one and places its turret only on its mouse click (its former key no longer does), auto weapons keep firing alone; A2 the first click weapon acquired answers the left click, the second the right click, with right and left gamepad triggers as equivalents; A3 one press uses one charge when one is ready; holding does not repeat; with no charge nothing happens; A4 while two click weapons are owned no click-weapon card is offered, other weapon cards still are; at most 4 weapons owned as before; A5 WeaponStats.csv has a Radius column (uu, 0 where unused) read by weapons, not upgradable; A6 existing weapons and their tests behave as before (only expectations this change breaks are updated); A7 sys and gdd nodes updated (edits of this plan applied at confirmation).
- gdd_check: Read weapons-index, miner, turret, burst-rifle, shotgun, upgrades, explosions, placeholder-weapon-icons, sys-weapons (tech, read because Q4 and Q6 depend on MaxWeapons and on an existing radius name), wbp-weapons. Conflict: weapons-index "All weapons fire automatically toward the aim" vs click weapons -> edit. Turret launcher placement "a button" (miner, turret) -> becomes its click. Existing radius stat: `Radius` column of ExplosionStats.csv (barrel, kamikaze), none in WeaponStats.csv -> same name reused. No value marked open is needed. Milestone: weapons beyond the prototype three are not in a milestone node read; owner request pulls them in. Unrelated: task-579 is wait-answers.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T07:37:55Z
- waiting_for: none
- executor_tokens: input 156, cache write 244370, cache read 12073475, output 74773
- executor_usage: runs 1, turns 77, context start 17k peak 244k, resumes 1, 17 min, units 1.89 M, USD 5.13
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Done. Done (commit after 47ee375e): sys-weapons (ARRClickWeapon, Radius column), sys-turret (launcher as click weapon, OnClickChargesChanged), sys-player and sys-player-classes (click slots, MaxClickWeapons, left/right click and trigger keys, place-turret action removed), sys-upgrades (card filter at two click weapons); lint clean. Budget ALERT at the previous closing: standard level exceeded (1.66 M units at 70 turns) by the refactor of the launcher charges into a shared base plus a game capture run.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 "on ne pourra avoir que deux armes qui demande un click souris": read as at most two click weapons owned at once (one per mouse button), the other weapons stay automatic and the 4 weapon slots stay. Other reading: only two weapons in total. Default: at most two click weapons, 4 slots.
- Q2 Click weapons: turret launcher (existing), arc turret, grenade, flame turret. Automatic: carbine, homing SMG, flamethrower, grenade launcher ("se tire auto"); the 3 drones are passive. Default: ok.
- Q3 Binding: first click weapon acquired = left click, second = right click; the turret launcher loses its current key for its click; gamepad: right trigger = left-click weapon, left trigger = right-click weapon; no HUD mark of the button (not requested). Default: ok.
- Q4 Card filter: no click-weapon card while two click weapons are owned; total stays 4 weapons. Default: ok.
- Q5 Click use: one press = one use if a charge is ready, no repeat when held; charges = MagazineSize, recharged one at a time in ReloadTime, like the turret launcher. Default: ok.
- Q6 Radius: new WeaponStats.csv column `Radius` (same name as ExplosionStats.csv), in uu, a constant like Range, not upgradable; used by grenade 200, grenade launcher 150 and arc turret 300 (area around it); 0 elsewhere. Default: ok.
- Q7 Player explosions (grenade, grenade launcher): damage robots and barrels in Radius (a barrel takes it like a bullet hit), never the miner, destroy no rock block (exception to the explosions rule "every block inside the radius is destroyed", else the auto launcher razes the arena), no camera shake; look = the existing cartoon explosion sized to Radius. Default: ok.
- Q8 Electric and fire are looks only: arc turret, flamethrower and flame turret deal normal damage, no burn or stun (owner words for electric; burn is deferred in upgrades). Default: ok.
- Q9 Upgrades: each new weapon gets the targeted cards of the standard stats that change it (and Pierce where it shoots projectiles); all-weapons cards apply; no effect pool. Default: ok.
- Q10 Working French names: Tourelle à arc, Grenade, Carabine, Mitraillette auto-guidée, Lance-flammes, Tourelle lance-flammes, Lance-grenades, Drones d'escorte; short French card descriptions written by the executor. Default: ok.
- Q11 Icon: the owner is away ("par sur les propositions par défaut"), so no owner go on the icon: the executor generates candidates, picks with style-guide and goes on; the owner reviews later. The 3D look is a simple-shape placeholder marked temporary in its name and in the gdd node. Default: ok.

## Subtasks
1. task-596-01-click-slots (vault/reference/tasks/task-596-click-weapons-groundwork/task-596-01-click-slots.md) — cpp: Click-weapon kind, left/right click and trigger binding by acquisition order, turret launcher as click weapon, card filter, Radius column; input assets included.
2. task-596-02-doc (vault/reference/tasks/task-596-click-weapons-groundwork/task-596-02-doc.md) — doc: Update sys nodes for click weapons, binding, card filter and Radius.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-596-01-click-slots]] — step 1, cpp.
- [[task-596-02-doc]] — step 2, doc.
