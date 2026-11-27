"""M_GroundAimZone: material of the ground aim marker of lobbed weapons (task-614-02; crosshair texture task-617-01, owner 2026-11-27,
provisional).

Run headless, editor closed:  node Tools/unreal/ue.js py Tools/unreal/ground_aim_zone_material.py

Idempotent: creates /Game/RogueRigs/FX/M_GroundAimZone when missing, else reuses its nodes. Unlit, translucent, two sided.
Needs T_GroundAimCrosshair (Tools/unreal/import_ground_aim_crosshair.py, run it first). URRGroundAimZoneComponent draws it on an
engine Plane laid flat on the floor and pushes the parameters:
  - Color (vector) -> Emissive Color (component: player-side teal x EmissiveGain): ring, fill and crosshair share it;
  - Shape (scalar): 0 = flat rectangle at FillOpacity (the task-614 strip), 1 = ring disc (task-616), 2 = ring disc plus the owner
    crosshair inside it (task-617, owner correction 2026-11-28: the texture is added to the ring, in the ring colour);
  - Crosshair (texture parameter, default T_GroundAimCrosshair): used as a mask only, its brightest channel (black transparent) x
    RingOpacity; its own green is not drawn;
  - CrosshairScale (scalar): crosshair size as a share of the disc diameter (bar tips at the inner ring edge);
  - CrosshairGain (scalar): crosshair mask = saturate((brightest channel - 0.08) x CrosshairGain), so its bars reach RingOpacity;
  - FillOpacity (scalar): strip opacity, or the disc fill;
  - RingOpacity, RingWidth (scalars): ring inside the disc edge, RingWidth as a share of the radius; RingOpacity is also the crosshair peak;
  - Custom nodes GroundAimCrosshairUV(UV, S) -> crosshair UVs, GroundAimZoneMask(UV, Shape, Fill, RingOp, RingW, Tex, XGain) -> Opacity.
Lines tagged GROUNDAIMZONE.
"""

import unreal

TAG = "GROUNDAIMZONE"
MEL = unreal.MaterialEditingLibrary
FOLDER = "/Game/RogueRigs/FX"
NAME = "M_GroundAimZone"
PATH = FOLDER + "/" + NAME
TEXTURE = FOLDER + "/T_GroundAimCrosshair"

MASK_CODE = r"""// Ground aim zone (task-614): Shape 0 = flat rectangle at Fill; Shape 1 = disc: a ring RingW wide (share of the radius) inside
// the edge at RingOp over a fill at Fill. Edges antialiased over one pixel. Shape 2 (task-617): the disc plus the crosshair texture
// brightness, minus a 0.08 floor (compression noise of the black) and times XGain so the bars reach the ring opacity, x RingOp.
float d = length(UV - float2(0.5, 0.5)) * 2.0;
float aa = max(fwidth(d), 0.0001);
float inside = 1.0 - smoothstep(1.0 - aa, 1.0, d);
float ring = inside * smoothstep(1.0 - RingW - aa, 1.0 - RingW, d);
float disc = max(Fill * inside, RingOp * ring);
if (Shape > 1.5)
{
    float cross = saturate((max(Tex.r, max(Tex.g, Tex.b)) - 0.08) * XGain);
    return saturate(max(disc, cross * RingOp * inside));
}
return saturate(lerp(Fill, disc, saturate(Shape)));
"""

UV_CODE = r"""// Crosshair UVs (task-617): the texture scaled by S around the disc centre (clamped texture: black, so transparent, outside).
return (UV - float2(0.5, 0.5)) / max(S, 0.01) + float2(0.5, 0.5);
"""

SCALARS = (("Shape", 0.0), ("FillOpacity", 0.25), ("RingOpacity", 0.6), ("RingWidth", 0.02), ("CrosshairScale", 0.75), ("CrosshairGain", 2.5))


def log(msg):
    unreal.log_warning("{} {}".format(TAG, msg))


def connect(src, dst, input_name):
    if not MEL.connect_material_expressions(src, "", dst, input_name):
        raise RuntimeError("connect {} -> {}.{} failed".format(src.get_name(), dst.get_name(), input_name))


def custom(exprs, m, description, output_type, code, input_names, x, y):
    node = None
    for e in exprs:
        if isinstance(e, unreal.MaterialExpressionCustom) and str(e.get_editor_property("description")) == description:
            node = e
    node = node or MEL.create_material_expression(m, unreal.MaterialExpressionCustom, x, y)
    node.set_editor_property("description", description)
    node.set_editor_property("output_type", output_type)
    node.set_editor_property("code", code)
    ins = []
    for n in input_names:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        ins.append(ci)
    node.set_editor_property("inputs", ins)
    return node


