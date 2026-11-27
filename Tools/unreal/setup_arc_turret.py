"""Arc turret body (task-609-04), headless, editor closed:
`node Tools/unreal/ue.js py Tools/unreal/setup_arc_turret.py` (after Tools/unreal/import_arc_turret_mesh.py).
- BP_ArcTurret (parent ARRArcTurret): ArcBodyMesh = SM_ArcTurret (owner Meshy arc turret, 90 uu tall, pivot on the orb axis at
  the base) under the root at (0, 0, 0), scale 1, no rotation, no override materials (the mesh slots: M_ArcTurretBody and the
  separate orb material M_ArcTurretOrb), no collision, no overlap events, no shadow. The task-597 placeholder sphere ArcOrbMesh
  is removed (the orb is part of the mesh); MI_GB_ArcTurretBody and MI_GB_ArcTurretOrb are no longer used.
- Orb flash (ARRArcTurret, task-609-03): OrbMaterialSlot M_ArcTurretOrb, OrbFlashParameter Flash, OrbFlashPeak 1,
  OrbFlashDuration 0.15 s written on the class defaults.
- Arc origin: the inherited Muzzle stays at z 78 (the orb centre is at 77.8 on the new mesh, Q4); read back, not written.
Prints "ARCSETUP" lines read back from the saved asset. Rerunnable: the existing Blueprint is updated.
"""
import unreal

BP = "/Game/RogueRigs/Blueprints/Weapons/BP_ArcTurret"
MESH = "/Game/RogueRigs/Art/ArcTurret/SM_ArcTurret"
BODY = "ArcBodyMesh"
OLD_ORB = "ArcOrbMesh"
FLASH = {"orb_material_slot": "M_ArcTurretOrb", "orb_flash_parameter": "Flash", "orb_flash_peak": 1.0,
         "orb_flash_duration": 0.15}

lib = unreal.EditorAssetLibrary
bel = unreal.BlueprintEditorLibrary
sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
fl = unreal.SubobjectDataBlueprintFunctionLibrary


def log(msg):
    unreal.log("ARCSETUP " + msg)


def handles(bp):
    out = []
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        o = fl.get_object(fl.get_data(h))
        if o is not None:
            out.append((h, o))
    return out


def main():
    bp = lib.load_asset(BP)
    if bp is None:
        raise RuntimeError("BP_ArcTurret missing")
    hs = handles(bp)
    root = hs[0][0]
    body = next((o for h, o in hs if isinstance(o, unreal.StaticMeshComponent) and o.get_name().startswith(BODY)), None)
    old = [h for h, o in hs if isinstance(o, unreal.StaticMeshComponent) and o.get_name().startswith(OLD_ORB)]
    if body is None:
        raise RuntimeError("ArcBodyMesh missing")
    if old:
        n = sub.delete_subobjects(root, old, bp)
        log("removed {} placeholder orb component(s)".format(n))
    body.set_editor_property("static_mesh", lib.load_asset(MESH))
    body.set_editor_property("override_materials", [])
    body.set_editor_property("relative_scale3d", unreal.Vector(1.0, 1.0, 1.0))
    body.set_editor_property("relative_rotation", unreal.Rotator(0.0, 0.0, 0.0))
    body.set_editor_property("relative_location", unreal.Vector(0.0, 0.0, 0.0))
    body.set_collision_profile_name("NoCollision")
    body.set_editor_property("generate_overlap_events", False)
    body.set_editor_property("cast_shadow", False)
    bel.compile_blueprint(bp)
    cdo = unreal.get_default_object(bel.generated_class(bp))
    for name, value in FLASH.items():
        cdo.set_editor_property(name, value)
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)

    # Read back from the saved asset.
    bp = lib.load_asset(BP)
    cdo = unreal.get_default_object(bel.generated_class(bp))
    log("flash {}".format({n: cdo.get_editor_property(n) for n in FLASH}))
    for h, o in handles(bp):
        if isinstance(o, unreal.StaticMeshComponent):
            sm = o.get_editor_property("static_mesh")
            b = sm.get_bounding_box() if sm else None
            log("{} mesh {} slots {} overrides {} loc {} scale {} collision {} overlap {} shadow {} bounds {}".format(
                o.get_name(), sm.get_path_name() if sm else None,
                [s.get_editor_property("material_interface").get_name() for s in sm.get_editor_property("static_materials")] if sm else None,
                [m.get_path_name() for m in o.get_editor_property("override_materials") if m],
                o.get_editor_property("relative_location"), o.get_editor_property("relative_scale3d"),
                o.get_collision_profile_name(), o.get_editor_property("generate_overlap_events"),
                o.get_editor_property("cast_shadow"),
                "({:.1f},{:.1f},{:.1f})..({:.1f},{:.1f},{:.1f})".format(b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z) if b else None))
        elif isinstance(o, unreal.SceneComponent):
            log("{} ({}) loc {}".format(o.get_name(), o.get_class().get_name(), o.get_editor_property("relative_location")))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
