"""M_GroundAimZone: placeholder material of the ground aim zone of lobbed weapons (task-614-02, owner 2026-11-27, provisional).

Run headless, editor closed:  node Tools/unreal/ue.js py Tools/unreal/ground_aim_zone_material.py

Idempotent: creates /Game/RogueRigs/FX/M_GroundAimZone when missing, else reuses its nodes. Unlit, translucent, two sided, no 2D
art. URRGroundAimZoneComponent draws it on engine Planes laid flat on the floor and pushes every parameter per plane:
  - Color (vector) -> Emissive Color (component: player-side teal, linear (0, 0.85, 0.75));
  - Shape (scalar): 0 = flat rectangle at FillOpacity (the strip), 1 = disc (the landing circle);
  - FillOpacity (scalar): strip opacity, or the disc fill;
  - RingOpacity, RingWidth (scalars): ring inside the disc edge, RingWidth as a share of the radius (1 = the whole disc);
  - Custom node GroundAimZoneMask(UV, Shape, Fill, RingOp, RingW) -> Opacity, edges antialiased with fwidth.
Lines tagged GROUNDAIMZONE.
"""

import unreal

TAG = "GROUNDAIMZONE"
MEL = unreal.MaterialEditingLibrary
FOLDER = "/Game/RogueRigs/FX"
NAME = "M_GroundAimZone"
PATH = FOLDER + "/" + NAME

MASK_CODE = r"""// Ground aim zone (task-614): Shape 0 = flat rectangle at Fill; Shape 1 = disc: a ring RingW wide (share of the radius) inside
// the edge at RingOp over a fill at Fill. Edges antialiased over one pixel.
float d = length(UV - float2(0.5, 0.5)) * 2.0;
float aa = max(fwidth(d), 0.0001);
float inside = 1.0 - smoothstep(1.0 - aa, 1.0, d);
float ring = inside * smoothstep(1.0 - RingW - aa, 1.0 - RingW, d);
float disc = max(Fill * inside, RingOp * ring);
return saturate(lerp(Fill, disc, saturate(Shape)));
"""

SCALARS = (("Shape", 0.0), ("FillOpacity", 0.25), ("RingOpacity", 0.6), ("RingWidth", 0.02))


def log(msg):
    unreal.log_warning("{} {}".format(TAG, msg))


def connect(src, dst, input_name):
    if not MEL.connect_material_expressions(src, "", dst, input_name):
        raise RuntimeError("connect {} -> {}.{} failed".format(src.get_name(), dst.get_name(), input_name))


def run():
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

    mask = None
    for e in exprs:
        if isinstance(e, unreal.MaterialExpressionCustom) and str(e.get_editor_property("description")) == "GroundAimZoneMask":
            mask = e
    mask = mask or MEL.create_material_expression(m, unreal.MaterialExpressionCustom, -300, 200)
    mask.set_editor_property("description", "GroundAimZoneMask")
    mask.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT1)
    mask.set_editor_property("code", MASK_CODE)
    ins = []
    for n in ("UV", "Shape", "Fill", "RingOp", "RingW"):
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        ins.append(ci)
    mask.set_editor_property("inputs", ins)
    connect(uv, mask, "UV")
    connect(params["Shape"], mask, "Shape")
    connect(params["FillOpacity"], mask, "Fill")
    connect(params["RingOpacity"], mask, "RingOp")
    connect(params["RingWidth"], mask, "RingW")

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


try:
    run()
    log("done")
except Exception as exc:
    log("error {}".format(exc))
    raise
