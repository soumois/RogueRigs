---
id: task-602-flame-turret
description: "Global task: New click weapon: places a turret that flames the nearest robot, reusing the flamethrower cone."
parent: tasks-done-index
kind: task
status: done
---
# Flame turret: placed turret with a flamethrower

- request: "On va travaillé à l'ajout d'arme, on ne pourra avoir que deux armes qui demande un click souris ( click gauche/droit ). Dans cette liste que j'ai déjà en tête :. Owner answer 2026-11-26 (relayed by the main session, verbatim): "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là." = the plan and the defaults of Q1 accepted.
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
- goal: Tourelle lance-flammes: a click weapon placing a turret that turns its flame cone on the nearest robot.
- acceptance: A1 its click places a turret under the turret rules (charges, recharge, lifetime, invincible, no collision, spacing, stats copied at placement); A2 the turret locks the nearest robot within Range like the turret launcher turret and sprays the flamethrower cone at it, ticking on every robot inside with no rock between; A3 simple-shape placeholder body and the flamethrower placeholder flame; Ax1 "Tourelle lance-flammes" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read turret (rules reused). Depends on task-596 and task-601 (cone).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T13:09:41Z
- waiting_for: none
- executor_tokens: input 166, cache write 222092, cache read 12748439, output 59373
- executor_usage: runs 1, turns 81, context start 18k peak 235k, resumes 0, 19 min, units 1.85 M, USD 4.85
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: All 6 subtasks done. A1/A2 by tests RogueRigs.Turret.Flame (launcher, cone) and -game frames; A3 placeholder grey box + orange nozzle + flamethrower puffs seen; Ax1 catalogue entry (native + BP_Miner), card tests; Ax2 T_Icon_flame_turret in HUD slot (frame) and on the card (test); Ax3 stats copied from the launcher ASC (targeted and all-weapons cards apply, no per-weapon filter); Ax4 gdd flame-turret; Ax5 Turret 11/11, Weapons 40/40, WeaponCards 5/5, Integration.StartLoadout pass. ALERT budget standard exceeded (about 81 turns, 1.85 M units): cause = six-subtask gros task with C++, headless BP, image generation, two critic runs, WBP edit and two -game captures in one context.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): charges 2, ReloadTime 10 s, TurretLifetime 12 s, cone and tick values as the flamethrower (Range 350, 20 degrees, Damage 4, 8 ticks/s), continuous while a target is in range. Placeholder body: grey box base with an orange cylinder nozzle. Default: ok.

## Subtasks
1. task-602-01-behaviour (vault/reference/tasks/task-602-flame-turret/task-602-01-behaviour.md) — cpp: Flame turret weapon and placed turret using the flamethrower cone per the decided values.
2. task-602-02-placeholder-blueprint (vault/reference/tasks/task-602-flame-turret/task-602-02-placeholder-blueprint.md) — bp: Weapon and turret Blueprints with the placeholder body and the flame effect.
3. task-602-03-icon-image (vault/reference/tasks/task-602-flame-turret/task-602-03-icon-image.md) — art: 2D icon of the flame turret: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-602-04-icon-in-game (vault/reference/tasks/task-602-flame-turret/task-602-04-icon-in-game.md) — bp: Import the flame turret icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-602-05-capture (vault/reference/tasks/task-602-flame-turret/task-602-05-capture.md) — capture: -game capture of the flame turret in play.
6. task-602-06-doc (vault/reference/tasks/task-602-flame-turret/task-602-06-doc.md) — doc: Gdd node of the flame turret under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-602-01-behaviour]] — step 1, cpp.
- [[task-602-02-placeholder-blueprint]] — step 2, bp.
- [[task-602-03-icon-image]] — step 3, art.
- [[task-602-04-icon-in-game]] — step 4, bp.
- [[task-602-05-capture]] — step 5, capture.
- [[task-602-06-doc]] — step 6, doc.
