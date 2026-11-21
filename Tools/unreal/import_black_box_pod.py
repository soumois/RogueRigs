"""Black box pod (task-577-04/05), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_black_box_pod.py
- Imports Art/Meshes/black-box/SM_BlackBoxPod.fbx (Tools/art/blender/black_box_meshy.py, slots body, lamp, chip) and
  T_BlackBoxPod_BaseColor.png into /Game/RogueRigs/Art/BlackBox/ (no material import, combined mesh, replace existing).
- M_BlackBoxPod (created once, kept on rerun): base colour = the texture, Roughness and Metallic parameters, emissive =
  EmissiveColor x EmissiveStrength (black x 0 at rest): the parameters ARRBlackBox sets for its white hit flash.
- Lamp slot: MI_ObjectiveBeacon itself (the shared blinking white beacon of secondary objective items).
- MI_BlackBoxPod_Chip: instance of M_ArmoredCrate with the blink of MI_ObjectiveBeacon in magenta (the data slots blink magenta,
  owner 2026-11-21 via the main session default, provisional).
Prints "BLACKBOXPOD" lines read back from the saved assets. Rerunnable."""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC_DIR = os.path.join(ROOT, "Art", "Meshes", "black-box").replace("\\", "/")
ART = "/Game/RogueRigs/Art/BlackBox"
MESH = ART + "/SM_BlackBoxPod"
TEX = ART + "/T_BlackBoxPod_BaseColor"
MAT = ART + "/M_BlackBoxPod"
CHIP = ART + "/MI_BlackBoxPod_Chip"
CRATE = "/Game/RogueRigs/Art/ArmoredCrate/M_ArmoredCrate"
BEACON = "/Game/RogueRigs/Art/ArmoredCrate/MI_ObjectiveBeacon"
TAG = "BLACKBOXPOD"
CHIP_EMISSIVE = (1.0, 0.03, 0.62)  # the magenta of MI_BlackBox_Chip (old wreck)
CHIP_STRENGTH = 6.0

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def log(msg):
    unreal.log(TAG + " " + msg)


def run_import(filename, name, options=None):
    task = unreal.AssetImportTask()
    task.set_editor_property("filename", filename)
    task.set_editor_property("destination_path", ART)
    task.set_editor_property("destination_name", name)
    task.set_editor_property("replace_existing", True)
    task.set_editor_property("automated", True)
    task.set_editor_property("save", True)
    if options is not None:
        task.set_editor_property("options", options)
    tools.import_asset_tasks([task])


run_import(SRC_DIR + "/T_BlackBoxPod_BaseColor.png", "T_BlackBoxPod_BaseColor")
opts = unreal.FbxImportUI()
opts.set_editor_property("import_mesh", True)
opts.set_editor_property("import_materials", False)
opts.set_editor_property("import_textures", False)
opts.set_editor_property("import_as_skeletal", False)
opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
run_import(SRC_DIR + "/SM_BlackBoxPod.fbx", "SM_BlackBoxPod", opts)
mesh = lib.load_asset(MESH)
tex = lib.load_asset(TEX)
if mesh is None or tex is None:
    raise RuntimeError(TAG + " import failed")

if not lib.does_asset_exist(MAT):
    mat = tools.create_asset("M_BlackBoxPod", ART, unreal.Material, unreal.MaterialFactoryNew())

    def expr(cls, x, y):
        return mel.create_material_expression(mat, cls, x, y)

    ts = expr(unreal.MaterialExpressionTextureSampleParameter2D, -600, -300)
    ts.set_editor_property("parameter_name", "BaseColorTex")
    ts.set_editor_property("texture", tex)
    mel.connect_material_property(ts, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
    rough = expr(unreal.MaterialExpressionScalarParameter, -600, -100)
    rough.set_editor_property("parameter_name", "Roughness")
    rough.set_editor_property("default_value", 0.7)
    mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    metal = expr(unreal.MaterialExpressionScalarParameter, -600, 0)
    metal.set_editor_property("parameter_name", "Metallic")
    metal.set_editor_property("default_value", 0.0)
    mel.connect_material_property(metal, "", unreal.MaterialProperty.MP_METALLIC)
    ecol = expr(unreal.MaterialExpressionVectorParameter, -600, 150)
    ecol.set_editor_property("parameter_name", "EmissiveColor")
    ecol.set_editor_property("default_value", unreal.LinearColor(0.0, 0.0, 0.0, 1.0))
    estr = expr(unreal.MaterialExpressionScalarParameter, -600, 350)
    estr.set_editor_property("parameter_name", "EmissiveStrength")
    estr.set_editor_property("default_value", 0.0)
    mul = expr(unreal.MaterialExpressionMultiply, -300, 250)
    mel.connect_material_expressions(ecol, "RGB", mul, "A")
    mel.connect_material_expressions(estr, "", mul, "B")
    mel.connect_material_property(mul, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(mat)
    lib.save_loaded_asset(mat)
    log("material created")
mat = lib.load_asset(MAT)

beacon = lib.load_asset(BEACON)
chip = lib.load_asset(CHIP) if lib.does_asset_exist(CHIP) else tools.create_asset(
    "MI_BlackBoxPod_Chip", ART, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
mel.set_material_instance_parent(chip, lib.load_asset(CRATE))
for n in ("Metallic", "Roughness", "BlinkRate", "BlinkMin"):
    mel.set_material_instance_scalar_parameter_value(chip, n, mel.get_material_instance_scalar_parameter_value(beacon, n))
mel.set_material_instance_vector_parameter_value(chip, "BaseColor", unreal.LinearColor(0.3, 0.01, 0.18, 1.0))
mel.set_material_instance_vector_parameter_value(chip, "EmissiveColor", unreal.LinearColor(*CHIP_EMISSIVE, 1.0))
mel.set_material_instance_scalar_parameter_value(chip, "EmissiveStrength", CHIP_STRENGTH)
mel.update_material_instance(chip)
lib.save_loaded_asset(chip)

for index, sm in enumerate(mesh.get_editor_property("static_materials")):
    slot = str(sm.get_editor_property("material_slot_name"))
    mesh.set_material(index, beacon if slot == "lamp" else (chip if slot == "chip" else mat))
lib.save_loaded_asset(mesh)

# Read back
mesh = lib.load_asset(MESH)
b = mesh.get_bounding_box()
log("SM_BlackBoxPod min=({:.1f},{:.1f},{:.1f}) max=({:.1f},{:.1f},{:.1f}) tris={} verts={}".format(
    b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0), mesh.get_num_vertices(0)))
for sm in mesh.get_editor_property("static_materials"):
    m = sm.get_editor_property("material_interface")
    log("slot {} = {}".format(sm.get_editor_property("material_slot_name"), m.get_path_name() if m else None))
log("texture {} x {}".format(tex.blueprint_get_size_x(), tex.blueprint_get_size_y()))
log("chip EmissiveColor {} strength {} rate {}".format(mel.get_material_instance_vector_parameter_value(chip, "EmissiveColor"),
    mel.get_material_instance_scalar_parameter_value(chip, "EmissiveStrength"), mel.get_material_instance_scalar_parameter_value(chip, "BlinkRate")))
