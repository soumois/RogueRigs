"""Flamethrower Blueprint layer (task-601-02), headless, editor closed: `node Tools/unreal/ue.js py Tools/unreal/setup_flamethrower.py`.
- M_FlamePuff: unlit translucent material of the placeholder flame puffs (URRFlameLookComponent instances, used with instanced static
  meshes). Per-instance custom data 0 = the puff age share t (0 at the cone apex, 1 at its end): colour yellow (t 0) to orange (t 0.5)
  to red (t 1), times EMISSIVE; opacity OPACITY x (1 - FADE x t^2). Cartoon flat colour, no texture.
- BP_Flamethrower (parent ARRFlamethrower): FlameMaterial = M_FlamePuff.
- BP_Miner: WeaponCatalogue gains BP_Flamethrower (description as the native entry) when missing.
Prints "FLAMESETUP" lines read back from the saved assets. Rerunnable: the material is made again, the other assets updated.
"""
import unreal

FX = "/Game/RogueRigs/FX"
WEAPONS = "/Game/RogueRigs/Blueprints/Weapons"
MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
MATERIAL = "M_FlamePuff"
WEAPON = "BP_Flamethrower"
YELLOW = unreal.LinearColor(1.0, 0.7, 0.1, 1.0)
ORANGE = unreal.LinearColor(1.0, 0.3, 0.02, 1.0)
RED = unreal.LinearColor(0.75, 0.06, 0.01, 1.0)
EMISSIVE = 1.2
OPACITY = 0.9
FADE = 0.55
DESCRIPTION = "Sprays a short cone of flame that scorches every robot in front of you."

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary


def log(msg):
    unreal.log("FLAMESETUP " + msg)


def expr(mat, cls, x, y):
    return mel.create_material_expression(mat, cls, x, y)


def color(mat, value, x, y):
    node = expr(mat, unreal.MaterialExpressionConstant3Vector, x, y)
    node.set_editor_property("constant", value)
    return node


def scalar_op(mat, cls, value, x, y):
    node = expr(mat, cls, x, y)
    node.set_editor_property("const_b", value)
    return node


def material():
    path = FX + "/" + MATERIAL
    if lib.does_asset_exist(path):
        # A clean graph: delete_all_material_expressions leaves nodes behind, so the material is made again (BP_Flamethrower is set below).
        lib.delete_asset(path)
    mat = tools.create_asset(MATERIAL, FX, unreal.Material, unreal.MaterialFactoryNew())
    mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    mat.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    mat.set_editor_property("used_with_instanced_static_meshes", True)
    mat.set_editor_property("two_sided", False)

    age = expr(mat, unreal.MaterialExpressionPerInstanceCustomData, -1200, 0)
    age.set_editor_property("data_index", 0)
    # a = saturate(2t), b = saturate(2t - 1)
    twice = scalar_op(mat, unreal.MaterialExpressionMultiply, 2.0, -1000, 0)
    mel.connect_material_expressions(age, "", twice, "A")
    a = expr(mat, unreal.MaterialExpressionSaturate, -850, -60)
    mel.connect_material_expressions(twice, "", a, "")
    minus = scalar_op(mat, unreal.MaterialExpressionSubtract, 1.0, -850, 60)
    mel.connect_material_expressions(twice, "", minus, "A")
    b = expr(mat, unreal.MaterialExpressionSaturate, -700, 60)
    mel.connect_material_expressions(minus, "", b, "")

    lerp1 = expr(mat, unreal.MaterialExpressionLinearInterpolate, -550, -200)
    mel.connect_material_expressions(color(mat, YELLOW, -800, -320), "", lerp1, "A")
    mel.connect_material_expressions(color(mat, ORANGE, -800, -220), "", lerp1, "B")
    mel.connect_material_expressions(a, "", lerp1, "Alpha")
    lerp2 = expr(mat, unreal.MaterialExpressionLinearInterpolate, -350, -150)
    mel.connect_material_expressions(lerp1, "", lerp2, "A")
    mel.connect_material_expressions(color(mat, RED, -550, -80), "", lerp2, "B")
    mel.connect_material_expressions(b, "", lerp2, "Alpha")
    glow = scalar_op(mat, unreal.MaterialExpressionMultiply, EMISSIVE, -150, -150)
    mel.connect_material_expressions(lerp2, "", glow, "A")
    mel.connect_material_property(glow, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)

    # Opacity: OPACITY x (1 - FADE x t^2)
    square = expr(mat, unreal.MaterialExpressionMultiply, -1000, 250)
    mel.connect_material_expressions(age, "", square, "A")
    mel.connect_material_expressions(age, "", square, "B")
    faded = scalar_op(mat, unreal.MaterialExpressionMultiply, FADE, -850, 250)
    mel.connect_material_expressions(square, "", faded, "A")
    one_minus = expr(mat, unreal.MaterialExpressionOneMinus, -700, 250)
    mel.connect_material_expressions(faded, "", one_minus, "")
    opacity = scalar_op(mat, unreal.MaterialExpressionMultiply, OPACITY, -550, 250)
    mel.connect_material_expressions(one_minus, "", opacity, "A")
    mel.connect_material_property(opacity, "", unreal.MaterialProperty.MP_OPACITY)

    mel.recompile_material(mat)
    lib.save_loaded_asset(mat)
    return mat


