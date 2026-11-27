"""task-609-01: game-ready arc turret from the owner's Meshy mesh (Rustbolt Beacon, owner 2026-11-27). Headless:
  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/arc_turret_meshy.py -- --in-fbx <meshy.fbx> --in-tex <meshy.png>
      --out-dir Art/Meshes/arc-turret [--height 90] [--max-tris 16000] [--render-dir <dir>]
Steps: import, apply transforms, find the orb (the loose part holding the highest vertex, about as wide as tall), pivot on the
orb's vertical axis at the lowest vertex (base centre on the floor), uniform scale to --height cm (Q1: the orb centre lands at
the placeholder Muzzle height, 78), no rotation, decimation only over --max-tris (turret budget of asset-pipeline).
Two material slots (Q2): 0 M_ArcTurretBody (Meshy texture), 1 M_ArcTurretOrb (the orb faces; its own emissive material in
Unreal). Baked glow cleaned in the body texture (Q2): the saturated azure of the orb dimmed to dark metal, and the pale blue haze
(blue-tinted light pixels) turned to the neutral off-white of the paint, and the light ring painted on the body around the orb
(top plate and socket, within 2 orb radii) made a hard-edged dark gunmetal collar, so the body does not glow.
Writes SM_ArcTurret.fbx, T_ArcTurret_BaseColor.png (cleaned), SM_ArcTurret.report.json (with the orb centre in cm from the
pivot); with --render-dir, preview renders of the source and the result (temporary). Nothing is imported in Unreal."""
import bpy, bmesh, sys, os
import numpy as np
from mathutils import Matrix

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
opt = {"--in-fbx": "", "--in-tex": "", "--out-dir": "", "--height": "90", "--max-tris": "16000", "--render-dir": ""}
for i in range(0, len(argv) - 1, 2):
    opt[argv[i]] = argv[i + 1]
for k in ("--in-fbx", "--in-tex", "--out-dir"):
    if not opt[k]:
        raise SystemExit("missing " + k)
OUT = os.path.abspath(opt["--out-dir"])
os.makedirs(OUT, exist_ok=True)
HEIGHT = float(opt["--height"])
MAX_TRIS = int(opt["--max-tris"])
RD = os.path.abspath(opt["--render-dir"]) if opt["--render-dir"] else ""
warnings = []

objs = rr.import_fbx(opt["--in-fbx"])
if len(objs) != 1:
    raise SystemExit("expected one mesh, got %d" % len(objs))
ob = objs[0]
ob.name = "SM_ArcTurret"
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
me = ob.data
tris_in = rr.tri_count(ob)
dims_in = rr.dimensions_cm(ob)

# Orb = the loose part holding the highest vertex.
bm = bmesh.new()
bm.from_mesh(me)
bm.verts.ensure_lookup_table()
top = max(bm.verts, key=lambda v: v.co.z)
orb_verts, stack = {top.index}, [top]
while stack:
    x = stack.pop()
    for e in x.link_edges:
        o = e.other_vert(x)
        if o.index not in orb_verts:
            orb_verts.add(o.index)
            stack.append(o)
bm.free()
oc = [me.vertices[i].co for i in orb_verts]
omn = [min(c[a] for c in oc) for a in range(3)]
omx = [max(c[a] for c in oc) for a in range(3)]
osz = [omx[a] - omn[a] for a in range(3)]
if max(osz) > 1.35 * min(osz):
    raise SystemExit("orb part is not round: size %s" % osz)
orb_centre = [(omn[a] + omx[a]) / 2 for a in range(3)]
zmin = min(v.co.z for v in me.vertices)
zmax = max(v.co.z for v in me.vertices)
scale = HEIGHT / (zmax - zmin)
me.transform(Matrix.Translation((-orb_centre[0], -orb_centre[1], -zmin)))
me.transform(Matrix.Scale(scale, 4))
orb_centre_cm = [0.0, 0.0, round((orb_centre[2] - zmin) * scale, 2)]
orb_diameter_cm = round(sum(osz) / 3 * scale, 2)

# Materials: body slot 0, orb slot 1 (faces whose vertices are all in the orb part).
img = bpy.data.images.load(os.path.abspath(opt["--in-tex"]))
W, H = img.size
src = np.array(img.pixels[:], dtype=np.float32).reshape(H, W, 4)


