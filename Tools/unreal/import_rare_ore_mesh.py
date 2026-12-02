"""Rare ore vein seam and shard meshes (task-579-03), headless, editor closed:
    node Tools/unreal/ue.js py Tools/unreal/import_rare_ore_mesh.py
- Imports Art/Meshes/rare-ore/SM_RareOreVein_01.fbx and SM_RareOreShard_01.fbx (Tools/art/blender/rare_ore.py) into
  /Game/RogueRigs/Art/RareOre/ (no material import, combined mesh, replace existing; the vein gets no collision, the shard keeps the
  generated one for the pickup physics).
- Material instances (colour-code rare ore row: deep emerald, darker and bluer than the player shot and Shooter greens, pale mint core),
  all of M_DepositCrystalGlow (the Duskite and heal deposit crystal material): MI_RareOreVein_Face / _Tip / _Seam,
  MI_RareOreShard_Body / _Tip / _Core (task-620: tips barely apart from the body, core a dimmer lighter emerald);
  the rock slots take MI_RockSlab (the wall rock). Set on the mesh slots; the first-pass MI_RareOreVein_Side is deleted.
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
XPBIG = "/Game/RogueRigs/Blueprints/Pickups/BP_PickupXPBig"
SHARD_BP = "/Game/RogueRigs/Blueprints/Pickups/BP_PickupRareOreShard"
TAG = "RAREOREMESH"

# name: (parent, {vector params}, {scalar params}); linear colours. Second pass (owner 2026-12-02): every emerald part is on the lit
# M_DepositCrystalGlow like the Duskite crystals (facets read), the tips carry the pale mint core glow, the heaved rock is MI_RockSlab.
MIS = {
    "MI_RareOreVein_Face": (CRYSTAL, {"Color": (0.003, 0.075, 0.032), "GlowColor": (0.003, 0.11, 0.05)},
                            {"GlowAmount": 0.35, "PulseAmount": 0.5, "Roughness": 0.35, "FresnelAmount": 0.0}),
    "MI_RareOreVein_Seam": (CRYSTAL, {"Color": (0.002, 0.04, 0.018), "GlowColor": (0.004, 0.16, 0.07)},
                            {"GlowAmount": 0.35, "PulseAmount": 0.5, "Roughness": 0.6, "FresnelAmount": 0.0}),
    # task-620 (owner 2026-12-02, Q2 "la pointe doit variée trés peu"): tip a touch lighter than the face, never white, no bloom.
    "MI_RareOreVein_Tip": (CRYSTAL, {"Color": (0.004, 0.088, 0.038), "GlowColor": (0.004, 0.12, 0.055)},
                           {"GlowAmount": 0.4, "PulseAmount": 0.5, "Roughness": 0.3, "FresnelAmount": 0.0}),
    "MI_RareOreShard_Body": (CRYSTAL, {"Color": (0.002, 0.065, 0.036), "GlowColor": (0.003, 0.10, 0.055)},
                             {"GlowAmount": 0.45, "PulseAmount": 0.4, "Roughness": 0.7, "FresnelAmount": 0.0}),
    # task-620 (owner Q3 "la pointe de ce qu'on ramasse est trop lumineux"): shard tips like the vein tips; the core crystal has its
    # own lighter emerald instance, far below the old pale mint 5.0 glow, never white. Roughness 0.7 on the shard crystals
    # (critic 620-01: a near-white specular facet).
    "MI_RareOreShard_Tip": (CRYSTAL, {"Color": (0.003, 0.078, 0.042), "GlowColor": (0.004, 0.115, 0.062)},
                            {"GlowAmount": 0.5, "PulseAmount": 0.4, "Roughness": 0.7, "FresnelAmount": 0.0}),
    # Owner at the preview (2026-12-02, "il y en a un qui a encore une surface extremement clair"): the core face read light mint
    # (Color 0.30 / GlowColor 0.55 x 2.0); now only a step lighter than the body, like the tips.
    "MI_RareOreShard_Core": (CRYSTAL, {"Color": (0.006, 0.12, 0.055), "GlowColor": (0.006, 0.16, 0.075)},
                             {"GlowAmount": 0.8, "PulseAmount": 0.4, "Roughness": 0.7, "FresnelAmount": 0.0}),
}
ROCK_MI = "/Game/RogueRigs/Environment/Rock/MI_RockSlab"
OBSOLETE = [ART + "/MI_RareOreVein_Side"]   # MI_RareOreShard_Core is used again since task-620
SLOTS = {"emerald_body": "MI_RareOreVein_Face", "emerald_tip": "MI_RareOreVein_Tip", "emerald_seam": "MI_RareOreVein_Seam",
         "shard_body": "MI_RareOreShard_Body", "shard_tip": "MI_RareOreShard_Tip", "shard_rock": ROCK_MI,
         "shard_core": "MI_RareOreShard_Core"}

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
# task-622 (owner "Retirer la roche"): the shard FBX has no shard_rock slot any more, and a replace-existing import keeps the old
# slots; a shard asset still carrying it is deleted first (the pickup Blueprint gets the mesh again below).
if lib.does_asset_exist(SHARD):
    old = lib.load_asset(SHARD)
    if any(str(sm.get_editor_property("material_slot_name")) == "shard_rock" for sm in old.get_editor_property("static_materials")):
        old = None
        log("delete stale shard (shard_rock slot) " + str(lib.delete_asset(SHARD)))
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
            target = SLOTS[slot]
            mesh.set_material(index, mis[target] if target in mis else lib.load_asset(target))
        else:
            log("unknown slot " + slot)
    lib.save_loaded_asset(mesh)

for path in OBSOLETE:
    if lib.does_asset_exist(path):
        log("delete " + path + " " + str(lib.delete_asset(path)))

# Shard pickup Blueprint: copy of the objective chip pickup with the shard mesh
if not lib.does_asset_exist(SHARD_BP):
    lib.duplicate_asset(XPBIG, SHARD_BP)
bp = lib.load_asset(SHARD_BP)
cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(bp))
for comp in cdo.get_components_by_class(unreal.StaticMeshComponent):
    if comp.get_name() == "PickupMesh":
        comp.set_editor_property("static_mesh", shard)
        comp.set_editor_property("override_materials", [])
        # task-622-02 (owner 2026-12-02 "taille reduite"): about a Duskite chunk on screen (was 1.53 from BP_PickupXPBig)
        comp.set_editor_property("relative_scale3d", unreal.Vector(0.92, 0.92, 0.92))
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