def run():
    texture = unreal.EditorAssetLibrary.load_asset(TEXTURE) if unreal.EditorAssetLibrary.does_asset_exist(TEXTURE) else None
    if not texture:
        raise RuntimeError("missing {}: run Tools/unreal/import_ground_aim_crosshair.py first".format(TEXTURE))
    m = unreal.EditorAssetLibrary.load_asset(PATH) if unreal.EditorAssetLibrary.does_asset_exist(PATH) else None
    if not m:
        m = unreal.AssetToolsHelpers.get_asset_tools().create_asset(NAME, FOLDER, unreal.Material, unreal.MaterialFactoryNew())
        if not m:
            raise RuntimeError("create failed " + PATH)
        log("created " + PATH)
    exprs = list(MEL.get_material_expressions(m))

    def find(cls, name=None):
        for e in exprs:
            if isinstance(e, cls) and (name is None or str(e.get_editor_property("parameter_name")) == name):
                return e
        return None

    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_TRANSLUCENT)
    m.set_editor_property("two_sided", True)

    color = find(unreal.MaterialExpressionVectorParameter, "Color") or MEL.create_material_expression(m, unreal.MaterialExpressionVectorParameter, -700, -200)
    color.set_editor_property("parameter_name", "Color")
    color.set_editor_property("default_value", unreal.LinearColor(0.0, 0.85, 0.75, 1.0))

    uv = find(unreal.MaterialExpressionTextureCoordinate) or MEL.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -700, 50)
    params = {}
    y = 150
    for name, default in SCALARS:
        p = find(unreal.MaterialExpressionScalarParameter, name) or MEL.create_material_expression(m, unreal.MaterialExpressionScalarParameter, -700, y)
        p.set_editor_property("parameter_name", name)
        p.set_editor_property("default_value", default)
        params[name] = p
        y += 120

    tex = find(unreal.MaterialExpressionTextureSampleParameter2D, "Crosshair") or MEL.create_material_expression(
        m, unreal.MaterialExpressionTextureSampleParameter2D, -500, 800)
    tex.set_editor_property("parameter_name", "Crosshair")
    tex.set_editor_property("texture", texture)
    tex.set_editor_property("sampler_type", unreal.MaterialSamplerType.SAMPLERTYPE_COLOR)
    xuv = custom(exprs, m, "GroundAimCrosshairUV", unreal.CustomMaterialOutputType.CMOT_FLOAT2, UV_CODE, ("UV", "S"), -700, 800)
    connect(uv, xuv, "UV")
    connect(params["CrosshairScale"], xuv, "S")
    connect(xuv, tex, "UVs")

    mask = custom(exprs, m, "GroundAimZoneMask", unreal.CustomMaterialOutputType.CMOT_FLOAT1, MASK_CODE,
                  ("UV", "Shape", "Fill", "RingOp", "RingW", "Tex", "XGain"), -300, 200)
    connect(uv, mask, "UV")
    connect(params["Shape"], mask, "Shape")
    connect(params["FillOpacity"], mask, "Fill")
    connect(params["RingOpacity"], mask, "RingOp")
    connect(params["RingWidth"], mask, "RingW")
    connect(params["CrosshairGain"], mask, "XGain")
    if not MEL.connect_material_expressions(tex, "RGB", mask, "Tex"):
        raise RuntimeError("connect Crosshair.RGB -> mask.Tex failed")

    # The first task-617 build tinted the emissive by the texture colour (GroundAimZoneColor x Color); the owner correction keeps
    # one colour for the whole marker, so those nodes are removed on rerun.
    for e in exprs:
        if isinstance(e, unreal.MaterialExpressionMultiply) or (
                isinstance(e, unreal.MaterialExpressionCustom) and str(e.get_editor_property("description")) == "GroundAimZoneColor"):
            MEL.delete_material_expression(m, e)
            log("removed " + e.get_name())
    if not MEL.connect_material_property(color, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR):
        raise RuntimeError("emissive connect failed")
    if not MEL.connect_material_property(mask, "", unreal.MaterialProperty.MP_OPACITY):
        raise RuntimeError("opacity connect failed")

    MEL.recompile_material(m)
    if not unreal.EditorAssetLibrary.save_loaded_asset(m, only_if_is_dirty=False):
        raise RuntimeError("save failed")

    m2 = unreal.EditorAssetLibrary.load_asset(PATH)
    log("shading {} blend {} two_sided {}".format(m2.get_editor_property("shading_model"), m2.get_editor_property("blend_mode"),
                                                   m2.get_editor_property("two_sided")))
    em = MEL.get_material_property_input_node(m2, unreal.MaterialProperty.MP_EMISSIVE_COLOR)
    opn = MEL.get_material_property_input_node(m2, unreal.MaterialProperty.MP_OPACITY)
    log("emissive <- {}; opacity <- {}".format(em.get_name() if em else None, opn.get_name() if opn else None))
    log("scalars {}".format(MEL.get_scalar_parameter_names(m2)))
    log("textures {} default {}".format(MEL.get_texture_parameter_names(m2), texture.get_path_name()))


try:
    run()
    log("done")
except Exception as exc:
    log("error {}".format(exc))
    raise
