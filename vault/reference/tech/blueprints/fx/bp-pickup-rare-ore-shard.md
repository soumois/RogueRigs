---
id: bp-pickup-rare-ore-shard
description: "BP_PickupRareOreShard, the rare ore shard pickup: copy of BP_PickupXPBig with the crew-built emerald shard mesh; counted by the rare ore objective."
parent: blueprints-fx-index
kind: doc
---
# BP_PickupRareOreShard

- asset_path: /Game/RogueRigs/Blueprints/Pickups/BP_PickupRareOreShard
- parent_class: ARRPickup (/Script/RogueRigs.RRPickup), duplicated from BP_PickupXPBig ([[bp-pickup-xp]])
- purpose: the shard a dug rare vein pops; picked up on contact, counted by the rare ore objective ([[sys-objectives-rare-ore]]).
- components: inherited `PickupMesh` = `/Game/RogueRigs/Art/RareOre/SM_RareOreShard_01` (scale 0.92 since task-622-02, owner 2026-12-02 "taille réduite", was 1.53 from BP_PickupXPBig, set again by the import script; no material override, slots MI_RareOreShard_Body, MI_RareOreShard_Tip, MI_RareOreShard_Core, no rock slot since [[task-622-rare-ore-shard-no-rock]]); other components as BP_PickupXPBig.
- exposed_defaults: `MeshVariants` empty; XP 0 and the objective type are set by C++ at the pop (`RequestObjectiveXPChip`).
- events: none of its own; collection and counting in C++ ([[sys-pickups]]).
- logic_in_bp: none
- assets: SM_RareOreShard_01 and its material instances, made by `Tools/unreal/import_rare_ore_mesh.py` (headless, rerunnable), which also creates this Blueprint when missing ([[art-prompts-rare-ore]]).
- owner_agent: agent-bp

## Relations
- [[blueprints-fx-index]] — parent index.
- [[sys-objectives-rare-ore]] — the objective that pops and counts it.
- [[bp-pickup-xp]] — the XP pickups it was copied from.
- [[art-prompts-rare-ore]] — the shard mesh and its regeneration.
- [[task-622-rare-ore-shard-no-rock]] — the shard without rock and its scale 0.92.
