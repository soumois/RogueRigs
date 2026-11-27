"""Arc turret mesh (task-609), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_arc_turret_mesh.py
- Imports Art/Meshes/arc-turret/SM_ArcTurret.fbx (Tools/art/blender/arc_turret_meshy.py: owner Meshy arc turret, 90 cm tall,
  pivot on the orb axis at the base, orb centre at z 77.8, two slots: 0 body, 1 orb) and T_ArcTurret_BaseColor.png (the Meshy
  texture with its baked blue glow cleaned) into /Game/RogueRigs/Art/ArcTurret/ (no material import, replace).
- M_ArcTurretBody (created once, kept on rerun): base colour = the texture (parameter BaseColorTex), Roughness 0.7, Metallic 0.
- M_ArcTurretOrb (task-609-02, created once): unlit emissive blue-white orb, parameters OrbCore, OrbColor, Glow 1, Flash 0
  (driven per pulse by ARRArcTurret), FlashBoost 3; set on the orb slot (slot name holds "Orb").
- No collision primitive is built (the turret meshes are NoCollision).
Prints "ARCMESH" lines read back from the saved assets. Rerunnable."""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC_DIR = os.path.join(ROOT, "Art", "Meshes", "arc-turret").replace("\\", "/")
ART = "/Game/RogueRigs/Art/ArcTurret"
MESH = ART + "/SM_ArcTurret"
TEX = ART + "/T_ArcTurret_BaseColor"
BODY = ART + "/M_ArcTurretBody"
ORB = ART + "/M_ArcTurretOrb"
TAG = "ARCMESH"
# Set to True once to rebuild M_ArcTurretOrb after changing its graph below (its parameters are otherwise kept on rerun).
REBUILD_ORB = False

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


run_import(SRC_DIR + "/T_ArcTurret_BaseColor.png", "T_ArcTurret_BaseColor")
opts = unreal.FbxImportUI()
opts.set_editor_property("import_mesh", True)
opts.set_editor_property("import_materials", False)
opts.set_editor_property("import_textures", False)
opts.set_editor_property("import_as_skeletal", False)
opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
opts.static_mesh_import_data.set_editor_property("auto_generate_collision", False)
run_import(SRC_DIR + "/SM_ArcTurret.fbx", "SM_ArcTurret", opts)
mesh = lib.load_asset(MESH)
tex = lib.load_asset(TEX)
if mesh is None or tex is None:
    raise RuntimeError(TAG + " import failed")

if not lib.does_asset_exist(BODY):
    mat = tools.create_asset("M_ArcTurretBody", ART, unreal.Material, unreal.MaterialFactoryNew())
    ts = mel.create_material_expression(mat, unreal.MaterialExpressionTextureSampleParameter2D, -600, -300)
    ts.set_editor_property("parameter_name", "BaseColorTex")
    ts.set_editor_property("texture", tex)
    mel.connect_material_property(ts, "RGB", unreal.MaterialProperty.MP_BASE_COLOR)
    rough = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, -100)
    rough.set_editor_property("parameter_name", "Roughness")
    rough.set_editor_property("default_value", 0.7)
    mel.connect_material_property(rough, "", unreal.MaterialProperty.MP_ROUGHNESS)
    metal = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, -600, 0)
    metal.set_editor_property("parameter_name", "Metallic")
    metal.set_editor_property("default_value", 0.0)
    mel.connect_material_property(metal, "", unreal.MaterialProperty.MP_METALLIC)
    mel.recompile_material(mat)
    lib.save_loaded_asset(mat)
    log("body material created")
body = lib.load_asset(BODY)


def scalar(mat, name, value, x, y):
    e = mel.create_material_expression(mat, unreal.MaterialExpressionScalarParameter, x, y)
    e.set_editor_property("parameter_name", name)
    e.set_editor_property("default_value", value)
    return e


# Orb (task-609-02, Q3): unlit, emissive only. Colour = lerp(OrbCore at the centre of the view, OrbColor at the rim, by a
# Fresnel term), x Glow, x (1 + Flash x FlashBoost). Flash is 0 between pulses; ARRArcTurret drives it on a dynamic instance
# (task-609-03). The HDR emissive makes the soft halo through bloom.
if REBUILD_ORB and lib.does_asset_exist(ORB):
    lib.delete_asset(ORB)
