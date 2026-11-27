"""Reimports Art/UI/Icons/T_Icon_turret_launcher.png over /Game/RogueRigs/UI/Icons/T_Icon_turret_launcher (task-605-02), headless, editor closed:
`node Tools/unreal/ue.js py Tools/unreal/reimport_turret_launcher_icon.py`. Records the texture settings before the import and writes them back.
Prints "ICONIMPORT" lines read back from the saved asset. Rerunnable (replaces the asset in place)."""
import os
import unreal

FOLDER = "/Game/RogueRigs/UI/Icons"
NAME = "T_Icon_turret_launcher"
SOURCE = os.path.join(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()), "Art/UI/Icons/T_Icon_turret_launcher.png")
KEPT = ("compression_settings", "mip_gen_settings", "filter", "srgb", "never_stream", "address_x", "address_y", "lod_group")

lib = unreal.EditorAssetLibrary
tex = lib.load_asset(FOLDER + "/" + NAME)
before = {p: tex.get_editor_property(p) for p in KEPT}
unreal.log("ICONIMPORT before {}x{} {}".format(tex.blueprint_get_size_x(), tex.blueprint_get_size_y(), before))
task = unreal.AssetImportTask()
task.set_editor_property("filename", SOURCE)
task.set_editor_property("destination_path", FOLDER)
task.set_editor_property("destination_name", NAME)
task.set_editor_property("replace_existing", True)
task.set_editor_property("automated", True)
task.set_editor_property("save", False)
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])
tex = lib.load_asset(FOLDER + "/" + NAME)
for prop, value in before.items():
    tex.set_editor_property(prop, value)
lib.save_loaded_asset(tex)
tex = lib.load_asset(FOLDER + "/" + NAME)
unreal.log("ICONIMPORT {} {}x{} {}".format(tex.get_path_name(), tex.blueprint_get_size_x(), tex.blueprint_get_size_y(),
    ", ".join("{}={}".format(p, tex.get_editor_property(p)) for p in KEPT)))
