---
id: bp-ground-aim-zone-material
description: "M_GroundAimZone (task-614-02, task-616, task-617): unlit translucent material of the ground aim marker ring and owner crosshair, texture import, parameters, build scripts."
parent: blueprints-fx-index
kind: doc
---
# M_GroundAimZone

- asset_path: /Game/RogueRigs/FX/M_GroundAimZone (Material; commits b8d708608, d8a7d21a6, 739fb1295), built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/ground_aim_zone_material.py` (idempotent; needs the texture below, run its import first).
- parent_class: none (Material).
- purpose: the ground aim marker of lobbed weapons ([[aim-indicator]], tasks 616 and 617), drawn on one engine Plane laid flat on the floor by [[sys-ground-aim-zone]]. Since task-617 (owner 2026-11-27, correction 2026-11-28, provisional): Shape 2 = the teal ring and fill of Shape 1 plus the owner crosshair inside, in the same colour (frames `Saved/Captures/Marker617e`).
- components: none.
- exposed_defaults: Surface domain, Translucent, Unlit, two sided, depth test on. Parameters (material defaults; the component overrides them): `Color` vector (0, 0.85, 0.75) -> Emissive Color (pushed x 0.33, teal); `Shape` (0 = flat rectangle at `FillOpacity`, the unused task-614 strip; 1 = ring disc, task-616; pushed 2 = ring disc plus crosshair); `FillOpacity` (pushed 0.1, 0.05 beyond range); `RingOpacity` (ring and crosshair peak, pushed 0.6, 0.3 beyond range); `RingWidth` (share of the radius, pushed 0.25 = 9 uu of 36); `CrosshairScale` (crosshair size as a share of the diameter, pushed 0.75); `CrosshairGain` (pushed 2.5); texture parameter `Crosshair` (default T_GroundAimCrosshair, sampler Color).
- events: none.
- logic_in_bp: none; two Custom nodes. `GroundAimCrosshairUV(UV, S)` = (UV - 0.5) / S + 0.5 -> the `Crosshair` UVs. `GroundAimZoneMask(UV, Shape, Fill, RingOp, RingW, Tex, XGain)` -> Opacity: d = 2 x distance(UV, 0.5); disc = max(Fill x inside, RingOp x ring), ring between 1 - RingW and the edge, edges antialiased with fwidth; Shape 2 adds saturate((brightest texture channel - 0.08) x XGain) x RingOp inside the disc (black transparent, the texture green unused); else lerp(Fill, disc, Shape).
- assets: /Game/RogueRigs/FX/T_GroundAimCrosshair (Texture2D, 195 x 201, sRGB, default compression, World group, clamp), imported unchanged from the owner image `Art/Source/aim-indicator/owner-crosshair-2026-11-27.png` by `node Tools/unreal/ue.js py Tools/unreal/import_ground_aim_crosshair.py` (headless, rerunnable, replaces the asset).
- owner_agent: agent-bp

## Relations
- [[blueprints-fx-index]] — parent index.
- [[sys-ground-aim-zone]] — the component that places the planes and pushes the values.
- [[aim-indicator]] — the gdd feature.
- [[bp-aim-laser-material]] — sibling unlit translucent Plane material of the red laser.
- [[task-617-ground-aim-crosshair-texture]] — the crosshair texture and the 72 uu ring.
