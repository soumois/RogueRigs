---
id: bp-ground-aim-zone-material
description: "M_GroundAimZone (task-614-02, reused by task-616): unlit translucent placeholder material of the ground aim marker ring, parameters and build script. Open to tune the marker look."
parent: blueprints-fx-index
kind: doc
---
# M_GroundAimZone

- asset_path: /Game/RogueRigs/FX/M_GroundAimZone (Material, commit b8d708608), built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/ground_aim_zone_material.py` (idempotent).
- parent_class: none (Material).
- purpose: the ground aim marker of lobbed weapons ([[aim-indicator]], task-616), drawn on one engine Plane laid flat on the floor by [[sys-ground-aim-zone]]. Reused unchanged by task-616-02 (no asset change): Shape 1 gives the 24 uu ring with its faint fill, crisp at that size thanks to the fwidth edges (frames `Saved/Captures/Marker616b`, `Marker616g`).
- components: none.
- exposed_defaults: Surface domain, Translucent, Unlit, two sided, depth test on; no texture (no 2D art). Parameters (material defaults; the component overrides them): `Color` vector (0, 0.85, 0.75) -> Emissive Color (pushed x 0.33); `Shape` (pushed 1 = disc, the marker; 0 = flat rectangle at `FillOpacity`, the task-614 strip, now unused); `FillOpacity` (pushed 0.1, 0.05 beyond range); `RingOpacity` (pushed 0.6, 0.3 beyond range); `RingWidth` (share of the radius, pushed 0.25 = 3 uu of 12).
- events: none.
- logic_in_bp: none; one Custom node `GroundAimZoneMask(UV, Shape, Fill, RingOp, RingW)` -> Opacity: d = 2 x distance(UV, 0.5); disc = max(Fill x inside, RingOp x ring), ring between 1 - RingW and the edge, edges antialiased with fwidth; output lerp(Fill, disc, Shape).
- assets: none.
- owner_agent: agent-bp

## Relations
- [[blueprints-fx-index]] — parent index.
- [[sys-ground-aim-zone]] — the component that places the planes and pushes the values.
- [[aim-indicator]] — the gdd feature.
- [[bp-aim-laser-material]] — sibling unlit translucent Plane material of the red laser.
