---
id: task-597-arc-turret
description: "Global task: New click weapon: places a turret that damages every robot around it, electric look, normal damage."
parent: tasks-done-index
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look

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
- goal: Tourelle à arc: a click weapon placing a turret that pulses damage on every robot around it, with an electric look; normal damage for now.
- acceptance: A1 its click places a turret on the aimed spot under the turret rules (charges, one recharge at a time, fixed lifetime, invincible, no collision, 100 uu spacing, stats copied at placement); A2 the turret deals its Damage at its FireRate to every robot within Radius with no rock block between, each hit rolling its crit; A3 each pulse shows an electric look (bright arcs to each robot hit and a short ring at Radius) on a simple-shape placeholder body; Ax1 "Tourelle à arc" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read turret (placement, spacing, lifetime, invincible rules reused), explosions, color-code via art inputs. Depends on task-596 (click kind, Radius). No open value needed; values proposed below.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T07:55:24Z
- waiting_for: none
- executor_tokens: input 334, cache write 328767, cache read 35389894, output 98638
- executor_usage: runs 1, turns 163, context start 17k peak 342k, resumes 1, 31 min, units 4.44 M, USD 10.70
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Done. A1/A2: tests RogueRigs.Turret.Arc.* and -game frames (8 damage per robot per pulse, rock blocks, Radius 300). A3: arcs, ring, grey cylinder + blue orb seen (Saved/Captures/ArcTurret05). Ax1: Arc turret new-weapon card offered and equipped under the click filter (Saved/Captures/ArcCard5). Ax2: icon in HUD slot and card (critic pass c1). Ax3: targeted and all-weapons upgrades reach the launcher ASC and are copied at placement (inherited turret copy, not tested separately for the arc). Ax4: gdd arc-turret. Ax5: Integration 35/35, Turret 9/9, WeaponCards 5/5, ClickWeapons 5/5, Text 6/6. Over budget (163 turns, 4.44 M units vs 90 / 1.5 M): Niagara arc and ring built through MCP and an invisible-arc diagnosis (particle dump), card capture timing retries, and an extra lore line the loader required.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): Damage 8 per pulse per robot, FireRate 2 (a pulse every 0.5 s), Radius 300 uu, charges (MagazineSize) 2, ReloadTime 8 s, TurretLifetime 12 s, crit as the turret launcher row. Default: ok.
- Q2 Look: blue-white electric arcs from the turret top to each robot hit plus a short ring at Radius each pulse; placeholder body = grey cylinder with a sphere on top, 50 % turret-launcher turret size rule kept. Default: ok.

## Subtasks
1. task-597-01-behaviour (vault/reference/tasks/task-597-arc-turret/task-597-01-behaviour.md) — cpp: Arc turret weapon and its placed turret: area pulse damage per the decided values, built on the turret launcher rules.
2. task-597-02-placeholder-blueprint (vault/reference/tasks/task-597-arc-turret/task-597-02-placeholder-blueprint.md) — bp: Weapon and turret Blueprints with the simple-shape placeholder body and the electric pulse look.
3. task-597-03-icon-image (vault/reference/tasks/task-597-arc-turret/task-597-03-icon-image.md) — art: 2D icon of the arc turret: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-597-04-icon-in-game (vault/reference/tasks/task-597-arc-turret/task-597-04-icon-in-game.md) — bp: Import the arc turret icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-597-05-capture (vault/reference/tasks/task-597-arc-turret/task-597-05-capture.md) — capture: -game capture of the arc turret in play.
6. task-597-06-doc (vault/reference/tasks/task-597-arc-turret/task-597-06-doc.md) — doc: Gdd node of the arc turret under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-597-01-behaviour]] — step 1, cpp.
- [[task-597-02-placeholder-blueprint]] — step 2, bp.
- [[task-597-03-icon-image]] — step 3, art.
- [[task-597-04-icon-in-game]] — step 4, bp.
- [[task-597-05-capture]] — step 5, capture.
- [[task-597-06-doc]] — step 6, doc.
