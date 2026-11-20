"""Elite colour preview of task-564 (temporary assets, deleted once the owner has picked).

Unreal Editor Python, headless, editor closed:

    node Tools/unreal/ue.js py Tools/unreal/elite_colour_preview.py

Creates in /Game/RogueRigs/Dev/ElitePreview/: one body instance per candidate colour (children of MI_Heavy_Body and
MI_Shooter_Body using the EliteTint parameters of M_RobotMeshy, see robot_elite_tint.py), a glowing shooter eye
instance, and BP_EliteColourPreview: an actor holding a regular heavy and the 3 heavy candidates (elite size 1.5, eye glow,
StripeGlow 8) in a back row, a regular shooter and the 3 shooter candidates (size 1.5, eye glow 60) in a front row.
Spawn it on the miner with `rr.Debug.SpawnNear /Game/RogueRigs/Dev/ElitePreview/BP_EliteColourPreview.BP_EliteColourPreview_C 0 0`
(the actor faces yaw 180, so local positions are the negated world offsets: heavies 330 uu above the miner on screen,
shooters 250 uu below; left to right: regular, candidate 1, 2, 3). Lines tagged ELITEPREVIEW.
"""

import unreal

TAG = "ELITEPREVIEW"
FOLDER = "/Game/RogueRigs/Dev/ElitePreview"
ROB = "/Game/RogueRigs/Materials/Robots"
MEL = unreal.MaterialEditingLibrary
TOOLS = unreal.AssetToolsHelpers.get_asset_tools()

HEAVY_MASK = ((0.0, -1.0, 1.0), 0.08, 0.152)    # steel blue texels, luminance of the texture blue (56, 110, 180)
SHOOTER_MASK = ((-1.0, 1.0, 0.0), 0.08, 0.357)  # acid green texels, luminance of the texture green (128, 176, 36)

# (asset name, kind, linear main colour, stripe tint)
CANDIDATES = [
    ("MI_EP_Heavy_GunmetalGold", "heavy", (0.035, 0.040, 0.048), (1.0, 0.75, 1.0)),
    ("MI_EP_Heavy_Bordeaux", "heavy", (0.16, 0.008, 0.025), (1.0, 1.0, 1.0)),
    ("MI_EP_Heavy_Anthracite", "heavy", (0.16, 0.17, 0.18), (1.0, 1.0, 1.0)),
    ("MI_EP_Shooter_Copper", "shooter", (0.479, 0.171, 0.033), (1.0, 1.0, 1.0)),
    ("MI_EP_Shooter_Carmine", "shooter", (0.30, 0.006, 0.015), (1.0, 1.0, 1.0)),
    ("MI_EP_Shooter_Gunmetal", "shooter", (0.12, 0.135, 0.155), (1.0, 1.0, 1.0)),
]


def log(msg):
    unreal.log_warning("{} {}".format(TAG, msg))


