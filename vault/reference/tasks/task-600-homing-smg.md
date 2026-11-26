---
id: task-600-homing-smg
description: "Global task: New auto weapon: 3 s lock on the 5 nearest robots, then a staggered 15-round homing salvo."
parent: tasks-done-index
kind: task
status: done
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo

- request: "On va travaillé à l'ajout d'arme, on ne pourra avoir que deux armes qui demande un click souris ( click gauche/droit ). Dans cette liste que j'ai déjà en tête :. Owner answer 2026-11-26 (relayed by the main session, verbatim): "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là." = the plan and the defaults of Q1, Q2 accepted.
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
- goal: Mitraillette auto-guidée: locks the 5 nearest robots in 3 s, then empties its 15 rounds in one staggered homing salvo; a dead target is replaced, a change of order does not change the aim.
- acceptance: A1 the lock takes 3 s and picks up to the 5 nearest living robots within Range with no rock block between, frozen at lock end (a robot coming closer later does not change it); A2 the salvo fires all 15 rounds staggered, shared round-robin over the locked targets (3 each with 5), each bullet homing on its target and stopping on rock; A3 when a locked target dies, its remaining bullets go to the nearest robot not locked (else the nearest living robot); A4 with no robot in range it waits, no salvo; A5 each locked robot shows a simple lock marker during the lock; Ax1 "Mitraillette auto-guidée" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read burst-rifle (shot origin), weapons-index. Owner values: 15 rounds, 5 nearest targets, 3 s lock, staggered shots, retarget on death only. Not given: damage, range, stagger, homing turn, reload vs lock -> defaults below. Depends on task-596.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T09:11:35Z
- waiting_for: none
- executor_tokens: input 212, cache write 460772, cache read 21042518, output 93870
- executor_usage: runs 1, turns 103, context start 18k peak 297k, resumes 2, 213 min, units 3.15 M, USD 8.39
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Homing SMG in game: C++ ARRHomingSmg/ARRHomingBullet/ARRLockMarker (A1-A5 by tests RogueRigs.Weapons.HomingSmg 4/4 and -game frames), CSV row HomingSmg, catalogue and card (Ax1, card test), icon T_Icon_homing_smg in HUD slot and card (Ax2, critic pass), generic stat upgrades apply (Ax3), gdd node homing-smg (Ax4), RogueRigs.Weapons 35/35 and Turret 9/9 unchanged (Ax5). Ambiguous for the owner: a visible curve of the bullets on the frames (homing proven by tests). Over the standard budget (3.15 M units, 103 turns): a new weapon with its own targeting, homing movement, 4 tests, 3 -game launches, icon and lore critic rounds.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Cycle: the 3 s lock is the reload (ReloadTime 3 s, so reload-speed upgrades shorten it); after the salvo the next lock starts. Default: ok.
- Q2 Values (provisional): MagazineSize 15, Damage 12 per bullet, Pierce 1, Range 900 uu, 0.06 s between bullets (salvo about 0.9 s), ProjectileSpeed 2000, homing strong enough to hit a walking robot, crit as the burst rifle row; it ignores the aim. Default: ok.

## Subtasks
1. task-600-01-behaviour (vault/reference/tasks/task-600-homing-smg/task-600-01-behaviour.md) — cpp: Homing SMG weapon: lock, staggered round-robin salvo, homing bullets, retarget on death, per the decided values.
2. task-600-02-placeholder-blueprint (vault/reference/tasks/task-600-homing-smg/task-600-02-placeholder-blueprint.md) — bp: Homing SMG weapon Blueprint, its bullet look and the simple lock marker.
3. task-600-03-icon-image (vault/reference/tasks/task-600-homing-smg/task-600-03-icon-image.md) — art: 2D icon of the homing SMG: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-600-04-icon-in-game (vault/reference/tasks/task-600-homing-smg/task-600-04-icon-in-game.md) — bp: Import the homing SMG icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-600-05-capture (vault/reference/tasks/task-600-homing-smg/task-600-05-capture.md) — capture: -game capture of the homing SMG in play.
6. task-600-06-doc (vault/reference/tasks/task-600-homing-smg/task-600-06-doc.md) — doc: Gdd node of the homing SMG under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-600-01-behaviour]] — step 1, cpp.
- [[task-600-02-placeholder-blueprint]] — step 2, bp.
- [[task-600-03-icon-image]] — step 3, art.
- [[task-600-04-icon-in-game]] — step 4, bp.
- [[task-600-05-capture]] — step 5, capture.
- [[task-600-06-doc]] — step 6, doc.
