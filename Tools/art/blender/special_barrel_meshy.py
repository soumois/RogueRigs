"""task-578-02: game-ready special barrel from the owner's Meshy mesh (Explosive Cargo Crate). Headless:
  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/special_barrel_meshy.py -- --in-fbx <meshy.fbx> --in-tex <meshy.png>
      --ref <proposal C png> --out-dir Art/Meshes/special-barrel [--no-render]
Owner corrections 2026-11-21 (verbatim in vault special-barrel-mesh):
  1. orange of the picked proposal C: orange texels get the hue, saturation and value medians of the lit orange of --ref;
  2. lighter metal edges: sharp edges (dihedral >= EDGE_ANGLE) between grey faces are drawn lighter in the texture, about 2 px wide;
  3. +Y face (Meshy input space; opposite the warning sign face -Y): its -X half replaced by the mirror of its +X half;
  4. -X face (the strap fading away): replaced by the mirror of the +X face (mirror plane x = 0), the sign face slab excluded;
  5. the white beacon lamp on top gets its own material slot `lamp` (owner addition 2026-11-21: it blinks orange in game).
Then: metres to centimetres, rotation -90 deg about Z (sign face -Y -> -X, the side the game camera sees, CameraYaw 0),
origin at the bottom centre, export SM_SpecialBarrel.fbx (slots body, lamp), T_SpecialBarrel_BaseColor.png, report json, renders.
Blender only (numpy). Nothing is imported in Unreal."""
import bpy, bmesh, sys, os, json, math, colorsys
import numpy as np
from mathutils import Vector, Matrix

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
NO_RENDER = "--no-render" in argv
argv = [a for a in argv if a != "--no-render"]
opt = {"--in-fbx": "", "--in-tex": "", "--ref": "", "--out-dir": ""}
for i in range(0, len(argv) - 1, 2):
    opt[argv[i]] = argv[i + 1]
for k in opt:
    if not opt[k]:
        raise SystemExit("missing " + k)
OUT = os.path.abspath(opt["--out-dir"])
os.makedirs(OUT, exist_ok=True)

FACE_SLAB = 20.0      # cm from the centre: a face slab is |coord| > FACE_SLAB on its axis
SIGN_GUARD = -25.0    # cm: the -X fix keeps y < SIGN_GUARD (the sign face slab) as it is
MERGE = 0.8           # cm: weld distance at the mirror seams
EDGE_ANGLE = 50.0     # deg: sharp edge threshold for the light edge lines
EDGE_PX = 0.7         # half width in texels of a light edge line
EDGE_MIX = 0.4       # lerp toward EDGE_COLOUR on the line
EDGE_COLOUR = np.array([0.93, 0.93, 0.92])
warnings = []

# ---------- import, metres -> cm ----------
objs = rr.import_fbx(opt["--in-fbx"])
if len(objs) != 1:
    raise SystemExit("expected one mesh, got %d" % len(objs))
ob = objs[0]
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
ob.data.transform(Matrix.Scale(100.0, 4))
tris_in = rr.tri_count(ob)

bm = bmesh.new()
bm.from_mesh(ob.data)
uv = bm.loops.layers.uv.active
boundary_in = sum(1 for e in bm.edges if e.is_boundary)


def bisect(co, no):
    geom = bm.verts[:] + bm.edges[:] + bm.faces[:]
    bmesh.ops.bisect_plane(bm, geom=geom, plane_co=co, plane_no=no)


def centroid(f):
    return f.calc_center_median()


