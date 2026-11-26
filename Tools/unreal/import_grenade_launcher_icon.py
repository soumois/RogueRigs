"""Imports Art/UI/Icons/T_Icon_grenade_launcher.png as /Game/RogueRigs/UI/Icons/T_Icon_grenade_launcher (task-603-04), headless, editor closed:
`node Tools/unreal/ue.js py Tools/unreal/import_grenade_launcher_icon.py`. Texture settings copied from T_Icon_carbine (UI group, no mips).
Prints "ICONIMPORT" lines read back from the saved asset. Rerunnable (replaces the asset)."""
import os
import unreal

FOLDER = "/Game/RogueRigs/UI/Icons"
NAME = "T_Icon_grenade_launcher"
REF = FOLDER + "/T_Icon_carbine"
SOURCE = os.path.join(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()), "Art/UI/Icons/T_Icon_grenade_launcher.png")
KEPT = ("compression_settings", "mip_gen_settings", "filter", "srgb", "never_stream", "address_x", "address_y", "lod_group")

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
ref = lib.load_asset(REF)
for prop in KEPT:
    tex.set_editor_property(prop, ref.get_editor_property(prop))
lib.save_loaded_asset(tex)
tex = lib.load_asset(FOLDER + "/" + NAME)
unreal.log("ICONIMPORT {} {}x{} {}".format(tex.get_path_name(), tex.blueprint_get_size_x(), tex.blueprint_get_size_y(),
    ", ".join("{}={}".format(p, tex.get_editor_property(p)) for p in KEPT)))
