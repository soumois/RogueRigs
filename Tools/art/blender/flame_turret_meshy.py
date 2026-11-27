"""task-610-01: game-ready flame turret from the owner's Meshy mesh (Rusty Paint Cannon, owner 2026-11-27), split in two (Q2). Headless:
  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/flame_turret_meshy.py -- --in-fbx <meshy.fbx> --in-tex <meshy.png>
      --out-dir Art/Meshes/flame-turret [--height 65 | --nozzle-z 50] [--max-tris 16000] [--render-dir <dir>]
Steps: import, apply transforms, turn 180 degrees about Z so the nozzle points +X (the Meshy file has it on -X), find the
junction between the legs + blue column (base) and the dark turntable collar under the body (top): the largest empty height
band among the loose parts, the parts wholly under it are the base, every other part is the top (body, tank, pipe, nozzle,
collar). Rotation axis = the bounding-box centre in X and Y of the column top (base vertices in the 4 % of the height just
under the junction). Uniform scale: with --nozzle-z (used, task-610-02) the nozzle tip centre lands at that height (the
turret ShotHeight 50, so the flame apex is at the nozzle: 74 cm tall, 92 cm long); otherwise the mesh is --height cm tall.
SM_FlameTurretBase: pivot on the axis at the floor (lowest vertex). SM_FlameTurretTop: pivot on the same axis at the junction
height, so it turns in place on the column. Both one slot M_FlameTurretBody on the Meshy texture, unchanged (Q1: texture as is,
orange tank kept): copied to T_FlameTurret_BaseColor.png. Decimation only over --max-tris (turret budget of asset-pipeline).
Writes the two FBX, the texture and SM_FlameTurret.report.json (bounds, tris, UVs, slots, junction height and nozzle tip in cm
from the top pivot); with --render-dir, preview renders of the assembled turret and of the top turned 90 degrees (temporary).
Nothing is imported in Unreal."""
import bpy, bmesh, sys, os, shutil, math
from mathutils import Matrix

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
opt = {"--in-fbx": "", "--in-tex": "", "--out-dir": "", "--height": "65", "--nozzle-z": "0", "--max-tris": "16000", "--render-dir": ""}
for i in range(0, len(argv) - 1, 2):
    opt[argv[i]] = argv[i + 1]
for k in ("--in-fbx", "--in-tex", "--out-dir"):
    if not opt[k]:
        raise SystemExit("missing " + k)
OUT = os.path.abspath(opt["--out-dir"])
os.makedirs(OUT, exist_ok=True)
HEIGHT = float(opt["--height"])
NOZZLE_Z = float(opt["--nozzle-z"])
MAX_TRIS = int(opt["--max-tris"])
RD = os.path.abspath(opt["--render-dir"]) if opt["--render-dir"] else ""
warnings = []

objs = rr.import_fbx(opt["--in-fbx"])
if len(objs) != 1:
    raise SystemExit("expected one mesh, got %d" % len(objs))
ob = objs[0]
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
me = ob.data
tris_in = rr.tri_count(ob)
dims_in = rr.dimensions_cm(ob)
uv_in = [u.name for u in me.uv_layers]
slots_in = [m.name if m else None for m in me.materials]

# Nozzle from -X to +X (forward of the head).
me.transform(Matrix.Rotation(math.pi, 4, "Z"))

# Loose parts.
bm = bmesh.new()
bm.from_mesh(me)
bm.verts.ensure_lookup_table()
part_of = [-1] * len(bm.verts)
parts = []
for v in bm.verts:
    if part_of[v.index] >= 0:
        continue
    pid = len(parts)
    comp, stack = [v.index], [v]
    part_of[v.index] = pid
    while stack:
        x = stack.pop()
        for e in x.link_edges:
            o = e.other_vert(x)
            if part_of[o.index] < 0:
                part_of[o.index] = pid
                comp.append(o.index)
                stack.append(o)
    parts.append(comp)
