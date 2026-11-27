---
id: bp-ground-aim-zone-material
description: "M_GroundAimZone (task-614-02): unlit translucent placeholder material of the ground aim zone strip and landing rings, parameters and build script. Open to tune the zone look."
parent: blueprints-fx-index
kind: doc
---
# M_GroundAimZone

- asset_path: /Game/RogueRigs/FX/M_GroundAimZone (Material, commit b8d708608), built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/ground_aim_zone_material.py` (idempotent).
- parent_class: none (Material).
- purpose: the ground aim zone of lobbed weapons ([[aim-indicator]]), drawn on engine Planes laid flat on the floor by [[sys-ground-aim-zone]].
- components: none.
- exposed_defaults: Surface domain, Translucent, Unlit, two sided, depth test on; no texture (no 2D art). Parameters (material defaults; the component overrides all of them per plane): `Color` vector (0, 0.85, 0.75) -> Emissive Color; `Shape` 0 (0 = flat rectangle at `FillOpacity`, the strip; 1 = disc, the landing circle); `FillOpacity` 0.25; `RingOpacity` 0.6; `RingWidth` 0.02 (share of the radius).
- events: none.
- logic_in_bp: none; one Custom node `GroundAimZoneMask(UV, Shape, Fill, RingOp, RingW)` -> Opacity: d = 2 x distance(UV, 0.5); disc = max(Fill x inside, RingOp x ring), ring between 1 - RingW and the edge, edges antialiased with fwidth; output lerp(Fill, disc, Shape).
- assets: none.
- owner_agent: agent-bp

## Relations
- [[blueprints-fx-index]] — parent index.
- [[sys-ground-aim-zone]] — the component that places the planes and pushes the values.
- [[aim-indicator]] — the gdd feature.
- [[bp-aim-laser-material]] — sibling unlit translucent Plane material of the red laser.
