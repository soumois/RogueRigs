"""Player laser shot trail of task-562 (owner 2026-11-18, Q1 defaults, provisional).

Unreal Editor Python, headless, editor closed:

    node Tools/unreal/ue.js py Tools/unreal/shot_trail.py
    (arguments through env SHOTTRAIL_ARGS, e.g. "bp=/Game/RogueRigs/Blueprints/Weapons/BP_TurretBullet length=100 width=15")

Idempotent.
  - Builds M_PlayerShotTrail (/Game/RogueRigs/FX): Unlit, Additive, two sided, no shadow. Custom node ShotTrail(UV) ->
    Emissive: along the streak t = 1 at the bullet, 0 at the tail; colour pale white-green (Head) -> bright green (Body)
    -> dark green (Tail), times pow(t, Falloff) so the tail fades to transparent; width tapers from full at the bullet to
    nothing at the tail (soft edge). Scalar SwapUV / FlipU map the engine Plane UVs onto the flight axis (probed below).
    Vector SpawnData (custom primitive data 0..3, set at BeginPlay by the Blueprint graph to (spawn location, 1)) clips
    every pixel behind the spawn point, so the first frames do not draw the streak back through the miner or turret.
    The BeginPlay node (SetCustomPrimitiveDataVector4 on TrailMesh) is written through MCP, not by this script.
  - Adds (or updates) a StaticMeshComponent TrailMesh on the given projectile Blueprint (default BP_Projectile): engine
    Plane (100 x 100 uu, faces +Z) under the root capsule, scaled to length x width, its head at the bullet centre and
    its body behind it (-X, the actor faces its velocity), no collision, no shadow. It moves and dies with the bullet.
Lines tagged SHOTTRAIL.
"""

import os

import unreal

TAG = "SHOTTRAIL"
MEL = unreal.MaterialEditingLibrary
MAT_DIR = "/Game/RogueRigs/FX"
MAT_NAME = "M_PlayerShotTrail"
MAT_PATH = MAT_DIR + "/" + MAT_NAME
PLANE = "/Engine/BasicShapes/Plane"
COMPONENT = "TrailMesh"

# Player laser green family (task-464 reference): pale white-green head, bright green body, dark green tail. Linear.
HEAD = (0.75, 1.0, 0.70)
BODY = (0.12, 1.0, 0.10)
TAIL = (0.0, 0.18, 0.02)
GLOW = 4.0
FALLOFF = 1.0

CODE = r"""// Player shot trail (task-562): t = 1 at the bullet, 0 at the tail.
float2 uv = SwapUV > 0.5 ? UV.yx : UV;
float t = FlipU > 0.5 ? 1.0 - uv.x : uv.x;
t = saturate(t);
float d = abs(uv.y - 0.5) * 2.0;
float w = max(t, 0.001);
float shape = 1.0 - smoothstep(w * 0.55, w, d);
float3 c = t > 0.5 ? lerp(Body, Head, (t - 0.5) * 2.0) : lerp(Tail, Body, t * 2.0);
// No trail behind the point the bullet was spawned at (SpawnData.xyz, custom primitive data 0..3 written at BeginPlay
// by the Blueprint, w = 1 once written), so the first frames do not draw the streak back through the miner or turret.
float3 dir = normalize(FlightDir);
float behind = dot(WorldPos - SpawnData.xyz, dir);
float clip = SpawnData.w > 0.5 ? saturate(behind / 4.0) : 1.0;
return c * shape * pow(t, Falloff) * Glow * clip;
"""

LINES = []


def log(msg):
    line = "{} {}".format(TAG, msg)
    LINES.append(line)
    unreal.log_warning(line)


def args():
    out = {"bp": "/Game/RogueRigs/Blueprints/Weapons/BP_Projectile", "length": "160", "width": "15"}
    for a in os.environ.get("SHOTTRAIL_ARGS", "").split():
        k, _, v = a.partition("=")
        out[k] = v
    return out


def probe_plane_uv():
    """Return (swap, flip) so that uv.x runs along +X of the plane (1 at +X)."""
    sm = unreal.EditorAssetLibrary.load_asset(PLANE)
    md = sm.get_static_mesh_description(0)
    samples = []
    for i in range(md.get_vertex_instance_count()):
        vi = unreal.VertexInstanceID(i)
        v = md.get_vertex_instance_vertex(vi)
        p = md.get_vertex_position(v)
        uv = md.get_vertex_instance_uv(vi, 0)
        samples.append((p.x, p.y, uv.x, uv.y))
    log("plane uv samples " + " ".join("({:g},{:g})->({:g},{:g})".format(*s) for s in samples[:8]))
    # Correlation of U and V with X.
    def corr(ix, iu):
        lo = [s for s in samples if s[ix] < 0]
        hi = [s for s in samples if s[ix] > 0]
        return sum(s[iu] for s in hi) / len(hi) - sum(s[iu] for s in lo) / len(lo)
    cu, cv = corr(0, 2), corr(0, 3)
    swap = abs(cv) > abs(cu)
    flip = (cv if swap else cu) < 0
    log("plane uv along X: dU={:g} dV={:g} -> swap={} flip={}".format(cu, cv, swap, flip))
    return swap, flip