bm.free()
co = [v.co.copy() for v in me.vertices]
zmin = min(c.z for c in co)
zmax = max(c.z for c in co)
H = zmax - zmin
pz = [(min(co[i].z for i in p), max(co[i].z for i in p)) for p in parts]

# Junction: in the lower 60 %, the height that no loose part crosses by more than TOL (the Meshy column top and the collar
# bottom overlap by a few millimetres); widest gap (or smallest overlap) wins. A part belongs to the base when its height
# centre is under the junction.
TOL = 0.01 * H
cuts = sorted({lo for lo, hi in pz} | {hi for lo, hi in pz})
best = None
for c in cuts:
    if c > zmin + 0.6 * H or c <= zmin + 0.1 * H:
        continue
    if any(lo < c - TOL and hi > c + TOL for lo, hi in pz):
        continue
    above = [lo for lo, hi in pz if (lo + hi) / 2 > c]
    below = [hi for lo, hi in pz if (lo + hi) / 2 <= c]
    if not above or not below:
        continue
    gap = min(above) - max(below)
    if best is None or gap > best[0]:
        best = (gap, max(below), min(above))
if best is None:
    raise SystemExit("no clean junction between base and top")
gap, base_top, top_bottom = best
junction = (base_top + top_bottom) / 2.0
base_parts = {i for i, (lo, hi) in enumerate(pz) if (lo + hi) / 2 <= junction}
straddle = [i for i, (lo, hi) in enumerate(pz) if lo < junction - TOL and hi > junction + TOL]
if straddle:
    raise SystemExit("parts cross the junction: %s" % straddle)

# Axis: X/Y centre of the base vertices just under the junction (the column top).
band = [co[i] for i, p in enumerate(part_of) if p in base_parts and co[i].z >= base_top - 0.04 * H]
ax = (min(c.x for c in band) + max(c.x for c in band)) / 2.0
ay = (min(c.y for c in band) + max(c.y for c in band)) / 2.0
# Nozzle: the top part holding the most forward vertex; tip = its front face centre.
front = max(range(len(co)), key=lambda i: co[i].x)
noz = [co[i] for i in parts[part_of[front]]]
nx = max(c.x for c in noz)
tipv = [c for c in noz if c.x >= nx - 0.01 * H]
if NOZZLE_Z > 0:
    # Q1 "buse vers 50 uu de haut": the nozzle tip centre lands at the ShotHeight of the turret (the flame cone apex height).
    scale = NOZZLE_Z / ((min(c.z for c in tipv) + max(c.z for c in tipv)) / 2 - zmin)
    HEIGHT = H * scale
else:
    scale = HEIGHT / H
tip = ((nx - ax) * scale, ((min(c.y for c in tipv) + max(c.y for c in tipv)) / 2 - ay) * scale,
       ((min(c.z for c in tipv) + max(c.z for c in tipv)) / 2 - junction) * scale)
noz_d = (max(c.z for c in tipv) - min(c.z for c in tipv)) * scale

# Two objects: base and top.
img = bpy.data.images.load(os.path.abspath(opt["--in-tex"]))
mat = bpy.data.materials.new("M_FlameTurretBody")
mat.use_nodes = True
nt = mat.node_tree
t = nt.nodes.new("ShaderNodeTexImage")
t.image = img
nt.links.new(t.outputs["Color"], nt.nodes.get("Principled BSDF").inputs["Base Color"])
nt.nodes.get("Principled BSDF").inputs["Roughness"].default_value = 0.7