def textured_material(name, image):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    nt = m.node_tree
    bsdf = nt.nodes.get("Principled BSDF")
    t = nt.nodes.new("ShaderNodeTexImage")
    t.image = image
    nt.links.new(t.outputs["Color"], bsdf.inputs["Base Color"])
    bsdf.inputs["Roughness"].default_value = 0.7
    return m


# Cleaned body texture.
r, g, b = src[..., 0], src[..., 1], src[..., 2]
lum = 0.3 * r + 0.55 * g + 0.15 * b
# Azure glow (orb colour bled onto the body): blue well above green; teal paint has green close to blue.
t_az = np.clip((b - g - 0.15) / 0.15, 0, 1) * np.clip((b - 0.4) / 0.2, 0, 1)
# Pale blue haze: light pixels tinted blue; the paint off-white is warm (red >= blue).
t_hz = np.clip((b - r - 0.03) / 0.10, 0, 1) * np.clip((np.minimum(np.minimum(r, g), b) - 0.35) / 0.15, 0, 1)
t_hz = t_hz * (1 - t_az)
dark = np.array([0.16, 0.18, 0.19], dtype=np.float32)
out = src.copy()
for c in range(3):
    neutral = lum * (1.0, 0.97, 0.9)[c] * 0.92
    out[..., c] = out[..., c] * (1 - t_hz) + neutral * t_hz
    out[..., c] = out[..., c] * (1 - t_az) + dark[c] * t_az

# Socket glow: the light ring painted around the orb on the body (top plate and socket) reads as a halo. Every body pixel
# closer than COLLAR x the orb radius to the orb centre (distance interpolated over each triangle) becomes a hard-edged dark
# gunmetal collar that keeps a little of the painted shading; beyond it the paint is untouched (style-guide A1, task-609-01:
# no soft falloff, which read as soot). The ring on the top plate lies at about 1.7 to 2.0 radii.
COLLAR = 2.0
orb_r = orb_diameter_cm / 2
oz = orb_centre_cm[2]
me.calc_loop_triangles()
uvd = me.uv_layers.active.data
near_w = np.zeros((H, W), dtype=np.float32)
for tri in me.loop_triangles:
    if all(v in orb_verts for v in tri.vertices):
        continue
    d = [((me.vertices[v].co.x) ** 2 + (me.vertices[v].co.y) ** 2 + (me.vertices[v].co.z - oz) ** 2) ** 0.5 for v in tri.vertices]
    if min(d) >= orb_r * COLLAR:
        continue
    uv = [(uvd[l].uv[0] * W, uvd[l].uv[1] * H) for l in tri.loops]
    x0 = max(0, int(min(p[0] for p in uv)) - 2); x1 = min(W - 1, int(max(p[0] for p in uv)) + 2)
    y0 = max(0, int(min(p[1] for p in uv)) - 2); y1 = min(H - 1, int(max(p[1] for p in uv)) + 2)
    if x1 < x0 or y1 < y0:
        continue
    xs, ys = np.meshgrid(np.arange(x0, x1 + 1) + 0.5, np.arange(y0, y1 + 1) + 0.5)
    (ax, ay), (bx, by), (cx, cy) = uv
    den = (by - cy) * (ax - cx) + (cx - bx) * (ay - cy)
    if abs(den) < 1e-9:
        continue
    l1 = ((by - cy) * (xs - cx) + (cx - bx) * (ys - cy)) / den
    l2 = ((cy - ay) * (xs - cx) + (ax - cx) * (ys - cy)) / den
    l3 = 1 - l1 - l2
    pad = -1.5 / max(1.0, abs(den) ** 0.5)  # a pixel or two of bleed over the UV edge
    inside = (l1 >= pad) & (l2 >= pad) & (l3 >= pad)
    val = ((l1 * d[0] + l2 * d[1] + l3 * d[2]) < orb_r * COLLAR) * inside
    sub = near_w[y0:y1 + 1, x0:x1 + 1]
    np.maximum(sub, val, out=sub)
olum = 0.3 * out[..., 0] + 0.55 * out[..., 1] + 0.15 * out[..., 2]
shade = 0.8 + 0.5 * np.clip(olum, 0, 1)
for c in range(3):
    out[..., c] = out[..., c] * (1 - near_w) + dark[c] * shade * near_w
