"""Imports the owner crosshair (task-617, owner-supplied 2026-11-27) Art/Source/aim-indicator/owner-crosshair-2026-11-27.png as
/Game/RogueRigs/FX/T_GroundAimCrosshair, the texture of the ground aim marker (M_GroundAimZone, Shape 2).

Run headless, editor closed:  node Tools/unreal/ue.js py Tools/unreal/import_ground_aim_crosshair.py
Rerunnable (replaces the asset). The image is imported unchanged; black becomes transparent in the material (brightness as opacity).
Settings: sRGB colour, default compression, mips from the World group (the marker is seen small and from above), clamp addressing
(no wrap of the bar tips at the edges). Prints "CROSSHAIRIMPORT" lines read back from the saved asset.
"""
import os
import unreal

TAG = "CROSSHAIRIMPORT"
FOLDER = "/Game/RogueRigs/FX"
NAME = "T_GroundAimCrosshair"
SOURCE = os.path.join(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()),
                      "Art/Source/aim-indicator/owner-crosshair-2026-11-27.png")
SETTINGS = (
    ("srgb", True),
    ("compression_settings", unreal.TextureCompressionSettings.TC_DEFAULT),
    ("lod_group", unreal.TextureGroup.TEXTUREGROUP_WORLD),
    ("address_x", unreal.TextureAddress.TA_CLAMP),
    ("address_y", unreal.TextureAddress.TA_CLAMP),
)


def run():
    if not os.path.isfile(SOURCE):
        raise RuntimeError("missing source " + SOURCE)
    lib = unreal.EditorAssetLibrary
    task = unreal.AssetImportTask()
    task.set_editor_property("filename", SOURCE)
    task.set_editor_property("destination_path", FOLDER)
    task.set_editor_property("destination_name", NAME)
    task.set_editor_property("replace_existing", True)
    task.set_editor_property("automated", True)
    task.set_editor_property("save", False)
    unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
    tex = lib.load_asset(FOLDER + "/" + NAME)
    if not tex:
        raise RuntimeError("import failed " + SOURCE)
    for prop, value in SETTINGS:
        tex.set_editor_property(prop, value)
    if not lib.save_loaded_asset(tex, only_if_is_dirty=False):
        raise RuntimeError("save failed")
    tex = lib.load_asset(FOLDER + "/" + NAME)
    unreal.log_warning("{} {} {}x{} {}".format(TAG, tex.get_path_name(), tex.blueprint_get_size_x(), tex.blueprint_get_size_y(),
                                               ", ".join("{}={}".format(p, tex.get_editor_property(p)) for p, _ in SETTINGS)))


try:
    run()
    unreal.log_warning(TAG + " done")
except Exception as exc:
    unreal.log_warning("{} error {}".format(TAG, exc))
    raise