def mirror_region(in_target, in_source, axis):
    """Delete faces whose centroid passes in_target, copy faces passing in_source mirrored on `axis` (plane at 0)."""
    target = [f for f in bm.faces if in_target(centroid(f))]
    source = [f for f in bm.faces if in_source(centroid(f))]
    n_t, n_s = len(target), len(source)
    bmesh.ops.delete(bm, geom=target, context="FACES")
    dup = bmesh.ops.duplicate(bm, geom=source)
    new_faces = [g for g in dup["geom"] if isinstance(g, bmesh.types.BMFace)]
    new_verts = [g for g in dup["geom"] if isinstance(g, bmesh.types.BMVert)]
    for v in new_verts:
        v.co[axis] = -v.co[axis]
    bmesh.ops.reverse_faces(bm, faces=new_faces, flip_multires=False)
    return n_t, n_s, new_verts


# fix 3: +Y face, -X half <- mirror of +X half
bisect(Vector((0, 0, 0)), Vector((1, 0, 0)))
bisect(Vector((0, FACE_SLAB, 0)), Vector((0, 1, 0)))
t3 = mirror_region(lambda c: c.y > FACE_SLAB and c.x < 0, lambda c: c.y > FACE_SLAB and c.x > 0, 0)
# fix 4: -X face <- mirror of +X face, sign slab excluded
bisect(Vector((-FACE_SLAB, 0, 0)), Vector((1, 0, 0)))
bisect(Vector((FACE_SLAB, 0, 0)), Vector((1, 0, 0)))
bisect(Vector((0, SIGN_GUARD, 0)), Vector((0, 1, 0)))
t4 = mirror_region(lambda c: c.x < -FACE_SLAB and c.y > SIGN_GUARD, lambda c: c.x > FACE_SLAB and c.y > SIGN_GUARD, 0)
before = len(bm.verts)
# weld only the open vertices lying on a cut plane (the mirror seams), never the details of the Meshy surface
PLANES = [(0, 0.0), (1, FACE_SLAB), (0, -FACE_SLAB), (0, FACE_SLAB), (1, SIGN_GUARD)]
seam = [v for v in bm.verts if v.is_boundary and any(abs(v.co[a] - p) < 0.05 for a, p in PLANES)]
bmesh.ops.remove_doubles(bm, verts=seam, dist=MERGE)
welded = before - len(bm.verts)
boundary = sum(1 for e in bm.edges if e.is_boundary)
bmesh.ops.triangulate(bm, faces=[f for f in bm.faces if len(f.verts) > 4])

# ---------- texture ----------
src = bpy.data.images.load(opt["--in-tex"])
W, H = src.size
px = np.array(src.pixels[:], dtype=np.float32).reshape(H, W, 4)[:, :, :3]  # sRGB values (non-colour read below)


def to_hsv(a):
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    mx = a.max(-1); mn = a.min(-1); d = mx - mn
    h = np.zeros_like(mx)
    m = d > 1e-6
    rm = m & (mx == r); gm = m & (mx == g) & ~rm; bm_ = m & ~rm & ~gm
    h[rm] = ((g[rm] - b[rm]) / d[rm]) % 6
    h[gm] = (b[gm] - r[gm]) / d[gm] + 2
    h[bm_] = (r[bm_] - g[bm_]) / d[bm_] + 4
    h = h / 6.0
    s = np.where(mx > 1e-6, d / np.maximum(mx, 1e-6), 0)
    return h, s, mx


def from_hsv(h, s, v):
    i = np.floor(h * 6).astype(int) % 6
    f = h * 6 - np.floor(h * 6)
    p = v * (1 - s); q = v * (1 - f * s); t = v * (1 - (1 - f) * s)
    out = np.zeros(h.shape + (3,), dtype=np.float32)
    for k, (a, b, c) in enumerate([(v, t, p), (q, v, p), (p, v, t), (p, q, v), (t, p, v), (v, p, q)]):
        m = i == k
        out[m, 0] = a[m]; out[m, 1] = b[m]; out[m, 2] = c[m]
    return out


def orange_mask(h, s, v):
    return (h > 0.0) & (h < 0.11) & (s > 0.5) & (v > 0.3)


