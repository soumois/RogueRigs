"""BP_EliteShell look of task-565: shell 1.5 x bigger and a long red ribbon trail.

Unreal Editor Python, headless, editor closed:

    node Tools/unreal/ue.js py Tools/unreal/elite_shell_trail.py

Idempotent. It
  - duplicates /Game/RogueRigs/FX/NS_OreTrail (ribbon, world space) to /Game/RogueRigs/FX/NS_EliteShellTrail when missing
    (colour, width and lifetime are set afterwards in the editor through the Niagara MCP toolset);
  - sets BP_EliteShell ShellMesh scale to 0.525 (1.5 x the earlier 0.35);
  - adds a NiagaraComponent TrailFX under ShellMesh (asset NS_EliteShellTrail, auto activate off, absolute scale 1, no
    shadow), activated by the OnLaunch event (graph written in the editor).
Each step prints a line tagged SHELLTRAIL.
"""

import unreal

TAG = "SHELLTRAIL"
BP_PATH = "/Game/RogueRigs/Blueprints/Enemies/BP_EliteShell"
SRC_NS = "/Game/RogueRigs/FX/NS_OreTrail"
NS_PATH = "/Game/RogueRigs/FX/NS_EliteShellTrail"
SHELL_SCALE = 0.525


def log(msg):
    unreal.log_warning("{} {}".format(TAG, msg))


def main():
    if not unreal.EditorAssetLibrary.does_asset_exist(NS_PATH):
        unreal.EditorAssetLibrary.duplicate_asset(SRC_NS, NS_PATH)
        unreal.EditorAssetLibrary.save_asset(NS_PATH, only_if_is_dirty=False)
        log("duplicated {} -> {}".format(SRC_NS, NS_PATH))
    ns = unreal.load_asset(NS_PATH)

    bp = unreal.load_asset(BP_PATH)
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    lib = unreal.SubobjectDataBlueprintFunctionLibrary
    handles = sub.k2_gather_subobject_data_for_blueprint(bp)
    by_name = {}
    for h in handles:
        o = lib.get_object(lib.get_data(h))
        if o:
            by_name[o.get_name().replace("_GEN_VARIABLE", "")] = (h, o)

    shell_h, shell = by_name["ShellMesh"]
    shell.set_editor_property("relative_scale3d", unreal.Vector(SHELL_SCALE, SHELL_SCALE, SHELL_SCALE))
    log("ShellMesh scale {}".format(SHELL_SCALE))

    if "TrailFX" in by_name:
        trail = by_name["TrailFX"][1]
    else:
        params = unreal.AddNewSubobjectParams()
        params.set_editor_property("parent_handle", shell_h)
        params.set_editor_property("new_class", unreal.NiagaraComponent)
        params.set_editor_property("blueprint_context", bp)
        new_h, fail = sub.add_new_subobject(params)
        if not unreal.SubobjectDataBlueprintFunctionLibrary.is_handle_valid(new_h):
            log("FAIL add TrailFX: {}".format(fail))
            return
        sub.rename_subobject(new_h, unreal.Text("TrailFX"))
        trail = lib.get_object(lib.get_data(new_h))
        log("added TrailFX under ShellMesh")
    trail.set_asset(ns)
    trail.set_editor_property("auto_activate", False)
    trail.set_editor_property("absolute_scale", True)
    trail.set_editor_property("relative_scale3d", unreal.Vector(1.0, 1.0, 1.0))
    trail.set_editor_property("cast_shadow", False)
    log("TrailFX asset {} auto activate off, absolute scale 1".format(ns.get_name()))

    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    unreal.EditorAssetLibrary.save_asset(BP_PATH, only_if_is_dirty=False)
    log("saved")


main()
