"""Rare ore vein seam and shard meshes (task-579-03), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_rare_ore_mesh.py
- Imports Art/Meshes/rare-ore/SM_RareOreVein_01.fbx and SM_RareOreShard_01.fbx (Tools/art/blender/rare_ore.py) into
  /Game/RogueRigs/Art/RareOre/ (no material import, combined mesh, replace existing; the vein gets no collision, the shard keeps the
  generated one for the pickup physics).
- Material instances (colour-code rare ore row: deep emerald, darker and bluer than the player shot and Shooter greens, pale mint core):
  MI_RareOreVein_Face and MI_RareOreVein_Side of M_DepositCrystalGlow (the Duskite and heal deposit crystal material),
  MI_RareOreShard_Body and MI_RareOreShard_Core of M_XPNutGlow (the ore and heal chunk pickup material). Set on the mesh slots.
- BP_PickupRareOreShard: a copy of BP_PickupXPBig (the objective chip pickup) whose PickupMesh is SM_RareOreShard_01, no material
  override, no mesh variants.
Prints "RAREOREMESH" lines read back from the saved assets. Rerunnable."""
import os

import unreal

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SRC_DIR = os.path.join(ROOT, "Art", "Meshes", "rare-ore").replace("\\", "/")
ART = "/Game/RogueRigs/Art/RareOre"
VEIN = ART + "/SM_RareOreVein_01"
SHARD = ART + "/SM_RareOreShard_01"
CRYSTAL = "/Game/RogueRigs/Art/OreDeposit/M_DepositCrystalGlow"
GLOW = "/Game/RogueRigs/Art/XPNut/M_XPNutGlow"
XPBIG = "/Game/RogueRigs/Blueprints/Pickups/BP_PickupXPBig"
SHARD_BP = "/Game/RogueRigs/Blueprints/Pickups/BP_PickupRareOreShard"
TAG = "RAREOREMESH"

# name: (parent, {vector params}, {scalar params}); linear colours
MIS = {
    "MI_RareOreVein_Face": (CRYSTAL, {"Color": (0.006, 0.16, 0.07), "GlowColor": (0.004, 0.22, 0.10)},
                            {"GlowAmount": 0.1, "PulseAmount": 0.5, "Roughness": 0.35, "FresnelAmount": 0.0}),
    "MI_RareOreVein_Side": (CRYSTAL, {"Color": (0.001, 0.035, 0.02), "GlowColor": (0.002, 0.08, 0.04)},
                            {"GlowAmount": 0.05, "PulseAmount": 0.3, "Roughness": 0.6, "FresnelAmount": 0.0}),
    "MI_RareOreShard_Body": (GLOW, {"Color": (0.006, 0.16, 0.07), "GlowColor": (0.006, 0.16, 0.07)},
                             {"GlowAmount": 0.6, "PulseAmount": 0.4}),
    "MI_RareOreShard_Core": (GLOW, {"Color": (0.55, 1.0, 0.75), "GlowColor": (0.55, 1.0, 0.75)},
                             {"GlowAmount": 4.0, "PulseAmount": 0.4}),
}
SLOTS = {"emerald_face": "MI_RareOreVein_Face", "emerald_side": "MI_RareOreVein_Side",
         "shard_body": "MI_RareOreShard_Body", "shard_core": "MI_RareOreShard_Core"}

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def log(msg):
    unreal.log(TAG + " " + msg)


def run_import(filename, name, collision):
    opts = unreal.FbxImportUI()
    opts.set_editor_property("import_mesh", True)
    opts.set_editor_property("import_materials", False)
    opts.set_editor_property("import_textures", False)
    opts.set_editor_property("import_as_skeletal", False)
    opts.static_mesh_import_data.set_editor_property("combine_meshes", True)
    opts.static_mesh_import_data.set_editor_property("generate_lightmap_u_vs", False)
    opts.static_mesh_import_data.set_editor_property("auto_generate_collision", collision)
    task = unreal.AssetImportTask()
    task.set_editor_property("filename", filename)
    task.set_editor_property("destination_path", ART)
    task.set_editor_property("destination_name", name)
    task.set_editor_property("replace_existing", True)
    task.set_editor_property("automated", True)
    task.set_editor_property("save", True)
    task.set_editor_property("options", opts)
    tools.import_asset_tasks([task])


run_import(SRC_DIR + "/SM_RareOreVein_01.fbx", "SM_RareOreVein_01", False)
run_import(SRC_DIR + "/SM_RareOreShard_01.fbx", "SM_RareOreShard_01", True)
vein, shard = lib.load_asset(VEIN), lib.load_asset(SHARD)
if vein is None or shard is None:
    raise RuntimeError(TAG + " import failed")

mis = {}
for name, (parent, vecs, scals) in MIS.items():
    path = ART + "/" + name
    mi = lib.load_asset(path) if lib.does_asset_exist(path) else tools.create_asset(
        name, ART, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    mel.set_material_instance_parent(mi, lib.load_asset(parent))
    for k, (r, g, b) in vecs.items():
        mel.set_material_instance_vector_parameter_value(mi, k, unreal.LinearColor(r, g, b, 1.0))
    for k, v in scals.items():
        mel.set_material_instance_scalar_parameter_value(mi, k, v)
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    mis[name] = mi

for mesh in (vein, shard):
    for index, sm in enumerate(mesh.get_editor_property("static_materials")):
        slot = str(sm.get_editor_property("material_slot_name"))
        if slot in SLOTS:
            mesh.set_material(index, mis[SLOTS[slot]])
        else:
            log("unknown slot " + slot)
    lib.save_loaded_asset(mesh)

# Shard pickup Blueprint: copy of the objective chip pickup with the shard mesh
if not lib.does_asset_exist(SHARD_BP):
    lib.duplicate_asset(XPBIG, SHARD_BP)
bp = lib.load_asset(SHARD_BP)
cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(bp))
for comp in cdo.get_components_by_class(unreal.StaticMeshComponent):
    if comp.get_name() == "PickupMesh":
        comp.set_editor_property("static_mesh", shard)
        comp.set_editor_property("override_materials", [])
try:
    cdo.set_editor_property("mesh_variants", [])
except Exception as e:  # property absent or not exposed
    log("mesh_variants not set: " + str(e))
lib.save_loaded_asset(bp)

# Read back
for path in (VEIN, SHARD):
    mesh = lib.load_asset(path)
    b = mesh.get_bounding_box()
    log("{} min=({:.1f},{:.1f},{:.1f}) max=({:.1f},{:.1f},{:.1f}) tris={}".format(path.split("/")[-1],
        b.min.x, b.min.y, b.min.z, b.max.x, b.max.y, b.max.z, mesh.get_num_triangles(0)))
    for sm in mesh.get_editor_property("static_materials"):
        m = sm.get_editor_property("material_interface")
        log("  slot {} = {}".format(sm.get_editor_property("material_slot_name"), m.get_path_name() if m else None))
cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(lib.load_asset(SHARD_BP)))
for comp in cdo.get_components_by_class(unreal.StaticMeshComponent):
    sm = comp.get_editor_property("static_mesh")
    log("BP_PickupRareOreShard {} mesh={} materials={} scale={}".format(comp.get_name(), sm.get_path_name() if sm else None,
        [m.get_path_name() if m else None for m in comp.get_materials()], comp.get_editor_property("relative_scale3d")))
try:
    log("mesh_variants={}".format(len(cdo.get_editor_property("mesh_variants"))))
except Exception:
    pass