ref = bpy.data.images.load(opt["--ref"])
rw, rh = ref.size
rp = np.array(ref.pixels[:], dtype=np.float32).reshape(rh, rw, 4)[:, :, :3]
rh_, rs_, rv_ = to_hsv(rp)
rm = orange_mask(rh_, rs_, rv_)
ref_v = rv_[rm]
lit = rm & (rv_ >= np.median(ref_v))
target = (float(np.median(rh_[lit])), float(np.median(rs_[lit])), float(np.median(rv_[lit])))

th, ts, tv = to_hsv(px)
tm = orange_mask(th, ts, tv)
tlit = tm & (tv >= np.median(tv[tm]))
source = (float(np.median(th[tlit])), float(np.median(ts[tlit])), float(np.median(tv[tlit])))
nh = np.where(tm, (th + (target[0] - source[0])) % 1.0, th)
ns = np.where(tm, np.clip(ts * (target[1] / max(source[1], 1e-4)), 0, 1), ts)
nv = np.where(tm, np.clip(tv * (target[2] / max(source[2], 1e-4)), 0, 1), tv)
out = from_hsv(nh, ns, nv)
out = np.where(tm[..., None], out, px)
orange_texels = int(tm.sum())


def texel(uvc):
    x = min(W - 1, max(0, int(uvc[0] * W)))
    y = min(H - 1, max(0, int(uvc[1] * H)))
    return x, y


def face_rgb(f):
    cols = [px[texel(l[uv].uv)[1], texel(l[uv].uv)[0]] for l in f.loops]
    c = Vector(f.calc_center_median())
    return np.mean(cols, axis=0)


def is_grey(rgb):
    h, s, v = colorsys.rgb_to_hsv(*[float(x) for x in rgb])
    return s < 0.22


# lamp faces: white-ish and in the top 15 % of the height
zmin = min(v.co.z for v in bm.verts); zmax = max(v.co.z for v in bm.verts)
lamp_faces = []
for f in bm.faces:
    rgb = face_rgb(f)
    h, s, v = colorsys.rgb_to_hsv(*[float(x) for x in rgb])
    if v > 0.72 and s < 0.18 and f.calc_center_median().z > zmin + 0.80 * (zmax - zmin):
        lamp_faces.append(f)
for f in lamp_faces:
    f.material_index = 1

# light edge lines between grey faces
grey = {f.index: is_grey(face_rgb(f)) for f in bm.faces}
bm.faces.index_update()
grey = {f.index: is_grey(face_rgb(f)) for f in bm.faces}
edge_count = 0
acc = np.zeros((H, W), dtype=np.float32)
for e in bm.edges:
    if len(e.link_faces) != 2:
        continue
    f1, f2 = e.link_faces
    if not (grey[f1.index] and grey[f2.index]) or f1.material_index == 1 or f2.material_index == 1:
        continue
    if math.degrees(f1.normal.angle(f2.normal, 0)) < EDGE_ANGLE:
        continue
    edge_count += 1
    for f in (f1, f2):
        uvs = [l[uv].uv.copy() for l in f.loops if l.vert in e.verts]
        if len(uvs) != 2:
            continue
        a = np.array([uvs[0][0] * W, uvs[0][1] * H]); b = np.array([uvs[1][0] * W, uvs[1][1] * H])
        n = int(max(2, np.linalg.norm(b - a) * 2))
        for t in np.linspace(0, 1, n):
            p = a + (b - a) * t
            x0, y0 = int(p[0]), int(p[1])
            for yy in range(y0 - 2, y0 + 3):
                for xx in range(x0 - 2, x0 + 3):
                    if 0 <= xx < W and 0 <= yy < H:
                        d = math.hypot(xx + 0.5 - p[0], yy + 0.5 - p[1])
                        w = max(0.0, min(1.0, EDGE_PX + 0.5 - d))
                        if w > acc[yy, xx]:
                            acc[yy, xx] = w
