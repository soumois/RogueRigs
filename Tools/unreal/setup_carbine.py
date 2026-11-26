"""Carbine Blueprint layer (task-599-02), headless, editor closed: `node Tools/unreal/ue.js py Tools/unreal/setup_carbine.py`.
- MI_CarbineShot (child of M_PlayerLaserShot, Glow x GLOW_SHOT) and MI_CarbineShotTrail (child of M_PlayerShotTrail, Glow x GLOW_TRAIL)
  in /Game/RogueRigs/FX/: the same player laser green, brighter.
- BP_CarbineBullet: duplicate of BP_Projectile (keeps its BeginPlay trail spawn-point call and green impact burst), reparented to
  ARRCarbineBullet; ShotMesh stretched to a SHOT_LENGTH x SHOT_WIDTH uu streak, TrailMesh TRAIL_LENGTH x TRAIL_WIDTH uu behind it,
  both with the brighter instances: a longer, brighter tracer than the rifle bullet.
- BP_Carbine (parent ARRCarbine): ProjectileClass = BP_CarbineBullet.
- BP_Miner: WeaponCatalogue gains BP_Carbine (description as the native entry) when missing.
Prints "CARBINESETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

FX = "/Game/RogueRigs/FX"
WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
SRC_BULLET = WEAPONS + "/BP_Projectile"
BULLET = "BP_CarbineBullet"
WEAPON = "BP_Carbine"
SHOT_MAT = FX + "/M_PlayerLaserShot"
TRAIL_MAT = FX + "/M_PlayerShotTrail"
SHOT_MI = "MI_CarbineShot"
TRAIL_MI = "MI_CarbineShotTrail"
GLOW_SHOT = 2.0
GLOW_TRAIL = 2.0
SHOT_LENGTH = 48.0
SHOT_WIDTH = 20.0
TRAIL_LENGTH = 360.0
TRAIL_WIDTH = 20.0
DESCRIPTION = "Slow heavy rounds that punch through a whole line of robots."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary


def log(msg):
    unreal.log("CARBINESETUP " + msg)


def instance(name, parent_path, glow_factor):
    path = FX + "/" + name
    if lib.does_asset_exist(path):
        mi = lib.load_asset(path)
    else:
        mi = tools.create_asset(name, FX, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    parent = lib.load_asset(parent_path)
    mel.set_material_instance_parent(mi, parent)
    base = mel.get_material_default_scalar_parameter_value(parent, "Glow")
    mel.set_material_instance_scalar_parameter_value(mi, "Glow", base * glow_factor)
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    log("{} Glow {} -> {}".format(name, base, base * glow_factor))
    return mi


def bullet(shot_mi, trail_mi):
    path = WEAPONS + "/" + BULLET
    if not lib.does_asset_exist(path):
        lib.duplicate_asset(SRC_BULLET, path)
    bp = lib.load_asset(path)
    bel.reparent_blueprint(bp, unreal.load_class(None, "/Script/RogueRigs.RRCarbineBullet"))
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    fl = unreal.SubobjectDataBlueprintFunctionLibrary
    shot = trail = None
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        o = fl.get_object(fl.get_data(h))
        if isinstance(o, unreal.StaticMeshComponent):
            if o.get_name().startswith("ShotMesh"):
                shot = o
            elif o.get_name().startswith("TrailMesh"):
                trail = o
    if shot is None or trail is None:
        raise RuntimeError("ShotMesh or TrailMesh missing in " + path)
    # Engine sphere: 100 uu; engine plane: 100 x 100 uu.
    shot.set_editor_property("relative_scale3d", unreal.Vector(SHOT_LENGTH / 100.0, SHOT_WIDTH / 100.0, SHOT_WIDTH / 100.0))
    shot.set_editor_property("override_materials", [shot_mi])
    trail.set_editor_property("relative_location", unreal.Vector(-TRAIL_LENGTH / 2.0, 0.0, 0.0))
    trail.set_editor_property("relative_scale3d", unreal.Vector(TRAIL_LENGTH / 100.0, TRAIL_WIDTH / 100.0, 1.0))
    trail.set_editor_property("override_materials", [trail_mi])
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    return bp


def main():
    shot_mi = instance(SHOT_MI, SHOT_MAT, GLOW_SHOT)
    trail_mi = instance(TRAIL_MI, TRAIL_MAT, GLOW_TRAIL)
    bullet_bp = bullet(shot_mi, trail_mi)
    bullet_class = bel.generated_class(bullet_bp)

    path = WEAPONS + "/" + WEAPON
    if lib.does_asset_exist(path):
        weapon_bp = lib.load_asset(path)
    else:
        factory = unreal.BlueprintFactory()
        factory.set_editor_property("parent_class", unreal.load_class(None, "/Script/RogueRigs.RRCarbine"))
        weapon_bp = tools.create_asset(WEAPON, WEAPONS, unreal.Blueprint, factory)
    weapon_class = bel.generated_class(weapon_bp)
    unreal.get_default_object(weapon_class).set_editor_property("ProjectileClass", bullet_class)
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
    weapon = unreal.get_default_object(bel.generated_class(lib.load_asset(path)))
    log("BP_Carbine ProjectileClass = {} StatsRowName = {}".format(weapon.get_editor_property("ProjectileClass").get_name(), weapon.get_editor_property("StatsRowName")))
    bp = lib.load_asset(WEAPONS + "/" + BULLET)
    log("BP_CarbineBullet parent = {}".format(unreal.get_default_object(bel.generated_class(bp)).get_class().get_super_class().get_name() if hasattr(unreal.Class, "get_super_class") else "n/a"))
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    fl = unreal.SubobjectDataBlueprintFunctionLibrary
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        o = fl.get_object(fl.get_data(h))
        if isinstance(o, unreal.StaticMeshComponent):
            log("{} loc {} scale {} mats {}".format(o.get_name(), o.get_editor_property("relative_location"), o.get_editor_property("relative_scale3d"),
                [m.get_name() for m in o.get_editor_property("override_materials") if m]))
    log("impact {}".format(unreal.get_default_object(bel.generated_class(bp)).get_editor_property("ImpactSparkSystem").get_name()))
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
