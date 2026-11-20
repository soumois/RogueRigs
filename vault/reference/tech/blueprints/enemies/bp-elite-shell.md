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
- components: inherited Root, GroundTelegraph (Danger mode, the orange zone of [[ground-telegraph]], driven by C++), ShellMesh (NoCollision, hidden until launch, placed by C++ each frame); AimArc (task-566: InstancedStaticMeshComponent, NoCollision, no shadow, absolute transform, one instance per dot, placed and shown by C++); TrailFX (task-565: NiagaraComponent under ShellMesh, asset /Game/RogueRigs/FX/NS_EliteShellTrail, auto activate off, absolute scale 1, no shadow).
- exposed_defaults: ShellMesh StaticMesh /Engine/BasicShapes/Sphere, OverrideMaterials [MI_GB_Eye] (red, like the robot shot of [[bp-shooter]]), RelativeScale3D 0.525 (task-565: 1.5 x the earlier 0.35, owner 2026-11-20 Q4, provisional). Values provisional.
- aim_566 (task-566, 2026-11-20): AimArc StaticMesh /Engine/BasicShapes/Sphere, OverrideMaterials [MI_GB_Laser] (red of the targeting laser and robot shots, [[color-code]]); M_GreyBox got the Used with Instanced Static Meshes flag for it. Set by Tools/unreal/elite_shell_aim_arc.py (headless, idempotent). Dot size, spacing and march speed are C++ defaults ([[sys-enemies-shooter-elite]]). Seen in -game: Saved/Captures/t566_03_sheet.png. Revert: clear the AimArc mesh (no dots drawn).
- trail_565 (task-565, 2026-11-20): the shell had no trail before (the streak seen was motion blur), so 'twice as long' is measured against the robot-pickup ribbon (NS_OreTrail, lifetime 0.35 s). NS_EliteShellTrail = duplicate of NS_OreTrail (ribbon, world space, CPU, spawn rate 60) with InitializeParticle Lifetime 0.7 s, Color linear (1, 0.05, 0.05, 1) (robot shot red, [[color-code]]), Ribbon Width 30; set through the Niagara MCP toolset, compile state UpToDate. C++ places the shell at the muzzle before OnLaunch, so the ribbon starts there. Script Tools/unreal/elite_shell_trail.py (duplicate, scale, component). Seen in -game: Saved/Captures/t565_03_shell/shell_crop.png. Revert: `git checkout a3ad1c6c -- Content/RogueRigs/Blueprints/Enemies/BP_EliteShell.uasset`, delete NS_EliteShellTrail.
- events: OnImpact (Center, Radius, bHitMiner) -> SpawnSystemAtLocation NS_HeavySlamImpact at Center, SetNiagaraVariable(Float) User.Radius = Radius (the heavy slam ring, [[bp-heavy-slam-impact]]). OnLaunch (Origin, bIsLobbed) -> Activate(TrailFX, Reset true) (task-565).
- logic_in_bp: none (visuals only).
- assets: /Engine/BasicShapes/Sphere, /Game/RogueRigs/Materials/GreyBox/MI_GB_Eye, /Game/RogueRigs/Materials/GreyBox/MI_GB_Laser, /Game/RogueRigs/FX/NS_HeavySlamImpact.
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
- [[sys-enemies-shooter-elite]] — the C++ arc and timing.
- [[color-code]] — the red of the trail.
