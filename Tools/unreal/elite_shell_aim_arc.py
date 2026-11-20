"""BP_EliteShell aim arc of task-566: dotted red arc from the elite shooter to the danger circle centre.

Unreal Editor Python, headless, editor closed:

    node Tools/unreal/ue.js py Tools/unreal/elite_shell_aim_arc.py

Idempotent. It
  - sets BP_EliteShell AimArc (C++ instanced mesh, one instance per dot) to the engine Sphere with MI_GB_Laser (the red of
    the targeting laser and the robot shots, color-code);
  - makes sure the parent material of MI_GB_Laser allows instanced static meshes (usage flag), then saves it.
Each step prints a line tagged AIMARC.
"""

import unreal

TAG = "AIMARC"
BP_PATH = "/Game/RogueRigs/Blueprints/Enemies/BP_EliteShell"
MESH_PATH = "/Engine/BasicShapes/Sphere"
MAT_PATH = "/Game/RogueRigs/Materials/GreyBox/MI_GB_Laser"


def log(msg):
    unreal.log_warning("{} {}".format(TAG, msg))


def main():
    mesh = unreal.load_asset(MESH_PATH)
    mat = unreal.load_asset(MAT_PATH)

    base = mat.get_base_material()
    if not base.get_editor_property("used_with_instanced_static_meshes"):
        base.set_editor_property("used_with_instanced_static_meshes", True)
        unreal.MaterialEditingLibrary.recompile_material(base)
        unreal.EditorAssetLibrary.save_asset(base.get_path_name().split(".")[0], only_if_is_dirty=False)
        log("{} used with instanced static meshes".format(base.get_name()))
    else:
        log("{} already used with instanced static meshes".format(base.get_name()))

    bp = unreal.load_asset(BP_PATH)
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    lib = unreal.SubobjectDataBlueprintFunctionLibrary
    arc = None
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        o = lib.get_object(lib.get_data(h))
        if o and o.get_name().replace("_GEN_VARIABLE", "") == "AimArc":
            arc = o
    if arc is None:
        log("FAIL AimArc component not found (build the C++ first)")
        return
    arc.set_editor_property("static_mesh", mesh)
    arc.set_editor_property("override_materials", [mat])
    log("AimArc mesh {} material {}".format(mesh.get_name(), mat.get_name()))

    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    unreal.EditorAssetLibrary.save_asset(BP_PATH, only_if_is_dirty=False)
    log("saved")


main()
