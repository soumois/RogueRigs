---
id: orbit-drones
description: "Escort drones (orbit drones): a passive weapon, 3 drones circling the miner and damaging the robots they touch; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Escort drones (orbit drones)

Decided in [[task-604-orbit-drones]] (owner 2026-11-26: "3 drones qui tournes autour de toi et qui font des dégats"; defaults of Q1 and Q2 accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."); every value provisional, owner 2026-11-26.

- fire_mode: passive; never fires, no aim, no reload; not a click weapon ([[weapons-index]]).
- drones: `MagazineSize` drones (3), evenly spaced on a circle of `Radius` (orbit radius) around the miner, following him; one full turn every 2 s (Q1, `OrbitPeriod` on the class, not in the CSV).
- touch: a robot within the touch radius 30 uu of a drone (Q1, `TouchRadius` on the class), measured on the ground plane from its hit body, takes `Damage` once, crit rolled per hit; the same drone hits the same robot at most once per `1 / FireRate` s (0.5 s).
- rock: the drones are bodies, not shots: they fly over rock blocks and hit robots behind them, are never hit or blocked (Q2). The helper drone ([[drone]]) is unchanged.
- stats: `WeaponStats.csv` row `OrbitDrones`: `Damage`, `FireRate`, `MagazineSize`, `Radius` (Q1), `CritChance` and `CritDamage` as the burst rifle row, `ReloadTime`, `Range`, `ProjectileSpeed` 0 (unused). In-game name `DisplayName` "Escort drones" (owner name "Drones d'escorte").
- upgradable_stats: targeted cards only for damage, fire rate, crit chance, crit damage and magazine size (one more drone; no magazine-size card exists in M1); no reload or piercing card targets it (Q1); all-weapons cards apply to it; `Radius` is never upgraded.
- vfx_sfx: each drone is the owner Meshy escort robot (made from the mesh_reference image) with its Meshy texture as delivered (teal and white with rust, as the icon), replacing the flat white placeholder disc; largest width seen from above 60 uu like the old disc (twice the touch radius), height to scale, pivot at the robot centre, flying at the same height above the rock; upright, no tilt, its front facing the direction of travel along the orbit, no extra animation (no spin on itself, no bobbing); no ring in game, the ring stays on the icon only; no collision, no cast shadow; no hit effect beyond the damage number; sound: open (no asset) (provisional, owner 2026-12-02, [[task-621-orbit-drone-meshy-mesh]]).
- look: not shown in the hand; 2D HUD and card icon, [[placeholder-weapon-icons]].
- mesh_reference: one escort drone alone, without the ring, from the owner image of the orbit drones icon (three robots on a teal ring): same robot, colours and low-poly style, three-quarter front view seen slightly from above, no thruster glow or motion effect, flat magenta #FF00FF background plus a keyed transparent PNG; kept with its prompt and the owner image in `Art/Source/orbit-drones-icon/mesh-reference/`: `20261202-010601-orbit-drone-mesh-reference-3.png` (magenta), `-3-keyed.png` (transparent), run log `20261202-010601-orbit-drone-mesh-reference.json`, prompt `prompts/01-single-escort-drone.txt`, critic review `20261202-010601.review.json`, owner image `owner-orbit-drones-ring.png`; input of the owner Meshy mesh (Rusty Space Hopper), imported by [[task-621-orbit-drone-meshy-mesh]]; HUD icon unchanged (provisional, owner 2026-12-02, [[task-619-orbit-drone-mesh-reference]]).
- texts: card description "Three drones circle you and strike every robot they touch."; card lore line `wpn_orbit_drones` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[sys-weapons]] — the C++ class `ARROrbitDrones`.
- [[bp-orbit-drones]] — the Blueprint and the drone robot mesh.
- [[drone]] — the helper drone, a different unit, unchanged.
- [[task-604-orbit-drones]] — the task that decided it.