px_socket = int((near_w > 0.5).sum())
if RD:
    # Debug (temporary): the near-orb mask in red over the source texture.
    os.makedirs(RD, exist_ok=True)
    dbg = src.copy()
    dbg[..., 0] = np.maximum(dbg[..., 0], near_w)
    di = bpy.data.images.new("dbg", W, H, alpha=True)
    di.pixels[:] = dbg.ravel()
    di.filepath_raw = os.path.join(RD, "near_mask.png")
    di.file_format = "PNG"
    di.save()
clean = bpy.data.images.new("T_ArcTurret_BaseColor", W, H, alpha=True)
clean.pixels[:] = out.ravel()
tex_path = os.path.join(OUT, "T_ArcTurret_BaseColor.png")
clean.filepath_raw = tex_path
clean.file_format = "PNG"
clean.save()
px_azure = int((t_az > 0.5).sum())
px_haze = int((t_hz > 0.5).sum())

body = textured_material("M_ArcTurretBody", clean)
orb = bpy.data.materials.new("M_ArcTurretOrb")
orb.use_nodes = True
onodes = orb.node_tree.nodes
obsdf = onodes.get("Principled BSDF")
obsdf.inputs["Base Color"].default_value = (0.3, 0.6, 1.0, 1)
obsdf.inputs["Emission Color"].default_value = (0.45, 0.75, 1.0, 1)
obsdf.inputs["Emission Strength"].default_value = 3.0
me.materials.clear()
me.materials.append(body)
me.materials.append(orb)
orb_faces = 0
for p in me.polygons:
    if all(v in orb_verts for v in p.vertices):
        p.material_index = 1
        orb_faces += 1
    else:
        p.material_index = 0
orb_tris = sum(len(p.vertices) - 2 for p in me.polygons if p.material_index == 1)

if tris_in > MAX_TRIS:
    mod = ob.modifiers.new("dec", "DECIMATE")
    mod.decimate_type = "COLLAPSE"
    mod.ratio = MAX_TRIS / float(tris_in) * 0.98
    bpy.ops.object.modifier_apply(modifier=mod.name)
    warnings.append("decimated from %d to %d triangles" % (tris_in, rr.tri_count(ob)))

fbx = os.path.join(OUT, "SM_ArcTurret.fbx")
# 1 Blender unit = 1 cm in the file: with the factory metre scene FBX_SCALE_UNITS would write metres as centimetres x100
# (task-606 trap: a 3200 uu grenade).
scene_scale = bpy.context.scene.unit_settings.scale_length
bpy.context.scene.unit_settings.scale_length = 0.01
rr.export_fbx(fbx, [ob])
bpy.context.scene.unit_settings.scale_length = scene_scale
vs = [v.co for v in me.vertices]
bmin = [round(min(v[a] for v in vs), 2) for a in range(3)]
bmax = [round(max(v[a] for v in vs), 2) for a in range(3)]
rep = rr.write_report(os.path.join(OUT, "SM_ArcTurret.report.json"), [ob], warnings=warnings,
                      tris_in=tris_in, dimensions_in=dims_in, height_cm=HEIGHT, max_tris=MAX_TRIS,
                      pivot="orb vertical axis, lowest vertex", bounds_min_cm=bmin, bounds_max_cm=bmax,
                      orb_centre_cm=orb_centre_cm, orb_diameter_cm=orb_diameter_cm, orb_faces=orb_faces, orb_tris=orb_tris,
                      slots=["M_ArcTurretBody", "M_ArcTurretOrb"], texture_px=[W, H],
                      cleaned_px={"azure": px_azure, "haze": px_haze, "socket": px_socket})
print("ARCMESH " + str(rep))

if RD:
    os.makedirs(RD, exist_ok=True)
    views = ((-35.0, 20.0), (145.0, 20.0), (0.0, 80.0))
    tgt = (0, 0, HEIGHT * 0.5)

    def render_set(prefix):
        for k, (az, el) in enumerate(views):
            # setup_preview adds a camera and a sun each call: drop the previous ones so every view has the same light.
            for o in [o for o in bpy.data.objects if o.name.startswith("RR")]:
                bpy.data.objects.remove(o)
            rr.render_preview(os.path.join(RD, "%s_%d.png" % (prefix, k)), res=700, ortho_scale=HEIGHT * 1.35, azimuth=az,
                              elevation=el, distance=HEIGHT * 6, target=tgt)

    render_set("arc_clean")
    # Source texture on the body, same views, for the before/after.
    body.node_tree.nodes["Image Texture"].image = img
    render_set("arc_source")
