"""Flame turret Blueprint layer (task-602-02), headless, editor closed: `node Tools/unreal/ue.js py Tools/unreal/setup_flame_turret.py`.
- MI_GB_FlameTurretNozzle (child of the M_GreyBox parent of MI_GB_ArcTurretBody, orange) in /Game/RogueRigs/Materials/GreyBox/.
- BP_FlameTurret (parent ARRFlameTurret): FlameBaseMesh = engine Cube under Root, BASE_SIZE x BASE_SIZE x BASE_HEIGHT uu, grey
  MI_GB_ArcTurretBody; FlameNozzleMesh = engine Cylinder under HeadPivot, lying along +X (pitch -90), NOZZLE_DIAMETER x
  NOZZLE_LENGTH uu, its centre at NOZZLE_Z, from the yaw axis forward, orange MI_GB_FlameTurretNozzle; both NoCollision, no overlap
  events, no cast shadow (the turret blob shadow). Inherited Muzzle at the nozzle tip (NOZZLE_LENGTH, 0, NOZZLE_Z), the flame apex.
  FlameMaterial = M_FlamePuff (the flamethrower puffs, task-601).
- BP_FlameTurretLauncher (parent ARRFlameTurretLauncher): TurretClass = BP_FlameTurret.
- BP_Miner: WeaponCatalogue gains BP_FlameTurretLauncher (description as the native entry) when missing.
Prints "FLAMETURRETSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

GB = "/Game/RogueRigs/Materials/GreyBox"
BODY_MI = GB + "/MI_GB_ArcTurretBody"
NOZZLE_MI = "MI_GB_FlameTurretNozzle"
WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
TURRET = "BP_FlameTurret"
LAUNCHER = "BP_FlameTurretLauncher"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
FLAME_MAT = "/Game/RogueRigs/FX/M_FlamePuff"
CUBE = "/Engine/BasicShapes/Cube"
CYLINDER = "/Engine/BasicShapes/Cylinder"
BASE = "FlameBaseMesh"
NOZZLE = "FlameNozzleMesh"
BASE_SIZE = 56.0
BASE_HEIGHT = 44.0
NOZZLE_DIAMETER = 18.0
NOZZLE_LENGTH = 52.0
NOZZLE_Z = 50.0
ORANGE = (1.0, 0.32, 0.03)
DESCRIPTION = "Places a turret that turns its flame on the nearest robot."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary
sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
fl = unreal.SubobjectDataBlueprintFunctionLibrary


def log(msg):
    unreal.log("FLAMETURRETSETUP " + msg)


def nozzle_material():
    path = GB + "/" + NOZZLE_MI
    if lib.does_asset_exist(path):
        mi = lib.load_asset(path)
    else:
        mi = tools.create_asset(NOZZLE_MI, GB, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    ref = lib.load_asset(BODY_MI)
    mel.set_material_instance_parent(mi, ref.get_editor_property("parent"))
    names = [str(p.get_editor_property("parameter_info").get_editor_property("name")) for p in ref.get_editor_property("vector_parameter_values")]
    for name in names or ["BaseColor"]:
        mel.set_material_instance_vector_parameter_value(mi, name, unreal.LinearColor(ORANGE[0], ORANGE[1], ORANGE[2], 1.0))
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    return mi


def blueprint(name, parent_path):
    path = WEAPONS + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, parent_path))
    return tools.create_asset(name, WEAPONS, unreal.Blueprint, factory)


def handles(bp):
    """Name -> (handle, object) of the Blueprint's components (native ones included)."""
    found = {}
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        o = fl.get_object(fl.get_data(h))
        if o is not None:
            found[o.get_name()] = (h, o)
    return found


def find(found, prefix):
    for name, pair in found.items():
        if name.startswith(prefix):
            return pair
    return None


def mesh_component(bp, found, name, parent_prefix):
    pair = find(found, name)
    if pair:
        return pair[1]
    parent = find(found, parent_prefix)
    if parent is None:
        raise RuntimeError("parent {} missing in {}".format(parent_prefix, bp.get_name()))
    params = unreal.AddNewSubobjectParams(parent_handle=parent[0], new_class=unreal.StaticMeshComponent, blueprint_context=bp)
    h, fail = sub.add_new_subobject(params)
    if not fl.is_handle_valid(h):
        raise RuntimeError("add {} failed: {}".format(name, fail))
    sub.rename_subobject(h, unreal.Text(name))
    return fl.get_object(fl.get_data(h))


