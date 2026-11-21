"""Special barrel explosive object (task-578-02/03), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_special_barrel_mesh.py
- Imports Art/Meshes/special-barrel/SM_SpecialBarrel.fbx (Tools/art/blender/special_barrel_meshy.py, slots body and lamp) and
  T_SpecialBarrel_BaseColor.png into /Game/RogueRigs/Art/SpecialBarrel/ (no material import, combined mesh, replace existing).
- M_SpecialBarrel (created once, kept on rerun): base colour = the texture, roughness and metallic parameters, emissive = the
  barrel fuse blink of M_BarrelPaint (barrel-asset: orange-white, 2 Hz to 12 Hz over 1.5 s, gate at progress 0) driven by the
  scalar FuseProgress read from custom primitive data index 4 (the grid writes the fuse progress there, BarrelFuseCustomDataIndex).
- MI_SpecialBarrel_Lamp: instance of M_ArmoredCrate with the blink of MI_ObjectiveBeacon in orange (owner 2026-11-21: the lamp has
  its own material and blinks orange); EmissiveStrength LAMP_STRENGTH.
- BP_ArenaGrid: SpecialBarrelMesh = SM_SpecialBarrel.
Prints "SPECIALBARRELMESH" lines read back from the saved assets. Rerunnable."""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC_DIR = os.path.join(ROOT, "Art", "Meshes", "special-barrel").replace("\\", "/")
ART = "/Game/RogueRigs/Art/SpecialBarrel"
MESH = ART + "/SM_SpecialBarrel"
TEX = ART + "/T_SpecialBarrel_BaseColor"
MAT = ART + "/M_SpecialBarrel"
LAMP = ART + "/MI_SpecialBarrel_Lamp"
CRATE = "/Game/RogueRigs/Art/ArmoredCrate/M_ArmoredCrate"
BEACON = "/Game/RogueRigs/Art/ArmoredCrate/MI_ObjectiveBeacon"
GRID = "/Game/RogueRigs/Blueprints/Terrain/BP_ArenaGrid"
FUSE_INDEX = 4
TAG = "SPECIALBARRELMESH"
LAMP_STRENGTH = 4.0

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


run_import(SRC_DIR + "/T_SpecialBarrel_BaseColor.png", "T_SpecialBarrel_BaseColor")
opts = unreal.FbxImportUI()
opts.set_editor_property("import_mesh", True)
opts.set_editor_property("import_materials", False)
opts.set_editor_property("import_textures", False)
opts.set_editor_property("import_as_skeletal", False)
opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
run_import(SRC_DIR + "/SM_SpecialBarrel.fbx", "SM_SpecialBarrel", opts)
mesh = lib.load_asset(MESH)
tex = lib.load_asset(TEX)
if mesh is None or tex is None:
    raise RuntimeError(TAG + " import failed")

BLINK = r"""// task-578: barrel fuse blink of M_BarrelPaint (barrel-asset), progress from custom primitive data.
float p = saturate(Progress);
float phase = FuseDuration * (BlinkRateStart * p + (BlinkRateEnd - BlinkRateStart) * p * p * 0.5);
float blink = saturate(0.5 + 0.5 * sin(6.2831853 * phase)) * saturate(1000.0 * p);
return lerp(Orange, White, blink) * blink * BlinkIntensity;"""