if not lib.does_asset_exist(ORB):
    mat = tools.create_asset("M_ArcTurretOrb", ART, unreal.Material, unreal.MaterialFactoryNew())
    mat.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    core = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -1200, -300)
    core.set_editor_property("parameter_name", "OrbCore")
    core.set_editor_property("default_value", unreal.LinearColor(0.12, 0.38, 1.0, 1.0))
    rim = mel.create_material_expression(mat, unreal.MaterialExpressionVectorParameter, -1200, -100)
    rim.set_editor_property("parameter_name", "OrbColor")
    rim.set_editor_property("default_value", unreal.LinearColor(0.03, 0.14, 1.0, 1.0))
    fres = mel.create_material_expression(mat, unreal.MaterialExpressionFresnel, -1200, 100)
    fres.set_editor_property("exponent", 1.5)
    fres.set_editor_property("base_reflect_fraction", 0.0)
    lerp = mel.create_material_expression(mat, unreal.MaterialExpressionLinearInterpolate, -900, -200)
    mel.connect_material_expressions(core, "", lerp, "A")
    mel.connect_material_expressions(rim, "", lerp, "B")
    mel.connect_material_expressions(fres, "", lerp, "Alpha")
    glow = scalar(mat, "Glow", 1.0, -900, 0)
    flash = scalar(mat, "Flash", 0.0, -1200, 300)
    boost = scalar(mat, "FlashBoost", 3.0, -1200, 450)
    fb = mel.create_material_expression(mat, unreal.MaterialExpressionMultiply, -900, 300)
    mel.connect_material_expressions(flash, "", fb, "A")
    mel.connect_material_expressions(boost, "", fb, "B")
    one = mel.create_material_expression(mat, unreal.MaterialExpressionConstant, -900, 450)
    one.set_editor_property("r", 1.0)
    add = mel.create_material_expression(mat, unreal.MaterialExpressionAdd, -700, 300)
    mel.connect_material_expressions(one, "", add, "A")
    mel.connect_material_expressions(fb, "", add, "B")
    m1 = mel.create_material_expression(mat, unreal.MaterialExpressionMultiply, -600, -200)
    mel.connect_material_expressions(lerp, "", m1, "A")
    mel.connect_material_expressions(glow, "", m1, "B")
    m2 = mel.create_material_expression(mat, unreal.MaterialExpressionMultiply, -400, -100)
    mel.connect_material_expressions(m1, "", m2, "A")
    mel.connect_material_expressions(add, "", m2, "B")
    mel.connect_material_property(m2, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    mel.recompile_material(mat)
    lib.save_loaded_asset(mat)
    log("orb material created")
orb = lib.load_asset(ORB)

# Slot by name: the orb slot gets M_ArcTurretOrb, every other slot the body.
slots = mesh.get_editor_property("static_materials")
for i, sm in enumerate(slots):
    mesh.set_material(i, orb if "Orb" in str(sm.get_editor_property("material_slot_name")) else body)
lib.save_loaded_asset(mesh)

# Read back
mesh = lib.load_asset(MESH)
b = mesh.get_bounding_box()
log("SM_ArcTurret min=({:.1f},{:.1f},{:.1f}) max=({:.1f},{:.1f},{:.1f}) tris={} verts={} slots={} sections={} uvs={}".format(
    b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0), mesh.get_num_vertices(0),
    len(mesh.get_editor_property("static_materials")), mesh.get_num_sections(0),
    unreal.get_editor_subsystem(unreal.StaticMeshEditorSubsystem).get_num_uv_channels(mesh, 0)))
for sm in mesh.get_editor_property("static_materials"):
    m = sm.get_editor_property("material_interface")
    log("slot {} = {}".format(sm.get_editor_property("material_slot_name"), m.get_path_name() if m else None))
log("texture {} x {}".format(tex.blueprint_get_size_x(), tex.blueprint_get_size_y()))
