"""Flame turret Blueprint layer (task-602-02, body swapped task-610-02), headless, editor closed:
`node Tools/unreal/ue.js py Tools/unreal/setup_flame_turret.py`.
- BP_FlameTurret (parent ARRFlameTurret): FlameBaseMesh = SM_FlameTurretBase (owner Meshy flame turret legs and column, pivot on
  the yaw axis at the floor) under Root at the origin; FlameTopMesh = SM_FlameTurretTop (collar, body, orange tank, pipe, nozzle,
  pivot on the yaw axis at the junction) under HeadPivot at (0, 0, TOP_Z), so it turns in place on the column; both scale 1, mesh
  material M_FlameTurretBody (no override), NoCollision, no overlap events, no cast shadow (the turret blob shadow). The
  placeholder FlameNozzleMesh (engine cylinder) is removed. Inherited Muzzle at the nozzle tip MUZZLE (the flame apex; its Z is
  the turret ShotHeight 50). Meshes from Tools/unreal/import_flame_turret_mesh.py (task-610-01).
  FlameMaterial = M_FlamePuff (the flamethrower puffs, task-601).
- BP_FlameTurretLauncher (parent ARRFlameTurretLauncher): TurretClass = BP_FlameTurret.
- BP_Miner: WeaponCatalogue gains BP_FlameTurretLauncher (description as the native entry) when missing.
MI_GB_ArcTurretBody (grey, shared with the arc turret placeholder) and MI_GB_FlameTurretNozzle are no longer used here and are left
as they are. Prints "FLAMETURRETSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
TURRET = "BP_FlameTurret"
LAUNCHER = "BP_FlameTurretLauncher"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
FLAME_MAT = "/Game/RogueRigs/FX/M_FlamePuff"
ART = "/Game/RogueRigs/Art/FlameTurret"
BASE_MESH = ART + "/SM_FlameTurretBase"
TOP_MESH = ART + "/SM_FlameTurretTop"
BASE = "FlameBaseMesh"
TOP = "FlameTopMesh"
OLD_NOZZLE = "FlameNozzleMesh"
# From Art/Meshes/flame-turret/SM_FlameTurret.report.json (Unreal axes, Y flipped from Blender): junction height and nozzle tip.
TOP_Z = 28.79
MUZZLE = (44.79, 0.99, 50.0)
DESCRIPTION = "Places a turret that turns its flame on the nearest robot."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary
sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
fl = unreal.SubobjectDataBlueprintFunctionLibrary


def log(msg):
    unreal.log("FLAMETURRETSETUP " + msg)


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


def dress(comp, mesh, location):
    comp.set_editor_property("static_mesh", lib.load_asset(mesh))
    comp.set_editor_property("override_materials", [])
    comp.set_editor_property("relative_location", location)
    comp.set_editor_property("relative_rotation", unreal.Rotator(0.0, 0.0, 0.0))
    comp.set_editor_property("relative_scale3d", unreal.Vector(1.0, 1.0, 1.0))
    comp.set_collision_profile_name("NoCollision")
    comp.set_editor_property("generate_overlap_events", False)
    comp.set_editor_property("cast_shadow", False)


def turret():
    bp = blueprint(TURRET, "/Script/RogueRigs.RRFlameTurret")
    found = handles(bp)
    old = [h for name, (h, o) in found.items() if name.startswith(OLD_NOZZLE)]
    if old:
        n = sub.delete_subobjects(find(found, "Root")[0], old, bp)
        log("removed {} placeholder nozzle component(s)".format(n))
        found = handles(bp)
    base = mesh_component(bp, found, BASE, "Root")
    found = handles(bp)
    top = mesh_component(bp, found, TOP, "HeadPivot")
    dress(base, BASE_MESH, unreal.Vector(0.0, 0.0, 0.0))
    dress(top, TOP_MESH, unreal.Vector(0.0, 0.0, TOP_Z))
    muzzle = find(handles(bp), "Muzzle")
    if muzzle is None:
        raise RuntimeError("Muzzle missing")
    muzzle[1].set_editor_property("relative_location", unreal.Vector(*MUZZLE))
    cdo = unreal.get_default_object(bel.generated_class(bp))
    cdo.set_editor_property("FlameMaterial", lib.load_asset(FLAME_MAT))
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def main():
    turret_bp = turret()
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
                line += " material {} collision {} shadow {}".format(o.get_material(0).get_name() if o.get_material(0) else None,
                    o.get_collision_profile_name(), o.get_editor_property("cast_shadow"))
            log(line)
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    log("BP_FlameTurret ShotHeight = {}".format(unreal.get_default_object(bel.generated_class(bp)).get_editor_property("ShotHeight")))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