def split_object(name, keep, pivot_z):
    o = ob.copy()
    o.data = ob.data.copy()
    o.name = o.data.name = name
    bpy.context.scene.collection.objects.link(o)
    b = bmesh.new()
    b.from_mesh(o.data)
    b.verts.ensure_lookup_table()
    bmesh.ops.delete(b, geom=[v for v in b.verts if keep(part_of[v.index]) is False], context="VERTS")
    b.to_mesh(o.data)
    b.free()
    o.data.transform(Matrix.Translation((-ax, -ay, -pivot_z)))
    o.data.transform(Matrix.Scale(scale, 4))
    o.data.materials.clear()
    o.data.materials.append(mat)
    for p in o.data.polygons:
        p.material_index = 0
    tris = rr.tri_count(o)
    if tris > MAX_TRIS:
        bpy.context.view_layer.objects.active = o
        mod = o.modifiers.new("dec", "DECIMATE")
        mod.decimate_type = "COLLAPSE"
        mod.ratio = MAX_TRIS / float(tris) * 0.98
        bpy.ops.object.modifier_apply(modifier=mod.name)
        warnings.append("%s decimated from %d to %d triangles" % (name, tris, rr.tri_count(o)))
    return o


base = split_object("SM_FlameTurretBase", lambda p: p in base_parts, zmin)
top = split_object("SM_FlameTurretTop", lambda p: p not in base_parts, junction)
bpy.data.objects.remove(ob)

shutil.copyfile(os.path.abspath(opt["--in-tex"]), os.path.join(OUT, "T_FlameTurret_BaseColor.png"))
# 1 Blender unit = 1 cm in the file: with the factory metre scene FBX_SCALE_UNITS would write metres as centimetres x100
# (task-606 trap: a 3200 uu grenade).
scene_scale = bpy.context.scene.unit_settings.scale_length
bpy.context.scene.unit_settings.scale_length = 0.01
for o in (base, top):
    rr.export_fbx(os.path.join(OUT, o.name + ".fbx"), [o])
    # path_mode COPY writes a copy of the texture into <name>.fbm: not needed (Unreal takes the texture PNG on its own).
    shutil.rmtree(os.path.join(OUT, o.name + ".fbm"), ignore_errors=True)
bpy.context.scene.unit_settings.scale_length = scene_scale


def bounds(o):
    vs = [v.co for v in o.data.vertices]
    return [round(min(v[a] for v in vs), 2) for a in range(3)], [round(max(v[a] for v in vs), 2) for a in range(3)]


bb, tb = bounds(base), bounds(top)
rep = rr.write_report(os.path.join(OUT, "SM_FlameTurret.report.json"), [base, top], warnings=warnings,
                      tris_in=tris_in, dimensions_in=dims_in, uv_layers_in=uv_in, slots_in=slots_in, height_cm=round(HEIGHT, 2), nozzle_z_cm=NOZZLE_Z,
                      scale=round(scale, 4), max_tris=MAX_TRIS, loose_parts=len(parts), base_parts=len(base_parts),
                      tris_base=rr.tri_count(base), tris_top=rr.tri_count(top),
                      junction_z_cm=round((junction - zmin) * scale, 2), junction_gap_cm=round(gap * scale, 2),
                      base_bounds_cm=bb, top_bounds_cm=tb,
                      nozzle_tip_from_top_pivot_cm=[round(x, 2) for x in tip], nozzle_mouth_cm=round(noz_d, 2),
                      pivots="base: rotation axis at the floor; top: rotation axis at the junction; forward +X = nozzle",
                      slots=["M_FlameTurretBody"], texture="T_FlameTurret_BaseColor.png (Meshy texture unchanged)",
                      texture_px=list(img.size))
print("FLAMEMESH " + str(rep))

if RD:
    os.makedirs(RD, exist_ok=True)
    jz = (junction - zmin) * scale
    top.location = (0, 0, jz)
    views = ((-35.0, 20.0), (0.0, 5.0), (90.0, 5.0), (0.0, 89.0))

    def render_set(prefix):
        for k, (az, el) in enumerate(views):
            for o in [o for o in bpy.data.objects if o.name.startswith("RR")]:
                bpy.data.objects.remove(o)
            rr.render_preview(os.path.join(RD, "%s_%d.png" % (prefix, k)), res=600, ortho_scale=HEIGHT * 1.6, azimuth=az,
                              elevation=el, distance=HEIGHT * 8, target=(0, 0, HEIGHT * 0.5))

    render_set("flame_rest")
    top.rotation_euler = (0, 0, math.radians(90))
    render_set("flame_turn90")