def make_mi(name, parent_path):
    path = "{}/{}".format(FOLDER, name)
    if unreal.EditorAssetLibrary.does_asset_exist(path):
        mi = unreal.load_asset(path)
    else:
        mi = TOOLS.create_asset(name, FOLDER, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    MEL.set_material_instance_parent(mi, unreal.load_asset(parent_path))
    return mi


def vec(mi, name, rgb):
    MEL.set_material_instance_vector_parameter_value(mi, name, unreal.LinearColor(rgb[0], rgb[1], rgb[2], 1.0))


def scal(mi, name, v):
    MEL.set_material_instance_scalar_parameter_value(mi, name, v)


def main():
    mis = {}
    for name, kind, colour, stripe in CANDIDATES:
        mi = make_mi(name, "{}/MI_{}_Body".format(ROB, "Heavy" if kind == "heavy" else "Shooter"))
        mask, bias, ref = HEAVY_MASK if kind == "heavy" else SHOOTER_MASK
        vec(mi, "EliteMainMask", mask)
        scal(mi, "EliteMainMaskBias", bias)
        scal(mi, "EliteMainRefLum", ref)
        vec(mi, "EliteMainColor", colour)
        scal(mi, "EliteMainAmount", 1.0)
        vec(mi, "EliteStripeTint", stripe)
        if kind == "heavy":
            scal(mi, "StripeGlow", 8.0)
        MEL.update_material_instance(mi)
        unreal.EditorAssetLibrary.save_loaded_asset(mi, False)
        mis[name] = mi
        log("instance {}".format(name))
    eye = make_mi("MI_EP_ShooterEyeGlow", "{}/MI_RobotEye_Shooter".format(ROB))
    scal(eye, "GlowAmount", 60.0)
    MEL.update_material_instance(eye)
    unreal.EditorAssetLibrary.save_loaded_asset(eye, False)

    heavy_mesh = unreal.load_asset("/Game/RogueRigs/Art/Heavy/SM_Heavy_Meshy_Anim")
    shooter_mesh = unreal.load_asset("/Game/RogueRigs/Art/Shooter/SM_Shooter_Meshy_Anim")
    heavy_body = unreal.load_asset("{}/MI_Heavy_Body".format(ROB))
    heavy_eye = unreal.load_asset("{}/MI_RobotEye_Heavy".format(ROB))
    heavy_eye_glow = unreal.load_asset("{}/MI_RobotEye_Heavy_Glow".format(ROB))
    shooter_body = unreal.load_asset("{}/MI_Shooter_Body".format(ROB))
    shooter_eye = unreal.load_asset("{}/MI_RobotEye_Shooter".format(ROB))

    # (component name, mesh, body, eye, scale, world offset from the miner)
    parts = [
        ("HeavyRegular", heavy_mesh, heavy_body, heavy_eye, 1.0, (330, -560)),
        ("HeavyGunmetalGold", heavy_mesh, mis["MI_EP_Heavy_GunmetalGold"], heavy_eye_glow, 1.5, (330, -160)),
        ("HeavyBordeaux", heavy_mesh, mis["MI_EP_Heavy_Bordeaux"], heavy_eye_glow, 1.5, (330, 240)),
        ("HeavyAnthracite", heavy_mesh, mis["MI_EP_Heavy_Anthracite"], heavy_eye_glow, 1.5, (330, 640)),
        ("ShooterRegular", shooter_mesh, shooter_body, shooter_eye, 1.0, (-250, -480)),
        ("ShooterCopper", shooter_mesh, mis["MI_EP_Shooter_Copper"], eye, 1.5, (-250, -120)),
        ("ShooterCarmine", shooter_mesh, mis["MI_EP_Shooter_Carmine"], eye, 1.5, (-250, 240)),
        ("ShooterGunmetal", shooter_mesh, mis["MI_EP_Shooter_Gunmetal"], eye, 1.5, (-250, 600)),
    ]

    bp_path = "{}/BP_EliteColourPreview".format(FOLDER)
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    lib = unreal.SubobjectDataBlueprintFunctionLibrary
    existing = {}
    if unreal.EditorAssetLibrary.does_asset_exist(bp_path):
        bp = unreal.load_asset(bp_path)
        for h in sub.k2_gather_subobject_data_for_blueprint(bp):
            obj = lib.get_object(lib.get_data(h))
            if obj:
                existing[str(lib.get_variable_name(lib.get_data(h)))] = obj
    else:
        factory = unreal.BlueprintFactory()
        factory.set_editor_property("parent_class", unreal.Actor)
        bp = TOOLS.create_asset("BP_EliteColourPreview", FOLDER, unreal.Blueprint, factory)
    root = sub.k2_gather_subobject_data_for_blueprint(bp)[0]
    for name, mesh, body, eyemat, scale, (wx, wy) in parts:
        if name in existing:
            comp = existing[name]
        else:
            params = unreal.AddNewSubobjectParams(parent_handle=root, new_class=unreal.StaticMeshComponent, blueprint_context=bp)
            handle, fail = sub.add_new_subobject(params)
            sub.rename_subobject(handle, unreal.Text(name))
            comp = lib.get_object(lib.get_data(handle))
        comp.set_editor_property("static_mesh", mesh)
        comp.set_editor_property("override_materials", [body, eyemat])
        comp.set_editor_property("relative_location", unreal.Vector(-wx, -wy, 0.0))
        comp.set_editor_property("relative_scale3d", unreal.Vector(scale, scale, scale))
        comp.set_collision_profile_name("NoCollision")
        log("component {} at local ({}, {}) scale {}".format(name, -wx, -wy, scale))
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    unreal.EditorAssetLibrary.save_loaded_asset(bp, False)
    log("saved {}".format(bp_path))


main()