if not lib.does_asset_exist(MAT):
    mat = tools.create_asset("M_SpecialBarrel", ART, unreal.Material, unreal.MaterialFactoryNew())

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

    progress = expr(unreal.MaterialExpressionScalarParameter, -900, 150)
    progress.set_editor_property("parameter_name", "FuseProgress")
    progress.set_editor_property("default_value", 0.0)
    progress.set_editor_property("use_custom_primitive_data", True)
    progress.set_editor_property("primitive_data_index", FUSE_INDEX)
    params = [("Progress", progress, "")]
    for i, (n, v) in enumerate([("FuseDuration", 1.5), ("BlinkRateStart", 2.0), ("BlinkRateEnd", 12.0), ("BlinkIntensity", 3.0)]):
        e = expr(unreal.MaterialExpressionScalarParameter, -900, 250 + 80 * i)
        e.set_editor_property("parameter_name", n)
        e.set_editor_property("default_value", v)
        e.set_editor_property("group", "FuseBlink")
        params.append((n, e, ""))
    for i, (n, c) in enumerate([("Orange", (1.0, 0.4, 0.05)), ("White", (1.0, 0.95, 0.85))]):
        e = expr(unreal.MaterialExpressionVectorParameter, -900, 600 + 150 * i)
        e.set_editor_property("parameter_name", "BlinkColor" + n)
        e.set_editor_property("default_value", unreal.LinearColor(c[0], c[1], c[2], 1.0))
        e.set_editor_property("group", "FuseBlink")
        params.append((n, e, "RGB"))
    custom = expr(unreal.MaterialExpressionCustom, -400, 250)
    custom.set_editor_property("code", BLINK)
    custom.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    custom.set_editor_property("description", "FuseBlink")
    inputs = []
    for n, _, _ in params:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        inputs.append(ci)
    custom.set_editor_property("inputs", inputs)
    for n, e, out in params:
        mel.connect_material_expressions(e, out, custom, n)
    mel.connect_material_property(custom, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(mat)
    lib.save_loaded_asset(mat)
    log("material created")
mat = lib.load_asset(MAT)

beacon = lib.load_asset(BEACON)
lamp = lib.load_asset(LAMP) if lib.does_asset_exist(LAMP) else tools.create_asset(
    "MI_SpecialBarrel_Lamp", ART, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
mel.set_material_instance_parent(lamp, lib.load_asset(CRATE))
for n in ("Metallic", "Roughness", "BlinkRate", "BlinkMin"):
    mel.set_material_instance_scalar_parameter_value(lamp, n, mel.get_material_instance_scalar_parameter_value(beacon, n))
mel.set_material_instance_vector_parameter_value(lamp, "BaseColor", unreal.LinearColor(0.3, 0.12, 0.02, 1.0))
mel.set_material_instance_vector_parameter_value(lamp, "EmissiveColor", unreal.LinearColor(1.0, 0.4, 0.05, 1.0))
# x 12 (the white beacon) saturates to near white at the game camera (task-578-03 capture): 4 keeps it orange.
mel.set_material_instance_scalar_parameter_value(lamp, "EmissiveStrength", LAMP_STRENGTH)
mel.update_material_instance(lamp)
lib.save_loaded_asset(lamp)

for index, sm in enumerate(mesh.get_editor_property("static_materials")):
    slot = str(sm.get_editor_property("material_slot_name"))
    mesh.set_material(index, lamp if slot == "lamp" else mat)
lib.save_loaded_asset(mesh)

grid_bp = lib.load_asset(GRID)
grid_cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(grid_bp))
grid_cdo.set_editor_property("SpecialBarrelMesh", mesh)
unreal.BlueprintEditorLibrary.compile_blueprint(grid_bp)
lib.save_loaded_asset(grid_bp)

# Read back
mesh = lib.load_asset(MESH)
b = mesh.get_bounding_box()
log("SM_SpecialBarrel min=({:.1f},{:.1f},{:.1f}) max=({:.1f},{:.1f},{:.1f}) tris={} verts={}".format(
    b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0), mesh.get_num_vertices(0)))
for sm in mesh.get_editor_property("static_materials"):
    m = sm.get_editor_property("material_interface")
    log("slot {} = {}".format(sm.get_editor_property("material_slot_name"), m.get_path_name() if m else None))
log("texture {} x {}".format(tex.blueprint_get_size_x(), tex.blueprint_get_size_y()))
log("lamp EmissiveColor {} strength {} rate {}".format(mel.get_material_instance_vector_parameter_value(lamp, "EmissiveColor"),
    mel.get_material_instance_scalar_parameter_value(lamp, "EmissiveStrength"), mel.get_material_instance_scalar_parameter_value(lamp, "BlinkRate")))
grid_cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(lib.load_asset(GRID)))
log("BP_ArenaGrid SpecialBarrelMesh = {}".format(grid_cdo.get_editor_property("SpecialBarrelMesh")))