def dress(comp, mesh, material, location, rotation, scale):
    comp.set_editor_property("static_mesh", lib.load_asset(mesh))
    comp.set_editor_property("override_materials", [material])
    comp.set_editor_property("relative_location", location)
    comp.set_editor_property("relative_rotation", rotation)
    comp.set_editor_property("relative_scale3d", scale)
    comp.set_collision_profile_name("NoCollision")
    comp.set_editor_property("generate_overlap_events", False)
    comp.set_editor_property("cast_shadow", False)


def turret(nozzle_mi):
    bp = blueprint(TURRET, "/Script/RogueRigs.RRFlameTurret")
    found = handles(bp)
    base = mesh_component(bp, found, BASE, "Root")
    found = handles(bp)
    nozzle = mesh_component(bp, found, NOZZLE, "HeadPivot")
    body_mi = lib.load_asset(BODY_MI)
    # Engine cube and cylinder: 100 uu, pivot at the centre; the cylinder axis is Z, pitch -90 lays it along +X.
    dress(base, CUBE, body_mi, unreal.Vector(0.0, 0.0, BASE_HEIGHT / 2.0), unreal.Rotator(0.0, 0.0, 0.0),
          unreal.Vector(BASE_SIZE / 100.0, BASE_SIZE / 100.0, BASE_HEIGHT / 100.0))
    dress(nozzle, CYLINDER, nozzle_mi, unreal.Vector(NOZZLE_LENGTH / 2.0, 0.0, NOZZLE_Z), unreal.Rotator(roll=0.0, pitch=-90.0, yaw=0.0),
          unreal.Vector(NOZZLE_DIAMETER / 100.0, NOZZLE_DIAMETER / 100.0, NOZZLE_LENGTH / 100.0))
    muzzle = find(handles(bp), "Muzzle")
    if muzzle is None:
        raise RuntimeError("Muzzle missing")
    muzzle[1].set_editor_property("relative_location", unreal.Vector(NOZZLE_LENGTH, 0.0, NOZZLE_Z))
    cdo = unreal.get_default_object(bel.generated_class(bp))
    cdo.set_editor_property("FlameMaterial", lib.load_asset(FLAME_MAT))
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def main():
    nozzle_mi = nozzle_material()
    turret_bp = turret(nozzle_mi)
    turret_class = bel.generated_class(turret_bp)

    launcher_bp = blueprint(LAUNCHER, "/Script/RogueRigs.RRFlameTurretLauncher")
    launcher_class = bel.generated_class(launcher_bp)
    unreal.get_default_object(launcher_class).set_editor_property("TurretClass", turret_class)
    bel.compile_blueprint(launcher_bp)
    lib.save_loaded_asset(launcher_bp)

    miner_bp = lib.load_asset(MINER)
    miner = unreal.get_default_object(bel.generated_class(miner_bp))
    catalogue = list(miner.get_editor_property("WeaponCatalogue"))
    if not any(e.get_editor_property("WeaponClass") == launcher_class for e in catalogue):
        entry = unreal.RRWeaponCatalogueEntry()
        entry.set_editor_property("WeaponClass", launcher_class)
        entry.set_editor_property("Description", DESCRIPTION)
        catalogue.append(entry)
        miner.set_editor_property("WeaponCatalogue", catalogue)
        bel.compile_blueprint(miner_bp)
        lib.save_loaded_asset(miner_bp)

    # Read back from the saved assets.
    launcher = unreal.get_default_object(bel.generated_class(lib.load_asset(WEAPONS + "/" + LAUNCHER)))
    log("BP_FlameTurretLauncher TurretClass = {} StatsRowName = {}".format(launcher.get_editor_property("TurretClass").get_name(),
        launcher.get_editor_property("StatsRowName")))
    bp = lib.load_asset(WEAPONS + "/" + TURRET)
    log("BP_FlameTurret FlameMaterial = {}".format(unreal.get_default_object(bel.generated_class(bp)).get_editor_property("FlameMaterial").get_name()))
    for name, (h, o) in handles(bp).items():
        if isinstance(o, unreal.SceneComponent):
            parent = o.get_attach_parent()
            line = "{} parent {} loc {} rot {} scale {}".format(name, parent.get_name() if parent else "-", o.get_editor_property("relative_location"),
                o.get_editor_property("relative_rotation"), o.get_editor_property("relative_scale3d"))
            if isinstance(o, unreal.StaticMeshComponent) and o.get_editor_property("static_mesh"):
                line += " mesh {} mats {}".format(o.get_editor_property("static_mesh").get_name(),
                    [m.get_name() for m in o.get_editor_property("override_materials") if m])
            log(line)
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    mi = lib.load_asset(GB + "/" + NOZZLE_MI)
    for p in mi.get_editor_property("vector_parameter_values"):
        log("MI {} = {}".format(p.get_editor_property("parameter_info").get_editor_property("name"), p.get_editor_property("parameter_value")))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
