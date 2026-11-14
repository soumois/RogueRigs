"""Black box Blueprint layer (task-558-04), headless, editor closed:
    UnrealEditor-Cmd.exe <RogueRigs.uproject> -run=pythonscript -script="<abs path>/Tools/unreal/setup_black_box.py"
        -unattended -nopause -nosplash -stdout -FullStdOutLogOutput
- Material instances of M_ArmoredCrate (task-557) for the wreck slots in /Game/RogueRigs/Art/BlackBoxWreck/, set on SM_BlackBoxWreck;
  the beacon slot gets the shared MI_ObjectiveBeacon.
- BP_BlackBox (parent ARRBlackBox) in /Game/RogueRigs/Blueprints/Objectives/.
- BP_ArenaGrid: BlackBoxClass = BP_BlackBox (BlackBoxChipClass keeps the C++ default BP_PickupXPBig).
Prints "BLACKBOXSETUP" lines read back from the saved assets. Rerunnable: existing assets are updated.
"""
import unreal

ART = "/Game/RogueRigs/Art/BlackBoxWreck"
PARENT_MAT = "/Game/RogueRigs/Art/ArmoredCrate/M_ArmoredCrate"
BEACON = "/Game/RogueRigs/Art/ArmoredCrate/MI_ObjectiveBeacon"
MESH = ART + "/SM_BlackBoxWreck"
BP_DIR = "/Game/RogueRigs/Blueprints/Objectives"
BP_NAME = "BP_BlackBox"
GRID = "/Game/RogueRigs/Blueprints/Terrain/BP_ArenaGrid"

# slot -> (instance name, base colour linear, metallic, roughness, emissive colour or None, emissive strength)
SLOTS = {
    "white": ("MI_BlackBox_White", (0.62, 0.60, 0.55), 0.0, 0.6, None, 0.0),
    "teal": ("MI_BlackBox_Teal", (0.06, 0.28, 0.29), 0.0, 0.6, None, 0.0),
    "metal": ("MI_BlackBox_Metal", (0.08, 0.085, 0.10), 0.1, 0.55, None, 0.0),
    "rust": ("MI_BlackBox_Rust", (0.28, 0.11, 0.05), 0.1, 0.7, None, 0.0),
    "box": ("MI_BlackBox_Box", (0.03, 0.03, 0.035), 0.0, 0.45, None, 0.0),
    "chip": ("MI_BlackBox_Chip", (1.0, 0.03, 0.62), 0.0, 0.5, (1.0, 0.03, 0.62), 6.0),
}

tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary


def load_or_create_mi(name):
    path = ART + "/" + name
    if lib.does_asset_exist(path):
        return lib.load_asset(path)
    return tools.create_asset(name, ART, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())


parent = lib.load_asset(PARENT_MAT)
mesh = lib.load_asset(MESH)
instances = {}
for slot, (name, base, metallic, rough, emissive, strength) in SLOTS.items():
    mi = load_or_create_mi(name)
    mel.set_material_instance_parent(mi, parent)
    mel.set_material_instance_vector_parameter_value(mi, "BaseColor", unreal.LinearColor(base[0], base[1], base[2], 1.0))
    mel.set_material_instance_scalar_parameter_value(mi, "Metallic", metallic)
    mel.set_material_instance_scalar_parameter_value(mi, "Roughness", rough)
    if emissive:
        mel.set_material_instance_vector_parameter_value(mi, "EmissiveColor", unreal.LinearColor(emissive[0], emissive[1], emissive[2], 1.0))
        mel.set_material_instance_scalar_parameter_value(mi, "EmissiveStrength", strength)
        mel.set_material_instance_scalar_parameter_value(mi, "BlinkRate", 0.0)
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    instances[slot] = mi
instances["beacon"] = lib.load_asset(BEACON)

static_materials = mesh.get_editor_property("static_materials")
for index, sm in enumerate(static_materials):
    slot = str(sm.get_editor_property("material_slot_name"))
    if slot in instances:
        mesh.set_material(index, instances[slot])
lib.save_loaded_asset(mesh)

# Blueprint
bp_path = BP_DIR + "/" + BP_NAME
if lib.does_asset_exist(bp_path):
    bp = lib.load_asset(bp_path)
else:
    factory = unreal.BlueprintFactory()
    factory.set_editor_property("parent_class", unreal.load_class(None, "/Script/RogueRigs.RRBlackBox"))
    bp = tools.create_asset(BP_NAME, BP_DIR, unreal.Blueprint, factory)
unreal.BlueprintEditorLibrary.compile_blueprint(bp)
lib.save_loaded_asset(bp)
bp_class = unreal.BlueprintEditorLibrary.generated_class(bp)

grid_bp = lib.load_asset(GRID)
grid_cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(grid_bp))
grid_cdo.set_editor_property("BlackBoxClass", bp_class)
unreal.BlueprintEditorLibrary.compile_blueprint(grid_bp)
lib.save_loaded_asset(grid_bp)

# Read back
mesh = lib.load_asset(MESH)
for sm in mesh.get_editor_property("static_materials"):
    unreal.log("BLACKBOXSETUP slot {} = {}".format(sm.get_editor_property("material_slot_name"),
                                                  sm.get_editor_property("material_interface").get_path_name()))
grid_cdo = unreal.get_default_object(unreal.BlueprintEditorLibrary.generated_class(lib.load_asset(GRID)))
unreal.log("BLACKBOXSETUP BP_ArenaGrid BlackBoxClass = {}, BlackBoxChipClass = {}".format(
    grid_cdo.get_editor_property("BlackBoxClass"), grid_cdo.get_editor_property("BlackBoxChipClass")))
unreal.log("BLACKBOXSETUP {} parent {}".format(bp_path, bp_class.get_super_class() if hasattr(bp_class, "get_super_class") else "?"))
