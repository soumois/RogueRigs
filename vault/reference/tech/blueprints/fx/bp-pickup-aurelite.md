---
id: bp-pickup-aurelite
description: "BP_PickupAurelite, the golden ore pickup, child of BP_PickupOre, with its materials, trail, deposit material and icon."
parent: blueprints-fx-index
kind: doc
---
# BP_PickupAurelite

- asset_path: /Game/RogueRigs/Blueprints/Pickups/BP_PickupAurelite (was BP_PickupRiftstone until 2026-12-23)
- parent_class: BP_PickupOre ([[bp-pickup-ore]])
- purpose: the Aurelite chunk dropped by its deposits; same meshes, flight and event as the Duskite chunk.
- components: as [[bp-pickup-ore]]; TrailFX asset overridden with NS_AureliteTrail.
- exposed_defaults: bAurelite true; PickupMesh override materials MI_AureliteChunk_Bright, MI_AureliteChunk_Dark.
- events: inherited (`OnMagnetStart` activates TrailFX). logic_in_bp: display only.
- assets, golden amber recolours taken from the trial, no new image or model: in /Game/RogueRigs/Art/OreChunk MI_AureliteChunk_Bright, MI_AureliteChunk_Dark (M_XPNutGlow) and MI_AureliteDeposit_Crystal (M_DepositCrystalGlow, named in `OreTypes.csv`); /Game/RogueRigs/FX/NS_AureliteTrail; /Game/RogueRigs/UI/Icons/T_Icon_Aurelite.
- owner_agent: agent-bp
- verified (2026-12-23): -game: deposit, chunks and "+1" (`Saved/Captures/AUR_g_2560`). Not seen: the trail in a still image.

## Relations
- [[blueprints-fx-index]] — parent index.
- [[bp-pickup-ore]] — its parent Blueprint.
- [[sys-aurelite]] — what a chunk is for.
- [[color-code]] — the golden amber.
- [[bp-deposit-crystal-material]] — parent of the deposit material.
