"""Orbit drones Blueprint layer (task-604-02), headless, editor closed: `node Tools/unreal/ue.js py Tools/unreal/setup_orbit_drones.py`.
Simple-shape placeholder drones, player-side white (as the grenade launcher shell, task-603-02).
- MI_GB_OrbitDrone (child of M_GreyBox, player-side white) in /Game/RogueRigs/Materials/GreyBox/.
- BP_OrbitDrones (parent ARROrbitDrones): DroneMesh = engine Sphere flattened to a 60 x 60 x 24 uu disc (60 uu = twice the touch
  radius 30), DroneMaterial = MI_GB_OrbitDrone.
- BP_Miner: WeaponCatalogue gains BP_OrbitDrones (description as the native entry) when missing.
Prints "ODSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

GB = "/Game/RogueRigs/Materials/GreyBox"
BASE_MAT = GB + "/M_GreyBox"
REF_MI = GB + "/MI_GB_ArcTurretOrb"
MI_NAME = "MI_GB_OrbitDrone"
WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
WEAPON = "BP_OrbitDrones"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
SPHERE = "/Engine/BasicShapes/Sphere"
SIZE = (60.0, 60.0, 24.0)
WHITE = (0.80, 0.80, 0.76)
DESCRIPTION = "Three drones circle you and strike every robot they touch."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary


def log(msg):
    unreal.log("ODSETUP " + msg)


def material():
    path = GB + "/" + MI_NAME
    if lib.does_asset_exist(path):
        mi = lib.load_asset(path)
    else:
        mi = tools.create_asset(MI_NAME, GB, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    ref = lib.load_asset(REF_MI)
    parent = ref.get_editor_property("parent") if ref else lib.load_asset(BASE_MAT)
    mel.set_material_instance_parent(mi, parent)
    names = []
    if ref:
        for p in ref.get_editor_property("vector_parameter_values"):
            names.append(str(p.get_editor_property("parameter_info").get_editor_property("name")))
    for name in names or ["BaseColor"]:
        mel.set_material_instance_vector_parameter_value(mi, name, unreal.LinearColor(WHITE[0], WHITE[1], WHITE[2], 1.0))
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


def main():
    mi = material()
    weapon_bp = blueprint(WEAPON, "/Script/RogueRigs.RROrbitDrones")
    weapon_class = bel.generated_class(weapon_bp)
    cdo = unreal.get_default_object(weapon_class)
    cdo.set_editor_property("DroneMesh", lib.load_asset(SPHERE))
    cdo.set_editor_property("DroneMaterial", mi)
    cdo.set_editor_property("DroneScale", unreal.Vector(SIZE[0] / 100.0, SIZE[1] / 100.0, SIZE[2] / 100.0))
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