def build_material(swap, flip):
    """Create or update M_PlayerShotTrail in place (expressions are reused, never deleted: deleting asserts headless)."""
    if unreal.EditorAssetLibrary.does_asset_exist(MAT_PATH):
        m = unreal.EditorAssetLibrary.load_asset(MAT_PATH)
    else:
        m = unreal.AssetToolsHelpers.get_asset_tools().create_asset(MAT_NAME, MAT_DIR, unreal.Material, unreal.MaterialFactoryNew())
        log("material created " + MAT_PATH)
    m.set_editor_property("shading_model", unreal.MaterialShadingModel.MSM_UNLIT)
    m.set_editor_property("blend_mode", unreal.BlendMode.BLEND_ADDITIVE)
    m.set_editor_property("two_sided", True)
    exprs = list(MEL.get_material_expressions(m))

    def find(cls, name=None):
        for e in exprs:
            if type(e) is cls and (name is None or str(e.get_editor_property("parameter_name")) == name):
                return e
        return None

    def param(cls, name, x, y):
        e = find(cls, name)
        if e is None:
            e = MEL.create_material_expression(m, cls, x, y)
            e.set_editor_property("parameter_name", name)
        return e

    custom = find(unreal.MaterialExpressionCustom) or MEL.create_material_expression(m, unreal.MaterialExpressionCustom, -300, 0)
    custom.set_editor_property("code", CODE)
    custom.set_editor_property("output_type", unreal.CustomMaterialOutputType.CMOT_FLOAT3)
    custom.set_editor_property("description", "ShotTrail")
    uv = find(unreal.MaterialExpressionTextureCoordinate) or MEL.create_material_expression(m, unreal.MaterialExpressionTextureCoordinate, -700, -300)
    wp = find(unreal.MaterialExpressionWorldPosition) or MEL.create_material_expression(m, unreal.MaterialExpressionWorldPosition, -700, 570)
    axis = find(unreal.MaterialExpressionConstant3Vector) or MEL.create_material_expression(m, unreal.MaterialExpressionConstant3Vector, -900, 650)
    axis.set_editor_property("constant", unreal.LinearColor(1.0, 0.0, 0.0, 0.0))
    xf = find(unreal.MaterialExpressionTransform) or MEL.create_material_expression(m, unreal.MaterialExpressionTransform, -700, 650)
    xf.set_editor_property("transform_source_type", unreal.MaterialVectorCoordTransformSource.TRANSFORMSOURCE_LOCAL)
    xf.set_editor_property("transform_type", unreal.MaterialVectorCoordTransform.TRANSFORM_WORLD)
    if not MEL.connect_material_expressions(axis, "", xf, ""):
        raise RuntimeError("connect axis failed")
    colours = {"Head": HEAD, "Body": BODY, "Tail": TAIL}
    scalars = {"Glow": GLOW, "Falloff": FALLOFF, "SwapUV": 1.0 if swap else 0.0, "FlipU": 1.0 if flip else 0.0}
    nodes = {}
    for i, (n, c) in enumerate(colours.items()):
        e = param(unreal.MaterialExpressionVectorParameter, n, -700, -200 + 150 * i)
        e.set_editor_property("default_value", unreal.LinearColor(c[0], c[1], c[2], 1.0))
        nodes[n] = (e, "")
    for i, (n, v) in enumerate(scalars.items()):
        e = param(unreal.MaterialExpressionScalarParameter, n, -700, 250 + 80 * i)
        e.set_editor_property("default_value", v)
        nodes[n] = (e, "")
    spawn = param(unreal.MaterialExpressionVectorParameter, "SpawnData", -700, 730)
    spawn.set_editor_property("default_value", unreal.LinearColor(0.0, 0.0, 0.0, 0.0))
    spawn.set_editor_property("use_custom_primitive_data", True)
    spawn.set_editor_property("primitive_data_index", 0)
    nodes["SpawnData"] = (spawn, "RGBA")
    nodes["UV"] = (uv, "")
    nodes["WorldPos"] = (wp, "")
    nodes["FlightDir"] = (xf, "")
    names = ["UV", "Head", "Body", "Tail", "Glow", "Falloff", "SwapUV", "FlipU", "WorldPos", "FlightDir", "SpawnData"]
    inputs = []
    for n in names:
        ci = unreal.CustomInput()
        ci.set_editor_property("input_name", n)
        inputs.append(ci)
    custom.set_editor_property("inputs", inputs)
    for n in names:
        src, out = nodes[n]
        if not MEL.connect_material_expressions(src, out, custom, n):
            raise RuntimeError("connect {} failed".format(n))
    if not MEL.connect_material_property(custom, "", unreal.MaterialProperty.MP_EMISSIVE_COLOR):
        raise RuntimeError("connect emissive failed")
    MEL.recompile_material(m)
    unreal.EditorAssetLibrary.save_asset(MAT_PATH, only_if_is_dirty=False)
    log("material {}: glow={:g} falloff={:g} swap={} flip={} spawn clip on CPD 0..3".format(MAT_PATH, GLOW, FALLOFF, swap, flip))
    return m