def blueprint(name, parent_class_path):
    path = WEAPONS + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, parent_class_path))
    return tools.create_asset(name, WEAPONS, unreal.Blueprint, factory)


def main():
    mat = material()
    weapon_bp = blueprint(WEAPON, "/Script/RogueRigs.RRFlamethrower")
    weapon_class = bel.generated_class(weapon_bp)
    cdo = unreal.get_default_object(weapon_class)
    cdo.set_editor_property("FlameMaterial", mat)
    bel.compile_blueprint(weapon_bp)
    lib.save_loaded_asset(weapon_bp)

    miner_bp = lib.load_asset(MINER)
    miner = unreal.get_default_object(bel.generated_class(miner_bp))
    catalogue = list(miner.get_editor_property("WeaponCatalogue"))
    mine = [e for e in catalogue if e.get_editor_property("WeaponClass") == weapon_class]
    if mine and str(mine[0].get_editor_property("Description")) != DESCRIPTION:
        mine[0].set_editor_property("Description", DESCRIPTION)
        miner.set_editor_property("WeaponCatalogue", catalogue)
        bel.compile_blueprint(miner_bp)
        lib.save_loaded_asset(miner_bp)
    if not mine:
        entry = unreal.RRWeaponCatalogueEntry()
        entry.set_editor_property("WeaponClass", weapon_class)
        entry.set_editor_property("Description", DESCRIPTION)
        catalogue.append(entry)
        miner.set_editor_property("WeaponCatalogue", catalogue)
        bel.compile_blueprint(miner_bp)
        lib.save_loaded_asset(miner_bp)

    # Read back from the saved assets.
    mat = lib.load_asset(FX + "/" + MATERIAL)
    log("M_FlamePuff shading {} blend {} ISM {} expressions {}".format(mat.get_editor_property("shading_model"),
        mat.get_editor_property("blend_mode"), mat.get_editor_property("used_with_instanced_static_meshes"),
        mel.get_num_material_expressions(mat)))
    weapon = unreal.get_default_object(bel.generated_class(lib.load_asset(WEAPONS + "/" + WEAPON)))
    log("BP_Flamethrower FlameMaterial = {} StatsRowName = {}".format(weapon.get_editor_property("FlameMaterial").get_name(),
        weapon.get_editor_property("StatsRowName")))
    miner = unreal.get_default_object(bel.generated_class(lib.load_asset(MINER)))
    for e in miner.get_editor_property("WeaponCatalogue"):
        log("catalogue {} : {}".format(e.get_editor_property("WeaponClass").get_name(), e.get_editor_property("Description")))
    log("done")


try:
    main()
except Exception as error:
    log("FAILED {}".format(error))
    raise
