"""Homing SMG Blueprint layer (task-600-02), headless, editor closed: `node Tools/unreal/ue.js py Tools/unreal/setup_homing_smg.py`.
- BP_HomingSmgBullet: duplicate of BP_Projectile (keeps its BeginPlay trail spawn-point call, green laser look and impact burst),
  reparented to ARRHomingBullet; ShotMesh SHOT_SIZE uu, TrailMesh TRAIL_LENGTH x TRAIL_WIDTH uu behind it: a smaller, shorter
  player-green bullet than the rifle's, many of them in one salvo.
- MI_LockMarker (child of M_GroundRing, the heal ring material): player-side teal ring, Opacity MARKER_OPACITY.
- BP_LockMarker (parent ARRLockMarker): an engine Plane under Root, MARKER_DIAMETER uu at scale 1 (for a robot of the
  ARRLockMarker ReferenceRadius), MI_LockMarker. ARRHomingSmg places it at the robot's feet and scales it to the robot's hit radius.
- BP_HomingSmg (parent ARRHomingSmg): ProjectileClass = BP_HomingSmgBullet, LockMarkerClass = BP_LockMarker.
- BP_Miner: WeaponCatalogue gains BP_HomingSmg (description as the native entry) when missing.
Prints "SMGSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

FX = "/Game/RogueRigs/FX"
WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
SRC_BULLET = WEAPONS + "/BP_Projectile"
BULLET = "BP_HomingSmgBullet"
MARKER = "BP_LockMarker"
WEAPON = "BP_HomingSmg"
RING_MAT = FX + "/M_GroundRing"
MARKER_MI = "MI_LockMarker"
MARKER_COLOR = unreal.LinearColor(0.0, 0.85, 0.75, 1.0)
MARKER_OPACITY = 0.9
MARKER_DIAMETER = 150.0
SHOT_SIZE = 11.0
TRAIL_LENGTH = 110.0
TRAIL_WIDTH = 11.0
DESCRIPTION = "Locks onto the five nearest robots, then empties its magazine in one homing salvo."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary
sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
fl = unreal.SubobjectDataBlueprintFunctionLibrary


def log(msg):
    unreal.log("SMGSETUP " + msg)


def components(bp):
    return [(h, fl.get_object(fl.get_data(h))) for h in sub.k2_gather_subobject_data_for_blueprint(bp)]


def blueprint(name, parent_class_path):
    path = WEAPONS + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, parent_class_path))
    return tools.create_asset(name, WEAPONS, unreal.Blueprint, factory)


def bullet():
    path = WEAPONS + "/" + BULLET
    if not lib.does_asset_exist(path):
        lib.duplicate_asset(SRC_BULLET, path)
    bp = lib.load_asset(path)
    bel.reparent_blueprint(bp, unreal.load_class(None, "/Script/RogueRigs.RRHomingBullet"))
    shot = trail = None
    for _, o in components(bp):
        if isinstance(o, unreal.StaticMeshComponent):
            if o.get_name().startswith("ShotMesh"):
                shot = o
            elif o.get_name().startswith("TrailMesh"):
                trail = o
    if shot is None or trail is None:
        raise RuntimeError("ShotMesh or TrailMesh missing in " + path)
    # Engine sphere: 100 uu; engine plane: 100 x 100 uu.
    shot.set_editor_property("relative_scale3d", unreal.Vector(SHOT_SIZE / 100.0, SHOT_SIZE / 100.0, SHOT_SIZE / 100.0))
    trail.set_editor_property("relative_location", unreal.Vector(-TRAIL_LENGTH / 2.0, 0.0, 0.0))
    trail.set_editor_property("relative_scale3d", unreal.Vector(TRAIL_LENGTH / 100.0, TRAIL_WIDTH / 100.0, 1.0))
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def marker_material():
    path = FX + "/" + MARKER_MI
    if lib.does_asset_exist(path):
        mi = lib.load_asset(path)
    else:
        mi = tools.create_asset(MARKER_MI, FX, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(mi, lib.load_asset(RING_MAT))
    mel.set_material_instance_vector_parameter_value(mi, "Color", MARKER_COLOR)
    mel.set_material_instance_scalar_parameter_value(mi, "Opacity", MARKER_OPACITY)
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    return mi


def marker(mi):
    bp = blueprint(MARKER, "/Script/RogueRigs.RRLockMarker")
    mesh = None
    root_handle = None
    for h, o in components(bp):
        if isinstance(o, unreal.StaticMeshComponent) and o.get_name().startswith("Ring"):
            mesh = o
        if o is not None and o.get_name().startswith("Root"):
            root_handle = h
    if mesh is None:
        if root_handle is None:
            root_handle = sub.k2_gather_subobject_data_for_blueprint(bp)[0]
        params = unreal.AddNewSubobjectParams(parent_handle=root_handle, new_class=unreal.StaticMeshComponent, blueprint_context=bp)
        handle, fail = sub.add_new_subobject(params)
        sub.rename_subobject(handle, unreal.Text("Ring"))
        mesh = fl.get_object(fl.get_data(handle))
    mesh.set_editor_property("static_mesh", lib.load_asset("/Engine/BasicShapes/Plane"))
    mesh.set_editor_property("relative_scale3d", unreal.Vector(MARKER_DIAMETER / 100.0, MARKER_DIAMETER / 100.0, 1.0))
    mesh.set_editor_property("override_materials", [mi])
    mesh.set_editor_property("cast_shadow", False)
    mesh.set_collision_enabled(unreal.CollisionEnabled.NO_COLLISION)
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def main():
    bullet_class = bel.generated_class(bullet())
    marker_class = bel.generated_class(marker(marker_material()))

    weapon_bp = blueprint(WEAPON, "/Script/RogueRigs.RRHomingSmg")
    weapon_class = bel.generated_class(weapon_bp)
    cdo = unreal.get_default_object(weapon_class)
    cdo.set_editor_property("ProjectileClass", bullet_class)
    cdo.set_editor_property("LockMarkerClass", marker_class)
    bel.compile_blueprint(weapon_bp)
    lib.save_loaded_asset(weapon_bp)

    miner_bp = lib.load_asset(MINER)
    miner = unreal.get_default_object(bel.generated_class(miner_bp))
    catalogue = list(miner.get_editor_property("WeaponCatalogue"))
    if not any(e.get_editor_property("WeaponClass") == weapon_class for e in catalogue):
        entry = unreal.RRWeaponCatalogueEntry()
        entry.set_editor_property("WeaponClass", weapon_class)
        entry.set_editor_property("Description", DESCRIPTION)
        catalogue.append(entry)
        miner.set_editor_property("WeaponCatalogue", catalogue)
        bel.compile_blueprint(miner_bp)
        lib.save_loaded_asset(miner_bp)

    # Read back from the saved assets.
    weapon = unreal.get_default_object(bel.generated_class(lib.load_asset(WEAPONS + "/" + WEAPON)))
    log("BP_HomingSmg ProjectileClass = {} LockMarkerClass = {} StatsRowName = {}".format(
        weapon.get_editor_property("ProjectileClass").get_name(), weapon.get_editor_property("LockMarkerClass").get_name(),
        weapon.get_editor_property("StatsRowName")))
    for name in (BULLET, MARKER):
        for _, o in components(lib.load_asset(WEAPONS + "/" + name)):
            if isinstance(o, unreal.StaticMeshComponent):
                log("{} {} mesh {} loc {} scale {} mats {}".format(name, o.get_name(), o.get_editor_property("static_mesh").get_name(),
                    o.get_editor_property("relative_location"), o.get_editor_property("relative_scale3d"),
                    [m.get_name() for m in o.get_editor_property("override_materials") if m]))
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    log("done")


try:
    main()
except Exception as error:
    log("FAILED {}".format(error))
    raise
