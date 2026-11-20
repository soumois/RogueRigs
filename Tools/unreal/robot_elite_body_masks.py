"""Elite main-colour masks of task-564 on the heavy and shooter body instances (headless, editor closed):

    node Tools/unreal/ue.js py Tools/unreal/robot_elite_body_masks.py

Sets on MI_Heavy_Body (steel blue texels) and MI_Shooter_Body (acid green texels) the EliteMainMask, EliteMainMaskBias and
EliteMainRefLum of M_RobotMeshy (robot_elite_tint.py) plus the picked elite colour EliteMainColor (owner 2026-11-20: heavy
bordeaux, shooter copper). EliteMainAmount stays 0, so the regular robots are unchanged; BP_Heavy and BP_Shooter set it to 1
in OnBecameElite. Lines tagged ELITEMASK.
"""

import unreal

MEL = unreal.MaterialEditingLibrary
ROB = "/Game/RogueRigs/Materials/Robots"

# name: (mask rgb, bias, reference luminance of the texture main colour, elite colour, linear)
BODIES = {
    "MI_Heavy_Body": ((0.0, -1.0, 1.0), 0.08, 0.152, (0.16, 0.008, 0.025)),     # steel blue (56, 110, 180) -> bordeaux
    "MI_Shooter_Body": ((-1.0, 1.0, 0.0), 0.08, 0.357, (0.479, 0.171, 0.033)),  # acid green (128, 176, 36) -> copper
}

for name, (mask, bias, ref, colour) in BODIES.items():
    mi = unreal.load_asset("{}/{}".format(ROB, name))
    MEL.set_material_instance_vector_parameter_value(mi, "EliteMainMask", unreal.LinearColor(mask[0], mask[1], mask[2], 1.0))
    MEL.set_material_instance_scalar_parameter_value(mi, "EliteMainMaskBias", bias)
    MEL.set_material_instance_scalar_parameter_value(mi, "EliteMainRefLum", ref)
    MEL.set_material_instance_vector_parameter_value(mi, "EliteMainColor", unreal.LinearColor(colour[0], colour[1], colour[2], 1.0))
    MEL.update_material_instance(mi)
    unreal.EditorAssetLibrary.save_loaded_asset(mi, False)
    got = MEL.get_material_instance_vector_parameter_value(mi, "EliteMainColor")
    unreal.log_warning("ELITEMASK {} mask {} bias {} ref {} colour {} amount {}".format(
        name, MEL.get_material_instance_vector_parameter_value(mi, "EliteMainMask"),
        MEL.get_material_instance_scalar_parameter_value(mi, "EliteMainMaskBias"),
        MEL.get_material_instance_scalar_parameter_value(mi, "EliteMainRefLum"), got,
        MEL.get_material_instance_scalar_parameter_value(mi, "EliteMainAmount")))