# lines only on grey texels (never paint over the orange or the sign)
oh, os_, ov = to_hsv(out)
acc *= (os_ < 0.25)
out = out * (1 - EDGE_MIX * acc[..., None]) + EDGE_COLOUR * (EDGE_MIX * acc[..., None])

TEX = os.path.join(OUT, "T_SpecialBarrel_BaseColor.png")
img = bpy.data.images.new("T_SpecialBarrel_BaseColor", W, H, alpha=False)
img.colorspace_settings.name = "sRGB"
rgba = np.concatenate([out, np.ones((H, W, 1), dtype=np.float32)], axis=-1)
img.pixels[:] = rgba.ravel()
img.filepath_raw = TEX
img.file_format = "PNG"
img.save()

# ---------- materials (slots exist before the bmesh is written back, else index 1 is clamped), orientation, pivot ----------
ob.data.materials.clear()
body = bpy.data.materials.new("body"); body.use_nodes = True
tn = body.node_tree.nodes.new("ShaderNodeTexImage"); tn.image = img
body.node_tree.links.new(tn.outputs[0], body.node_tree.nodes["Principled BSDF"].inputs["Base Color"])
lamp = rr.make_material("lamp", (1.0, 0.55, 0.15), roughness=0.4)
ob.data.materials.append(body)
ob.data.materials.append(lamp)
bm.to_mesh(ob.data)
bm.free()
ob.data.transform(Matrix.Rotation(math.radians(-90.0), 4, "Z"))
vs = [v.co for v in ob.data.vertices]
cx = (min(v.x for v in vs) + max(v.x for v in vs)) / 2
cy = (min(v.y for v in vs) + max(v.y for v in vs)) / 2
cz = min(v.z for v in vs)
ob.data.transform(Matrix.Translation((-cx, -cy, -cz)))
# The exporter writes Blender units as metres (FBX_SCALE_UNITS): back from centimetres so Unreal gets the size in cm.
dims_cm = [round(max(v.co[i] for v in ob.data.vertices) - min(v.co[i] for v in ob.data.vertices), 2) for i in range(3)]
ob.data.transform(Matrix.Scale(0.01, 4))
ob.name = ob.data.name = "SM_SpecialBarrel"
if not lamp_faces:
    warnings.append("no lamp face found")
if boundary:
    warnings.append("%d open boundary edges after the mirror welds (%d in the Meshy input)" % (boundary, boundary_in))

FBX = os.path.join(OUT, "SM_SpecialBarrel.fbx")
rr.export_fbx(FBX, [ob])
rep = rr.write_report(os.path.join(OUT, "SM_SpecialBarrel.report.json"), [ob], materials=["body", "lamp"], warnings=warnings,
                      tris_in=tris_in, orange_source_hsv=source, orange_target_hsv=target, orange_texels=orange_texels,
                      light_edges=edge_count, lamp_faces=len(lamp_faces), mirror_plusY=t3[:2], mirror_minusX=t4[:2],
                      welded_verts=welded, open_boundary_edges_in=boundary_in, open_boundary_edges=boundary, texture=os.path.basename(TEX), texture_size=[W, H], unreal_dimensions_cm=dims_cm,
                      lamp_slot_faces=sum(1 for p_ in ob.data.polygons if p_.material_index == 1))
print("SPECIALBARRELMESH", json.dumps(rep))

if not NO_RENDER:
    size = max(rr.dimensions_cm(ob))
    R = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(OUT))), "Saved", "Scratch", "special-barrel", "renders")  # temporary previews
    os.makedirs(R, exist_ok=True)
    for name, az, el in [("front_signface", -90, 15), ("right", 0, 15), ("back", 90, 15), ("left", 180, 15), ("top", -90, 85), ("game", -90, 50)]:
        rr.render_preview(os.path.join(R, name + ".png"), res=700, ortho_scale=size * 1.35, azimuth=az, elevation=el,
                          distance=size * 4, target=(0, 0, size * 0.45))
