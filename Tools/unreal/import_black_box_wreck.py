"""Import the black box wreck mesh at true cm scale (task-558-02).

Headless, editor closed:
    UnrealEditor-Cmd.exe <RogueRigs.uproject> -run=pythonscript -script="<abs path>/Tools/unreal/import_black_box_wreck.py"
        -unattended -nopause -nosplash -stdout -FullStdOutLogOutput
Legacy FbxImportUI path (no material, no texture import, combined mesh), as import_extractor_meshes.py. An existing asset of
the same name is reimported over (replace_existing). Prints one "WRECKIMPORT" line with bounds, triangle count and slot names.
"""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "Art", "Meshes", "black-box-wreck", "SM_BlackBoxWreck.fbx").replace("\\", "/")
DEST = "/Game/RogueRigs/Art/BlackBoxWreck"
NAME = "SM_BlackBoxWreck"

opts = unreal.FbxImportUI()
opts.set_editor_property("import_mesh", True)
opts.set_editor_property("import_materials", False)
opts.set_editor_property("import_textures", False)
opts.set_editor_property("import_as_skeletal", False)
opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
task = unreal.AssetImportTask()
task.set_editor_property("filename", SRC)
task.set_editor_property("destination_path", DEST)
task.set_editor_property("destination_name", NAME)
task.set_editor_property("replace_existing", True)
task.set_editor_property("automated", True)
task.set_editor_property("save", True)
task.set_editor_property("options", opts)
unreal.AssetToolsHelpers.get_asset_tools().import_asset_tasks([task])

mesh = unreal.EditorAssetLibrary.load_asset(DEST + "/" + NAME)
if mesh is None:
    unreal.log_error("WRECKIMPORT failed: " + SRC)
else:
    b = mesh.get_bounding_box()
    slots = [str(m.get_editor_property("material_slot_name")) for m in mesh.get_editor_property("static_materials")]
    tris = mesh.get_num_triangles(0)
    unreal.EditorAssetLibrary.save_loaded_asset(mesh)
    unreal.log("WRECKIMPORT {} min=({:.2f},{:.2f},{:.2f}) max=({:.2f},{:.2f},{:.2f}) tris={} slots={}".format(
        NAME, b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, tris, slots))

