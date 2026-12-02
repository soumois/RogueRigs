"""Orbit drones Blueprint layer (task-604-02, look task-621-02), headless, editor closed:
`node Tools/unreal/ue.js py Tools/unreal/setup_orbit_drones.py`.
- BP_OrbitDrones (parent ARROrbitDrones): DroneMesh = SM_OrbitDrone (owner Meshy robot, task-621: largest width seen from
  above 60 uu = twice the touch radius 30, front on +X, pivot at its centre; Tools/unreal/import_orbit_drone_mesh.py),
  DroneMaterial = M_OrbitDrone (Meshy texture as delivered), DroneScale 1 (the mesh is already at size). The C++ yaws each
  drone so +X points along the orbit, no collision, no cast shadow. The white placeholder disc (engine Sphere, task-604,
  MI_GB_OrbitDrone) is no longer used.
- BP_Miner: WeaponCatalogue gains BP_OrbitDrones (description as the native entry) when missing.
Prints "ODSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
WEAPON = "BP_OrbitDrones"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
DRONE_MESH = "/Game/RogueRigs/Art/OrbitDrone/SM_OrbitDrone"
DRONE_MAT = "/Game/RogueRigs/Art/OrbitDrone/M_OrbitDrone"
DESCRIPTION = "Three drones circle you and strike every robot they touch."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
bel = unreal.BlueprintEditorLibrary


def log(msg):
    unreal.log("ODSETUP " + msg)


def blueprint(name, parent_path):
    path = WEAPONS + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, parent_path))
    return tools.create_asset(name, WEAPONS, unreal.Blueprint, factory)


def main():
    mesh = lib.load_asset(DRONE_MESH)
    mat = lib.load_asset(DRONE_MAT)
    if mesh is None or mat is None:
        raise RuntimeError("run Tools/unreal/import_orbit_drone_mesh.py first")
    weapon_bp = blueprint(WEAPON, "/Script/RogueRigs.RROrbitDrones")
    weapon_class = bel.generated_class(weapon_bp)
    cdo = unreal.get_default_object(weapon_class)
    cdo.set_editor_property("DroneMesh", mesh)
    cdo.set_editor_property("DroneMaterial", mat)
    cdo.set_editor_property("DroneScale", unreal.Vector(1.0, 1.0, 1.0))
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
    for prop in ("DroneMesh", "DroneMaterial", "DroneScale", "OrbitPeriod", "TouchRadius", "DroneHeight"):
        log("BP_OrbitDrones {} = {}".format(prop, weapon.get_editor_property(prop)))
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
