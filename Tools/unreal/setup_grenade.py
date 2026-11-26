"""Grenade Blueprint layer (task-598-02), headless, editor closed: `node Tools/unreal/ue.js py Tools/unreal/setup_grenade.py`.
- MI_GB_Grenade (child of M_GreyBox, player-side teal) in /Game/RogueRigs/Materials/GreyBox/.
- BP_GrenadeShell (parent ARRGrenadeShell): GrenadeMesh = engine Sphere under the root, 32 uu, MI_GB_Grenade, no collision, no shadow.
- BP_Grenade (parent ARRGrenadeWeapon): GrenadeClass = BP_GrenadeShell.
- BP_Miner: WeaponCatalogue gains BP_Grenade (description as the native entry) when missing.
Prints "GRENADESETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

GB = "/Game/RogueRigs/Materials/GreyBox"
BASE_MAT = GB + "/M_GreyBox"
REF_MI = GB + "/MI_GB_ArcTurretOrb"
MI_NAME = "MI_GB_Grenade"
WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
SHELL = "BP_GrenadeShell"
WEAPON = "BP_Grenade"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
SPHERE = "/Engine/BasicShapes/Sphere"
COMPONENT = "GrenadeMesh"
DIAMETER = 32.0
TEAL = (0.03, 0.42, 0.40)
DESCRIPTION = "Throws a grenade that blasts every robot around where it lands."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary


def log(msg):
    unreal.log("GRENADESETUP " + msg)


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
    log("reference vector params {}".format(names))
    for name in names or ["BaseColor"]:
        mel.set_material_instance_vector_parameter_value(mi, name, unreal.LinearColor(TEAL[0], TEAL[1], TEAL[2], 1.0))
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


def shell(mi):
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
    comp.set_editor_property("static_mesh", lib.load_asset(SPHERE))
    comp.set_editor_property("override_materials", [mi])
    s = DIAMETER / 100.0
    comp.set_editor_property("relative_scale3d", unreal.Vector(s, s, s))
    comp.set_editor_property("relative_location", unreal.Vector(0.0, 0.0, 0.0))
    comp.set_collision_profile_name("NoCollision")
    comp.set_editor_property("generate_overlap_events", False)
    comp.set_editor_property("cast_shadow", False)
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def main():
    mi = material()
    shell_bp = shell(mi)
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
    mi = lib.load_asset(GB + "/" + MI_NAME)
    for p in mi.get_editor_property("vector_parameter_values"):
        log("MI {} = {}".format(p.get_editor_property("parameter_info").get_editor_property("name"), p.get_editor_property("parameter_value")))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
