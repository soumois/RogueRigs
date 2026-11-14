---
id: bp-elite-shell
description: "BP_EliteShell, Blueprint of ARREliteShell: the elite shooter's red shell and its impact ring; open to change the ground shot look."
parent: blueprints-enemies-index
kind: doc
---
# BP_EliteShell

- asset_path: /Game/RogueRigs/Blueprints/Enemies/BP_EliteShell
- parent_class: ARREliteShell (/Script/RogueRigs.RREliteShell)
- purpose: look of the elite shooter's ground shot (task-556); zone, timing, flight and damage in C++ ([[sys-enemies-shooter]]).
- components: inherited only: Root, GroundTelegraph (Danger mode, the orange zone of [[ground-telegraph]], driven by C++), ShellMesh (NoCollision, hidden until launch, placed by C++ each frame).
- exposed_defaults: ShellMesh StaticMesh /Engine/BasicShapes/Sphere, OverrideMaterials [MI_GB_Eye] (red, like the robot shot of [[bp-shooter]]), RelativeScale3D 0.35 (35 uu, larger than the 15 uu robot shot). Values provisional (task-556-02).
- events: OnImpact (Center, Radius, bHitMiner) -> SpawnSystemAtLocation NS_HeavySlamImpact at Center, SetNiagaraVariable(Float) User.Radius = Radius (the heavy slam ring, [[bp-heavy-slam-impact]]). OnLaunch not implemented.
- logic_in_bp: none (visuals only).
- assets: /Engine/BasicShapes/Sphere, /Game/RogueRigs/Materials/GreyBox/MI_GB_Eye, /Game/RogueRigs/FX/NS_HeavySlamImpact.
- created: task-556-02 (2026-11-14) by a headless Python run (BlueprintFactory with the parent class; MCP `BlueprintTools.create` opens the parent class dialog and blocks), event by MCP write_graph_dsl (event id `EliteShell|EventOnImpact`), compiled, saved.
- verified: -game, L_ArenaM1, rr.Elite.Force 1, rr.Elite.Kind 1, rr.Stress.Peace 1, rr.Elite.Skip: red shell flying in, orange dotted zone with the white disc growing, impact ring at the end (Saved/Captures/t556_02_look/el_08.png, contact_sheet.png).
- revert: delete the asset and set BP_Shooter GroundShotShellClass back to None (native ARREliteShell, invisible shell).
- owner_agent: agent-bp

## Relations
- [[blueprints-enemies-index]] — parent index.
- [[bp-shooter]] — BP_Shooter points GroundShotShellClass at it.
- [[sys-enemies-shooter]] — the C++ ground shot.
- [[bp-heavy-slam-impact]] — the impact system it reuses.
- [[ground-telegraph]] — the zone it shows.