def handles_of(bp):
    sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
    out = []
    for h in sub.k2_gather_subobject_data_for_blueprint(bp):
        data = unreal.SubobjectDataBlueprintFunctionLibrary.get_data(h)
        out.append((h, unreal.SubobjectDataBlueprintFunctionLibrary.get_object(data)))
    return sub, out


def setup_component(bp_path, mat, length, width):
    bp = unreal.EditorAssetLibrary.load_asset(bp_path)
    sub, hs = handles_of(bp)
    comp = None
    root = None
    for h, o in hs:
        if o is None:
            continue
        extra = ""
        if isinstance(o, unreal.StaticMeshComponent):
            s = o.get_editor_property("relative_scale3d")
            mesh = o.get_editor_property("static_mesh")
            extra = " mesh={} scale=({:g},{:g},{:g})".format(mesh.get_name() if mesh else None, s.x, s.y, s.z)
        log("component {} {}{}".format(o.get_name(), o.get_class().get_name(), extra))
        if isinstance(o, unreal.StaticMeshComponent) and o.get_name().startswith(COMPONENT):
            comp = o
        if isinstance(o, unreal.CapsuleComponent) and root is None:
            root = h
    if comp is None:
        if root is None:
            raise RuntimeError("no root capsule in " + bp_path)
        params = unreal.AddNewSubobjectParams(parent_handle=root, new_class=unreal.StaticMeshComponent, blueprint_context=bp)
        h, fail = sub.add_new_subobject(params)
        if not unreal.SubobjectDataBlueprintFunctionLibrary.is_handle_valid(h):
            raise RuntimeError("add component failed: {}".format(fail))
        sub.rename_subobject(h, unreal.Text(COMPONENT))
        comp = unreal.SubobjectDataBlueprintFunctionLibrary.get_object(unreal.SubobjectDataBlueprintFunctionLibrary.get_data(h))
        log("component added " + comp.get_name())
    comp.set_editor_property("static_mesh", unreal.EditorAssetLibrary.load_asset(PLANE))
    comp.set_editor_property("override_materials", [mat])
    comp.set_editor_property("relative_location", unreal.Vector(-length / 2.0, 0.0, 0.0))
    comp.set_editor_property("relative_rotation", unreal.Rotator(0.0, 0.0, 0.0))
    comp.set_editor_property("relative_scale3d", unreal.Vector(length / 100.0, width / 100.0, 1.0))
    comp.set_collision_profile_name("NoCollision")
    comp.set_editor_property("generate_overlap_events", False)
    comp.set_editor_property("cast_shadow", False)
    unreal.BlueprintEditorLibrary.compile_blueprint(bp)
    unreal.EditorAssetLibrary.save_asset(bp_path, only_if_is_dirty=False)
    loc = comp.get_editor_property("relative_location")
    sc = comp.get_editor_property("relative_scale3d")
    log("{} {}: loc=({:g},{:g},{:g}) scale=({:g},{:g},{:g}) mat={} shadow={}".format(
        bp_path, comp.get_name(), loc.x, loc.y, loc.z, sc.x, sc.y, sc.z, mat.get_name(), comp.get_editor_property("cast_shadow")))


def main():
    a = args()
    swap, flip = probe_plane_uv()
    mat = build_material(swap, flip)
    setup_component(a["bp"], mat, float(a["length"]), float(a["width"]))
    log("done")


try:
    main()
except Exception as exc:
    log("error {}".format(exc))
    raise
