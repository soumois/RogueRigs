"""Escort drone mesh (task-621-01), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_orbit_drone_mesh.py
- Imports Art/Meshes/orbit-drone/SM_OrbitDrone.fbx (Tools/art/blender/orbit_drone_meshy.py: owner Meshy robot, largest
  width seen from above 60 cm, front on +X, pivot at the bounds centre) and T_OrbitDrone_BaseColor.png into
  /Game/RogueRigs/Art/OrbitDrone/ (no material import, replace).
- M_OrbitDrone (created once, kept on rerun): base colour = the Meshy texture as delivered (parameter BaseColorTex),
  Roughness 0.7, Metallic 0.
- No collision primitive is built (the drone components are NoCollision).
Prints "ORBITDRONEMESH" lines read back from the saved assets. Rerunnable."""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC_DIR = os.path.join(ROOT, "Art", "Meshes", "orbit-drone").replace("\\", "/")
ART = "/Game/RogueRigs/Art/OrbitDrone"
MESH = ART + "/SM_OrbitDrone"
TEX = ART + "/T_OrbitDrone_BaseColor"
MAT = ART + "/M_OrbitDrone"
TAG = "ORBITDRONEMESH"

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


run_import(SRC_DIR + "/T_OrbitDrone_BaseColor.png", "T_OrbitDrone_BaseColor")
opts = unreal.FbxImportUI()
opts.set_editor_property("import_mesh", True)
opts.set_editor_property("import_materials", False)
opts.set_editor_property("import_textures", False)
opts.set_editor_property("import_as_skeletal", False)
opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
opts.static_mesh_import_data.set_editor_property("auto_generate_collision", False)
run_import(SRC_DIR + "/SM_OrbitDrone.fbx", "SM_OrbitDrone", opts)
mesh = lib.load_asset(MESH)
tex = lib.load_asset(TEX)
if mesh is None or tex is None:
    raise RuntimeError(TAG + " import failed")

if not lib.does_asset_exist(MAT):
    mat = tools.create_asset("M_OrbitDrone", ART, unreal.Material, unreal.MaterialFactoryNew())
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
    log("material created")
mat = lib.load_asset(MAT)
mesh.set_material(0, mat)
lib.save_loaded_asset(mesh)

# Read back
mesh = lib.load_asset(MESH)
b = mesh.get_bounding_box()
log("SM_OrbitDrone min=({:.1f},{:.1f},{:.1f}) max=({:.1f},{:.1f},{:.1f}) tris={} verts={} slots={} collision={}".format(
    b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0), mesh.get_num_vertices(0),
    len(mesh.get_editor_property("static_materials")), mesh.get_editor_property("body_setup") is not None and
    len(mesh.get_editor_property("body_setup").get_editor_property("agg_geom").get_editor_property("convex_elems")) > 0))
for sm in mesh.get_editor_property("static_materials"):
    m = sm.get_editor_property("material_interface")
    log("slot {} = {}".format(sm.get_editor_property("material_slot_name"), m.get_path_name() if m else None))
log("texture {} x {}".format(tex.blueprint_get_size_x(), tex.blueprint_get_size_y()))
