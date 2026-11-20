"""M_RobotMeshy elite main colour of task-564: recolour the robot's main colour texels, keep the rest.

Unreal Editor Python, headless, editor closed:

    node Tools/unreal/ue.js py Tools/unreal/robot_elite_tint.py

Idempotent. On /Game/RogueRigs/Materials/Robots/M_RobotMeshy it:
  - adds parameters (group Elite): EliteMainMask (vector, rgb weights), EliteMainMaskBias (scalar, default 1),
    EliteMainColor (vector, linear colour), EliteMainAmount (scalar, default 0), EliteMainRefLum (scalar, default 1),
    EliteStripeTint (vector, default white);
  - adds a Custom node EliteTint between BaseColorTex RGB and Base Color: a texel whose dot(RGB, EliteMainMask) is above
    EliteMainMaskBias is the main colour (heavy steel blue: (0, -1, 1) bias 0.08; shooter acid green: (-1, 1, 0) bias 0.08)
    and becomes EliteMainColor x (texel luminance / EliteMainRefLum), blended by EliteMainAmount; the yellow texels (same
    mask as StripeGlow) are multiplied by EliteStripeTint;
  - feeds the StripeGlow emissive from the tinted colour (its mask still reads the texture);
then recompiles and saves. Defaults (amount 0, stripe tint white) leave every robot as before. Each step prints a line
tagged ELITETINT.
"""

import unreal

TAG = "ELITETINT"
MEL = unreal.MaterialEditingLibrary
PATH = "/Game/RogueRigs/Materials/Robots/M_RobotMeshy"
DESC = "EliteTint"

CODE = r"""// task-564: elite main colour. Main-colour texels (mask on the texture colour) take MainColor at the texel's
// relative luminance; yellow texels (StripeGlow mask) are multiplied by StripeTint. Amount 0 and white tint = unchanged.
float3 c = C.rgb;
float lum = dot(c, float3(0.2126, 0.7152, 0.0722));
float m = saturate((dot(c, MainMask.rgb) - Bias) * 10.0) * saturate(Amount);
float3 mainC = MainColor.rgb * (lum / max(RefLum, 0.001));
float s = saturate(dot(c, float3(0.5, 0.5, -1.0)) * 2.5 - 0.5);
float3 o = lerp(c, mainC, m);
return lerp(o, o * StripeTint.rgb, s);
"""

LOG = []


def log(msg):
    LOG.append(msg)
    unreal.log_warning("{} {}".format(TAG, msg))


def exprs(m):
    return list(MEL.get_material_expressions(m))


def find_param(m, cls, name):
    for e in exprs(m):
        if isinstance(e, cls) and str(e.get_editor_property("parameter_name")) == name:
            return e
    return None


def ensure_vector(m, name, default, x, y):
    e = find_param(m, unreal.MaterialExpressionVectorParameter, name)
    if not e:
        e = MEL.create_material_expression(m, unreal.MaterialExpressionVectorParameter, x, y)
        e.set_editor_property("parameter_name", name)
        log("added vector {}".format(name))
    e.set_editor_property("default_value", unreal.LinearColor(*default))
    e.set_editor_property("group", "Elite")
    return e


def ensure_scalar(m, name, default, x, y):
    e = find_param(m, unreal.MaterialExpressionScalarParameter, name)
    if not e:
        e = MEL.create_material_expression(m, unreal.MaterialExpressionScalarParameter, x, y)
        e.set_editor_property("parameter_name", name)
        log("added scalar {}".format(name))
    e.set_editor_property("default_value", default)
    e.set_editor_property("group", "Elite")
    return e


def main():
    m = unreal.load_asset(PATH)
    tex = find_param(m, unreal.MaterialExpressionTextureSampleParameter2D, "BaseColorTex")
    if not tex:
        log("FAIL no BaseColorTex")
        return
    mask = ensure_vector(m, "EliteMainMask", (0.0, 0.0, 0.0, 1.0), -600, -420)
    bias = ensure_scalar(m, "EliteMainMaskBias", 1.0, -600, -340)
    color = ensure_vector(m, "EliteMainColor", (1.0, 1.0, 1.0, 1.0), -600, -280)
    amount = ensure_scalar(m, "EliteMainAmount", 0.0, -600, -200)
    ref = ensure_scalar(m, "EliteMainRefLum", 1.0, -600, -140)
    stripe = ensure_vector(m, "EliteStripeTint", (1.0, 1.0, 1.0, 1.0), -600, -80)

    custom = None
    for e in exprs(m):
        if isinstance(e, unreal.MaterialExpressionCustom) and str(e.get_editor_property("description")) == DESC:
            custom = e
    if not custom:
        custom = MEL.create_material_expression(m, unreal.MaterialExpressionCustom, -250, -200)
        custom.set_editor_property("description", DESC)
        log("added custom {}".format(DESC))
    custom.set_editor_property("code", CODE)
    custom.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    names = ["C", "MainMask", "Bias", "MainColor", "Amount", "RefLum", "StripeTint"]
    inputs = []
    for n in names:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        inputs.append(ci)
    custom.set_editor_property("inputs", inputs)
    MEL.connect_material_expressions(tex, "RGB", custom, "C")
    MEL.connect_material_expressions(mask, "", custom, "MainMask")
    MEL.connect_material_expressions(bias, "", custom, "Bias")
    MEL.connect_material_expressions(color, "", custom, "MainColor")
    MEL.connect_material_expressions(amount, "", custom, "Amount")
    MEL.connect_material_expressions(ref, "", custom, "RefLum")
    MEL.connect_material_expressions(stripe, "", custom, "StripeTint")
    MEL.connect_material_property(custom, "", unreal.MaterialProperty.MP_BASE_COLOR)
    log("base colour <- {}".format(DESC))

    # StripeGlow emissive: Multiply(texture RGB, mask) -> Multiply(.., StripeGlow). Feed its colour from the tint.
    emissive = MEL.get_material_property_input_node(m, unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    glow_mul = None
    if emissive:
        ins = MEL.get_inputs_for_material_expression(m, emissive)
        if ins and isinstance(ins[0], unreal.MaterialExpressionMultiply):
            glow_mul = ins[0]
    if glow_mul:
        MEL.connect_material_expressions(custom, "", glow_mul, "A")
        log("stripe glow colour <- {}".format(DESC))
    else:
        log("WARN stripe glow multiply not found; emissive left as is")

    MEL.recompile_material(m)
    unreal.EditorAssetLibrary.save_asset(PATH, only_if_is_dirty=False)
    log("saved")


main()
