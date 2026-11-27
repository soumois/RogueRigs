---
id: arc-turret
description: "Arc turret: a click weapon placing a turret that pulses damage on every robot within its radius, electric look; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Arc turret

Decided in [[task-597-arc-turret]] (owner 2026-11-26: defaults accepted, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut"); every value provisional, owner 2026-11-26.

- fire_mode: deployable click weapon ([[weapons-index]]): its mouse click places a turret on the aimed spot under the [[turret]] rules: charges, one recharge at a time, fixed lifetime, invincible, no collision, 100 uu spacing, stats copied at placement.
- projectile: none; each pulse hits every robot within `Radius` of the turret at once, at its `FireRate`, while at least one robot is in reach.
- effect_on_hit: normal damage for now, with the electric look (owner request: "rendu électrique, même si pour l'instant ça sera des dégâts normaux"); each hit rolls its own crit.
- blocked_by_rock: yes; a robot behind a rock block is not hit.
- stats: `WeaponStats.csv` row `ArcTurret`: `Damage` (per pulse per robot), `FireRate` (pulses per second), `CritChance`, `CritDamage` (as the turret launcher row), `MagazineSize` (charges), `ReloadTime` (recharge per charge), `TurretLifetime`, `Radius` (pulse reach in uu; `Range` holds the same number). In-game name `DisplayName` "Arc turret" (owner name "Tourelle à arc").
- upgradable_stats: damage, fire rate, reload speed, crit chance, crit damage, magazine size (targeted and all-weapons cards, copied at placement); `Radius` is never upgraded.
- vfx_sfx: blue-white electric arcs from the top of the turret to each robot hit and a short blue-white ring at `Radius` on each pulse; body = the owner Meshy mesh "Rustbolt Beacon" (from the mesh reference below) with its Meshy texture, at the placeholder size (grey cylinder with a sphere on top, about the turret launcher turret size, [[turret]] size rule), pivot at the base centre on the floor; the glowing blue orb is its own material, separate from the body texture: blue-white emissive glow with its halo, steady between pulses and briefly brighter on each damage pulse, and the blue haze baked into the body texture around the orb and on its socket is removed or dimmed; arcs and ring start from the orb centre (provisional, owner 2026-11-27, [[task-609-arc-turret-meshy-mesh]]); sound open.
- icon: 2D HUD and card icon, [[placeholder-weapon-icons]].
- mesh_reference: the arc turret icon without its electric arcs (turret, tripod, arms, rust and glowing blue orb unchanged), same view and style, magenta background plus a keyed transparent PNG, kept in `Art/Source/arc-turret-icon/mesh-reference/` with its prompt, for the owner image-to-mesh (Meshy): `20261127-165716-arc-turret-mesh-reference-1.png` (magenta), `20261127-165716-arc-turret-mesh-reference-1-keyed.png` (transparent), prompt `prompts/01-arc-turret-no-arcs.txt`, run log and critic review next to them; the arcs are a VFX, never in the mesh. The HUD icon `T_Icon_arc_turret` keeps its arcs and is not replaced (provisional, owner 2026-11-27, [[task-607-arc-turret-mesh-reference]]).
- texts: card description "Places a turret that shocks every robot around it."; card lore line `wpn_arc_turret` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[turret]] — the placement, charge and lifetime rules it reuses.
- [[sys-turret]] — the C++ classes.
- [[bp-arc-turret]] — the Blueprints and effects.
- [[task-597-arc-turret]] — the task that decided it.
