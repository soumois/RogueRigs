"""Flame turret mesh (task-610), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_flame_turret_mesh.py
- Imports Art/Meshes/flame-turret/SM_FlameTurretBase.fbx and SM_FlameTurretTop.fbx (Tools/art/blender/flame_turret_meshy.py:
  owner Meshy flame turret, 65 cm tall, split at the column/collar junction; base pivot on the yaw axis at the floor, top pivot on
  the same axis at the junction, nozzle along +X) and T_FlameTurret_BaseColor.png (the Meshy texture, unchanged) into
  /Game/RogueRigs/Art/FlameTurret/ (no material import, replace).
- M_FlameTurretBody (created once, kept on rerun): base colour = the texture (parameter BaseColorTex), Roughness 0.7,
  Metallic 0; set on the one slot of both meshes.
- No collision primitive is built (the turret meshes are NoCollision).
Prints "FLAMEMESH" lines read back from the saved assets. Rerunnable."""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC_DIR = os.path.join(ROOT, "Art", "Meshes", "flame-turret").replace("\\", "/")
ART = "/Game/RogueRigs/Art/FlameTurret"
MESHES = ("SM_FlameTurretBase", "SM_FlameTurretTop")
TEX = ART + "/T_FlameTurret_BaseColor"
BODY = ART + "/M_FlameTurretBody"
TAG = "FLAMEMESH"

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


def fbx_options():
    opts = unreal.FbxImportUI()
    opts.set_editor_property("import_mesh", True)
    opts.set_editor_property("import_materials", False)
    opts.set_editor_property("import_textures", False)
    opts.set_editor_property("import_as_skeletal", False)
    opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
    opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
    opts.static_mesh_import_data.set_editor_property("auto_generate_collision", False)
    return opts


run_import(SRC_DIR + "/T_FlameTurret_BaseColor.png", "T_FlameTurret_BaseColor")
for name in MESHES:
    run_import(SRC_DIR + "/" + name + ".fbx", name, fbx_options())
tex = lib.load_asset(TEX)
if tex is None or any(lib.load_asset(ART + "/" + n) is None for n in MESHES):
    raise RuntimeError(TAG + " import failed")

if not lib.does_asset_exist(BODY):
    mat = tools.create_asset("M_FlameTurretBody", ART, unreal.Material, unreal.MaterialFactoryNew())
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

for name in MESHES:
    mesh = lib.load_asset(ART + "/" + name)
    for i in range(len(mesh.get_editor_property("static_materials"))):
        mesh.set_material(i, body)
    lib.save_loaded_asset(mesh)

# Read back
for name in MESHES:
    mesh = lib.load_asset(ART + "/" + name)
    b = mesh.get_bounding_box()
    log("{} min=({:.1f},{:.1f},{:.1f}) max=({:.1f},{:.1f},{:.1f}) tris={} verts={} slots={} uvs={}".format(
        name, b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0), mesh.get_num_vertices(0),
        len(mesh.get_editor_property("static_materials")),
        unreal.get_editor_subsystem(unreal.StaticMeshEditorSubsystem).get_num_uv_channels(mesh, 0)))
    for sm in mesh.get_editor_property("static_materials"):
        m = sm.get_editor_property("material_interface")
        log("{} slot {} = {}".format(name, sm.get_editor_property("material_slot_name"), m.get_path_name() if m else None))
log("texture {} x {}".format(tex.blueprint_get_size_x(), tex.blueprint_get_size_y()))
