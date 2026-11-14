"""Special barrel marker (task-559-02), headless, editor closed:
    UnrealEditor-Cmd.exe <RogueRigs.uproject> -run=pythonscript -script="<abs path>/Tools/unreal/setup_special_barrel.py"
        -unattended -nopause -nosplash -stdout -FullStdOutLogOutput
- Imports Art/Meshes/special-barrel/SM_SpecialBarrelMarker.fbx (Tools/art/blender/special_barrel_marker.py) into
  /Game/RogueRigs/Art/SpecialBarrel/ (legacy FbxImportUI, no material import, combined mesh, replace existing).
- Material instances of M_ArmoredCrate (task-557) for the band and housing slots; the beacon slot gets the shared MI_ObjectiveBeacon.
- BP_ArenaGrid: SpecialBarrelMarkerMesh = SM_SpecialBarrelMarker (the grid draws it over each special barrel).
Prints "SPECIALBARRELSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC = os.path.join(ROOT, "Art", "Meshes", "special-barrel", "SM_SpecialBarrelMarker.fbx").replace("\\", "/")
ART = "/Game/RogueRigs/Art/SpecialBarrel"
NAME = "SM_SpecialBarrelMarker"
MESH = ART + "/" + NAME
PARENT_MAT = "/Game/RogueRigs/Art/ArmoredCrate/M_ArmoredCrate"
BEACON = "/Game/RogueRigs/Art/ArmoredCrate/MI_ObjectiveBeacon"
GRID = "/Game/RogueRigs/Blueprints/Terrain/BP_ArenaGrid"

# slot -> (instance name, base colour linear, metallic, roughness); flat paint, no emissive (the beacon is the shared instance)
SLOTS = {
    "band_blue": ("MI_SpecialBarrel_BandBlue", (0.014, 0.078, 0.69), 0.0, 0.6),
    "band_white": ("MI_SpecialBarrel_BandWhite", (0.80, 0.80, 0.78), 0.0, 0.6),
    "housing": ("MI_SpecialBarrel_Housing", (0.06, 0.065, 0.075), 0.1, 0.55),
}

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary

opts = unreal.FbxImportUI()
opts.set_editor_property("import_mesh", True)
opts.set_editor_property("import_materials", False)
opts.set_editor_property("import_textures", False)
opts.set_editor_property("import_as_skeletal", False)
opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
task = unreal.AssetImportTask()
task.set_editor_property("filename", SRC)
task.set_editor_property("destination_path", ART)
task.set_editor_property("destination_name", NAME)
task.set_editor_property("replace_existing", True)
task.set_editor_property("automated", True)
task.set_editor_property("save", True)
task.set_editor_property("options", opts)
tools.import_asset_tasks([task])
mesh = lib.load_asset(MESH)
if mesh is None:
    raise RuntimeError("SPECIALBARRELSETUP import failed: " + SRC)


def load_or_create_mi(name):
    path = ART + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    return tools.create_asset(name, ART, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())


parent = lib.load_asset(PARENT_MAT)
instances = {}
for slot, (name, base, metallic, rough) in SLOTS.items():
    mi = load_or_create_mi(name)
    mel.set_material_instance_parent(mi, parent)
    mel.set_material_instance_vector_parameter_value(mi, "BaseColor", unreal.LinearColor(base[0], base[1], base[2], 1.0))
    mel.set_material_instance_scalar_parameter_value(mi, "Metallic", metallic)
    mel.set_material_instance_scalar_parameter_value(mi, "Roughness", rough)
    mel.set_material_instance_scalar_parameter_value(mi, "EmissiveStrength", 0.0)
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    instances[slot] = mi
instances["beacon"] = lib.load_asset(BEACON)

for index, sm in enumerate(mesh.get_editor_property("static_materials")):
    slot = str(sm.get_editor_property("material_slot_name"))
    if slot in instances:
        mesh.set_material(index, instances[slot])
lib.save_loaded_asset(mesh)

grid_bp = lib.load_asset(GRID)
grid_cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(grid_bp))
grid_cdo.set_editor_property("SpecialBarrelMarkerMesh", mesh)
unreal.BlueprintEditorLibrary.compile_blueprint(grid_bp)
lib.save_loaded_asset(grid_bp)

# Read back
mesh = lib.load_asset(MESH)
b = mesh.get_bounding_box()
unreal.log("SPECIALBARRELSETUP {} min=({:.2f},{:.2f},{:.2f}) max=({:.2f},{:.2f},{:.2f}) tris={}".format(
    NAME, b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0)))
for sm in mesh.get_editor_property("static_materials"):
    mat = sm.get_editor_property("material_interface")
    unreal.log("SPECIALBARRELSETUP slot {} = {}".format(sm.get_editor_property("material_slot_name"), mat.get_path_name() if mat else None))
grid_cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(lib.load_asset(GRID)))
unreal.log("SPECIALBARRELSETUP BP_ArenaGrid SpecialBarrelMarkerMesh = {}".format(grid_cdo.get_editor_property("SpecialBarrelMarkerMesh")))
