"""Grenade Blueprint layer (task-598-02, mesh and tumble task-606-03), headless, editor closed:
`node Tools/unreal/ue.js py Tools/unreal/setup_grenade.py` (after Tools/unreal/import_grenade_mesh.py).
- BP_GrenadeShell (parent ARRGrenadeShell): GrenadeMesh = SM_Grenade (owner Meshy grenade, longest side 32 uu, pivot at its
  centre) with M_Grenade under the root, scale 1, no collision, no overlap events, no shadow; tumble on with the Q2 values
  (bTumble, TumbleSpeedMin 180, TumbleSpeedMax 360, TumbleAxisDrift 90 deg/s). The task-598 teal sphere material MI_GB_Grenade
  is no longer used and no longer written by this script.
- BP_Grenade (parent ARRGrenadeWeapon): GrenadeClass = BP_GrenadeShell.
- BP_Miner: WeaponCatalogue gains BP_Grenade (description as the native entry) when missing.
Prints "GRENADESETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
SHELL = "BP_GrenadeShell"
WEAPON = "BP_Grenade"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
MESH = "/Game/RogueRigs/Art/Grenade/SM_Grenade"
MESH_MAT = "/Game/RogueRigs/Art/Grenade/M_Grenade"
COMPONENT = "GrenadeMesh"
TUMBLE = {"tumble": True, "tumble_speed_min": 180.0, "tumble_speed_max": 360.0, "tumble_axis_drift": 90.0}
DESCRIPTION = "Throws a grenade that blasts every robot around where it lands."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
bel = unreal.BlueprintEditorLibrary


def log(msg):
    unreal.log("GRENADESETUP " + msg)


def blueprint(name, parent_path):
    path = WEAPONS + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, parent_path))
    return tools.create_asset(name, WEAPONS, unreal.Blueprint, factory)


def shell():
    bp = blueprint(SHELL, "/Script/RogueRigs.RRGrenadeShell")
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    fl = unreal.SubobjectDataBlueprintFunctionLibrary
    root = None
    comp = None
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        o = fl.get_object(fl.get_data(h))
        if o is None:
            continue
        if isinstance(o, unreal.StaticMeshComponent) and o.get_name().startswith(COMPONENT):
            comp = o
        elif isinstance(o, unreal.SceneComponent) and root is None:
            root = h
    if comp is None:
        params = unreal.AddNewSubobjectParams(parent_handle=root, new_class=unreal.StaticMeshComponent, blueprint_context=bp)
        h, fail = sub.add_new_subobject(params)
        if not fl.is_handle_valid(h):
            raise RuntimeError("add component failed: {}".format(fail))
        sub.rename_subobject(h, unreal.Text(COMPONENT))
        comp = fl.get_object(fl.get_data(h))
    comp.set_editor_property("static_mesh", lib.load_asset(MESH))
    comp.set_editor_property("override_materials", [lib.load_asset(MESH_MAT)])
    comp.set_editor_property("relative_scale3d", unreal.Vector(1.0, 1.0, 1.0))
    comp.set_editor_property("relative_rotation", unreal.Rotator(0.0, 0.0, 0.0))
    comp.set_editor_property("relative_location", unreal.Vector(0.0, 0.0, 0.0))
    comp.set_collision_profile_name("NoCollision")
    comp.set_editor_property("generate_overlap_events", False)
    comp.set_editor_property("cast_shadow", False)
    bel.compile_blueprint(bp)
    cdo = unreal.get_default_object(bel.generated_class(bp))
    for name, value in TUMBLE.items():
        cdo.set_editor_property(name, value)
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def main():
    shell_bp = shell()
    shell_class = bel.generated_class(shell_bp)

    weapon_bp = blueprint(WEAPON, "/Script/RogueRigs.RRGrenadeWeapon")
    weapon_class = bel.generated_class(weapon_bp)
    unreal.get_default_object(weapon_class).set_editor_property("GrenadeClass", shell_class)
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
    log("BP_Grenade GrenadeClass = {}".format(weapon.get_editor_property("GrenadeClass")))
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    shell_bp = lib.load_asset(WEAPONS + "/" + SHELL)
    shell_cdo = unreal.get_default_object(bel.generated_class(shell_bp))
    log("BP_GrenadeShell tumble {}".format({n: shell_cdo.get_editor_property(n) for n in TUMBLE}))
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    fl = unreal.SubobjectDataBlueprintFunctionLibrary
    for h in sub.k2_gather_subobject_data_for_blueprint(shell_bp):
        o = fl.get_object(fl.get_data(h))
        if isinstance(o, unreal.StaticMeshComponent):
            sm = o.get_editor_property("static_mesh")
            b = sm.get_bounding_box() if sm else None
            log("{} mesh {} materials {} scale {} collision {} overlap {} shadow {} bounds {}".format(
                o.get_name(), sm.get_path_name() if sm else None,
                [m.get_path_name() for m in o.get_editor_property("override_materials") if m],
                o.get_editor_property("relative_scale3d"), o.get_collision_profile_name(),
                o.get_editor_property("generate_overlap_events"), o.get_editor_property("cast_shadow"),
                "({:.1f},{:.1f},{:.1f})..({:.1f},{:.1f},{:.1f})".format(b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z) if b else None))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
