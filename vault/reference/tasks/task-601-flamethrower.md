---
id: task-601-flamethrower
description: "Global task: New auto weapon: short flame cone toward the aim damaging every robot inside, normal damage."
parent: tasks-done-index
kind: task
status: done
---
# Flamethrower: short continuous cone toward the aim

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
- goal: Lance-flammes: an automatic weapon spraying a short flame cone toward the aim that damages every robot inside; fire is a look only.
- acceptance: A1 it sprays toward the aim from the Muzzle a cone of its half-angle and Range, ticking Damage at FireRate on every robot inside with no rock block between, each tick rolling its crit; A2 the magazine is spent in ticks, then a reload; A3 a simple placeholder flame look fills the cone; no burn after leaving it; Ax1 "Lance-flammes" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read weapons-index (shot origin, no shot over rock), upgrades (burn deferred) -> no burn (task-596 Q8). Depends on task-596.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T12:45:36Z
- waiting_for: none
- executor_tokens: input 182, cache write 257672, cache read 16279219, output 82296
- executor_usage: runs 1, turns 89, context start 18k peak 271k, resumes 0, 23 min, units 2.36 M, USD 6.19
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Flamethrower done: ARRFlamethrower auto weapon (row Flamethrower) ticks the damage on every robot in a 350 uu, 20 deg half-angle cone from the shown Muzzle along the aim, none behind rock, crit per robot, no burn, 40-tick magazine then reload (A1, A2: RogueRigs.Weapons.Flamethrower 5 tests, -game frames); placeholder orange-yellow puffs fill the cone (A3); new-weapon card and HUD slot with its own GPT Image 2 icon, critic pass (Ax1, Ax2, card icon test); upgrades through the weapon attributes (Ax3); gdd node flamethrower (Ax4); RogueRigs.Weapons and the loadout integration test pass (Ax5). Reusable RRFlameCone and URRFlameLookComponent for task-602. Open: flame shot sound (silent). ALERT: executor run over the standard budget (about 2.4 M units, 90 turns): C++ with shared cone and look pieces, 5 tests, headless material, one colour correction, 2 of 4 icons refused by the provider, 3 captures.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): Range 350 uu, cone half-angle 20 degrees (SpreadDeg), Damage 4 per tick, FireRate 8 ticks/s, MagazineSize 40 ticks (5 s), ReloadTime 2.5 s, no pierce limit inside the cone, crit as the burst rifle row. Default: ok.
- Q2 Look: orange-yellow cartoon flame particles filling the cone, simple placeholder effect to refine later. Default: ok.

## Subtasks
1. task-601-01-behaviour (vault/reference/tasks/task-601-flamethrower/task-601-01-behaviour.md) — cpp: Flamethrower weapon: cone tick damage per the decided values, reusable by the flame turret.
2. task-601-02-placeholder-blueprint (vault/reference/tasks/task-601-flamethrower/task-601-02-placeholder-blueprint.md) — bp: Flamethrower weapon Blueprint and its placeholder flame effect.
3. task-601-03-icon-image (vault/reference/tasks/task-601-flamethrower/task-601-03-icon-image.md) — art: 2D icon of the flamethrower: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-601-04-icon-in-game (vault/reference/tasks/task-601-flamethrower/task-601-04-icon-in-game.md) — bp: Import the flamethrower icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-601-05-capture (vault/reference/tasks/task-601-flamethrower/task-601-05-capture.md) — capture: -game capture of the flamethrower in play.
6. task-601-06-doc (vault/reference/tasks/task-601-flamethrower/task-601-06-doc.md) — doc: Gdd node of the flamethrower under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-601-01-behaviour]] — step 1, cpp.
- [[task-601-02-placeholder-blueprint]] — step 2, bp.
- [[task-601-03-icon-image]] — step 3, art.
- [[task-601-04-icon-in-game]] — step 4, bp.
- [[task-601-05-capture]] — step 5, capture.
- [[task-601-06-doc]] — step 6, doc.
