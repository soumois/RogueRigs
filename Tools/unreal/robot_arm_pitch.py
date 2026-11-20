"""MF_RobotAnimWPO arm pitch of task-565: the elite shooter's cannon arm turns up to the lob launch angle.

Unreal Editor Python, headless, editor closed:

    node Tools/unreal/ue.js py Tools/unreal/robot_arm_pitch.py

Idempotent. On /Game/RogueRigs/Materials/Robots/MF_RobotAnimWPO it:
  - adds a scalar parameter ArmPitch read from Custom Primitive Data 2 (radians, written by ARRShooter::SetArmPitch; 0 on every
    other robot) and a vector parameter ArmPivot (rest shoulder of the cannon arm, mesh space cm, default (2, 36, 125): the
    shooter's UpperArm_R pivot of Art/Meshes/shooter-meshy/shooter_meshy_parts.report.json, Y mirrored to Unreal);
  - extends the Custom node: after the baked pose, the vertices of parts 3 and 5 (shooter UpperArm_R and ForearmHand_R, the
    cannon arm) turn by ArmPitch about the animated shoulder (ArmPivot moved by the baked transform of part 3) around the
    mesh Y axis, forward toward up. ArmPitch 0 leaves every robot exactly as before;
then updates the function, recompiles M_RobotMeshy and M_RobotEye and saves. Each step prints a line tagged ARMPITCH.
"""

import unreal

TAG = "ARMPITCH"
MEL = unreal.MaterialEditingLibrary
MF_PATH = "/Game/RogueRigs/Materials/Robots/MF_RobotAnimWPO"
MATERIALS = ["/Game/RogueRigs/Materials/Robots/M_RobotMeshy", "/Game/RogueRigs/Materials/Robots/M_RobotEye"]

OLD_RETURN = "return r + tr - LocalPos;"
NEW_TAIL = r"""float3 outp = r + tr;
// task-565: cannon arm (parts 3 and 5 of the shooter rig) turned up by ArmPitch about the animated shoulder (part 3 pivot).
if (abs(ArmPitch) > 1e-4 && (part == 3 || part == 5))
{
    float4 sqa = AnimTex.Load(int3(6, ra, 0));
    float4 sqb = AnimTex.Load(int3(6, rb, 0));
    float3 sta = AnimTex.Load(int3(7, ra, 0)).xyz;
    float3 stb = AnimTex.Load(int3(7, rb, 0)).xyz;
    float4 sq = lerp(sqa, sqb, fr);
    sq = sq * rsqrt(max(dot(sq, sq), 1e-8));
    sq = float4(-sq.x, sq.y, -sq.z, sq.w);
    float3 st = lerp(sta, stb, fr);
    st = float3(st.x, -st.y, st.z);
    float3 sc = cross(sq.xyz, ArmPivot);
    float3 S = ArmPivot + 2.0 * (sq.w * sc + cross(sq.xyz, sc)) + st;
    float3 d = outp - S;
    float cp = cos(ArmPitch);
    float sp = sin(ArmPitch);
    outp = S + float3(d.x * cp - d.z * sp, d.y, d.x * sp + d.z * cp);
}
return outp - LocalPos;"""


def log(msg):
    unreal.log_warning("{} {}".format(TAG, msg))


def main():
    mf = unreal.load_asset(MF_PATH)
    expressions = list(MEL.get_material_function_expressions(mf))
    custom = next((e for e in expressions if isinstance(e, unreal.MaterialExpressionCustom)), None)
    if not custom:
        log("FAIL no Custom node")
        return

    pitch = next((e for e in expressions if isinstance(e, unreal.MaterialExpressionScalarParameter)
                  and str(e.get_editor_property("parameter_name")) == "ArmPitch"), None)
    if not pitch:
        pitch = MEL.create_material_expression_in_function(mf, unreal.MaterialExpressionScalarParameter, -700, 500)
        pitch.set_editor_property("parameter_name", "ArmPitch")
        log("added scalar ArmPitch")
    pitch.set_editor_property("default_value", 0.0)
    pitch.set_editor_property("use_custom_primitive_data", True)
    pitch.set_editor_property("primitive_data_index", 2)

    pivot = next((e for e in expressions if isinstance(e, unreal.MaterialExpressionVectorParameter)
                  and str(e.get_editor_property("parameter_name")) == "ArmPivot"), None)
    if not pivot:
        pivot = MEL.create_material_expression_in_function(mf, unreal.MaterialExpressionVectorParameter, -700, 600)
        pivot.set_editor_property("parameter_name", "ArmPivot")
        log("added vector ArmPivot")
    pivot.set_editor_property("default_value", unreal.LinearColor(2.0, 36.0, 125.0, 0.0))

    code = str(custom.get_editor_property("code"))
    if "ArmPitch" not in code:
        if OLD_RETURN not in code:
            log("FAIL return line not found")
            return
        code = code.replace(OLD_RETURN, NEW_TAIL)
        custom.set_editor_property("code", code)
        log("code extended")

    inputs = list(custom.get_editor_property("inputs"))
    names = [str(i.get_editor_property("input_name")) for i in inputs]
    for n in ("ArmPitch", "ArmPivot"):
        if n not in names:
            ci = unreal.CustomInput()
            ci.set_editor_property("input_name", n)
            inputs.append(ci)
            log("added input {}".format(n))
    custom.set_editor_property("inputs", inputs)
    MEL.connect_material_expressions(pitch, "", custom, "ArmPitch")
    MEL.connect_material_expressions(pivot, "RGB", custom, "ArmPivot")

    MEL.update_material_function(mf)
    unreal.EditorAssetLibrary.save_asset(MF_PATH, only_if_is_dirty=False)
    log("function saved")
    for path in MATERIALS:
        m = unreal.load_asset(path)
        MEL.recompile_material(m)
        unreal.EditorAssetLibrary.save_asset(path, only_if_is_dirty=False)
        log("recompiled {}".format(path))


main()
