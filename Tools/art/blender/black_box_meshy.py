"""task-577-04: game-ready black box from the owner's Meshy mesh (Rustbucket Scout Drone, proposal A crashed recorder pod). Headless:
  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/black_box_meshy.py -- --in-fbx <meshy.fbx> --in-tex <meshy.png>
      --out-dir Art/Meshes/black-box [--width 130] [--no-render]
Owner corrections 2026-11-21 (verbatim in vault black-box-mesh):
  1. the top antenna lamp is all white on its front (+Y in Meshy space): its head (above the mount) gets the +Y half replaced by
     the mirror of the -Y half (dark housing with a lens, the nozzle side), plane y = head centre, seam welded;
  2. the pink / magenta data slots (both sides, symmetric) go to their own material slot `chip` (blinks magenta in game): faces
     above CHIP_MIN_Z with a pink texel at a corner, an edge midpoint or the centre;
  3. the lamp lenses (pink texels of the head, both sides after the mirror) go to their own slot `lamp` (blinks white in game),
     with the cap of the head (faces looking up in its top CAP_DEPTH cm) so the beacon reads from the top-down camera.
Then: metres to centimetres, uniform scale so the larger horizontal side is --width cm (2 x 2 cells of 67 cm = 134), origin at
the bottom centre, no rotation (the data slots face -X and +X, the nozzle -Y; the game camera looks along +X and sees the -X
side). Export SM_BlackBoxPod.fbx (slots body, lamp, chip), T_BlackBoxPod_BaseColor.png (the Meshy texture, unchanged), report
json, renders in Saved/Scratch/black-box/renders (temporary). Blender only (numpy). Nothing is imported in Unreal."""
import bpy, bmesh, sys, os, json, math, colorsys, shutil
import numpy as np
from mathutils import Vector, Matrix

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
NO_RENDER = "--no-render" in argv
argv = [a for a in argv if a != "--no-render"]
opt = {"--in-fbx": "", "--in-tex": "", "--out-dir": "", "--width": "130"}
for i in range(0, len(argv) - 1, 2):
    opt[argv[i]] = argv[i + 1]
for k in ("--in-fbx", "--in-tex", "--out-dir"):
    if not opt[k]:
        raise SystemExit("missing " + k)
OUT = os.path.abspath(opt["--out-dir"])
os.makedirs(OUT, exist_ok=True)
WIDTH = float(opt["--width"])

HEAD_MIN_Z = 44.0   # cm above the bottom (Meshy size): the lamp head, above its mount
MERGE = 0.3         # cm: weld distance on the mirror seam
CHIP_MIN_Z = 12.0   # cm: pink texels below (inside the hull bottom) stay on the body
CAP_DEPTH = 2.5     # cm below the head top: the lamp cap
CAP_NORMAL_Z = 0.6  # cap faces look up
warnings = []

# ---------- import, metres -> cm, bottom centre ----------
objs = rr.import_fbx(opt["--in-fbx"])
if len(objs) != 1:
    raise SystemExit("expected one mesh, got %d" % len(objs))
ob = objs[0]
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
ob.data.transform(Matrix.Scale(100.0, 4))
vs = [v.co for v in ob.data.vertices]
ob.data.transform(Matrix.Translation((-(min(v.x for v in vs) + max(v.x for v in vs)) / 2,
                                      -(min(v.y for v in vs) + max(v.y for v in vs)) / 2, -min(v.z for v in vs))))
tris_in = rr.tri_count(ob)

bm = bmesh.new()
bm.from_mesh(ob.data)
uv = bm.loops.layers.uv.active
boundary_in = sum(1 for e in bm.edges if e.is_boundary)

src = bpy.data.images.load(opt["--in-tex"])
W, H = src.size
px = np.array(src.pixels[:], dtype=np.float32).reshape(H, W, 4)[:, :, :3]


def is_pink(rgb):
    h, s, v = colorsys.rgb_to_hsv(*[float(x) for x in rgb])
    return (h > 0.80 or h < 0.03) and s > 0.35 and v > 0.45


def sample(u):
    return px[min(H - 1, max(0, int(u[1] * H))), min(W - 1, max(0, int(u[0] * W)))]


def face_has_pink(f):
    pts = [l[uv].uv.copy() for l in f.loops]
    n = len(pts)
    c = sum(pts, Vector((0, 0))) / n
    samples = pts + [(pts[i] + pts[(i + 1) % n]) / 2 for i in range(n)] + [c] + [(p + c) / 2 for p in pts]
    return any(is_pink(sample(s)) for s in samples)


# ---------- fix 1: lamp head, +Y half <- mirror of the -Y half ----------
head = [v.co for v in bm.verts if v.co.z > HEAD_MIN_Z]
if not head:
    raise SystemExit("no lamp head above %.1f cm" % HEAD_MIN_Z)
hy = (min(p.y for p in head) + max(p.y for p in head)) / 2
geom = bm.verts[:] + bm.edges[:] + bm.faces[:]
bmesh.ops.bisect_plane(bm, geom=geom, plane_co=Vector((0, hy, 0)), plane_no=Vector((0, 1, 0)))
target = [f for f in bm.faces if f.calc_center_median().z > HEAD_MIN_Z and f.calc_center_median().y > hy]
source = [f for f in bm.faces if f.calc_center_median().z > HEAD_MIN_Z and f.calc_center_median().y < hy]
n_target, n_source = len(target), len(source)
bmesh.ops.delete(bm, geom=target, context="FACES")
dup = bmesh.ops.duplicate(bm, geom=source)
new_faces = [g for g in dup["geom"] if isinstance(g, bmesh.types.BMFace)]
for g in dup["geom"]:
    if isinstance(g, bmesh.types.BMVert):
        g.co.y = 2 * hy - g.co.y
bmesh.ops.reverse_faces(bm, faces=new_faces, flip_multires=False)
before = len(bm.verts)
seam = [v for v in bm.verts if v.is_boundary and abs(v.co.y - hy) < 0.05 and v.co.z > HEAD_MIN_Z - 1]
bmesh.ops.remove_doubles(bm, verts=seam, dist=MERGE)
welded = before - len(bm.verts)
boundary = sum(1 for e in bm.edges if e.is_boundary)
bmesh.ops.triangulate(bm, faces=[f for f in bm.faces if len(f.verts) > 4])

# ---------- slots: 0 body, 1 lamp (lens of the head), 2 chip (data slots) ----------
lamp_faces = chip_faces = cap_faces = 0
head_top = max(v.co.z for v in bm.verts)
for f in bm.faces:
    c = f.calc_center_median()
    # task-577-05 capture: the side lenses are edge-on from the game camera, so the head cap (faces looking up near the top) also
    # joins the lamp: the white beacon reads from above, the housing sides stay dark as the owner asked.
    if c.z > head_top - CAP_DEPTH and f.normal.z > CAP_NORMAL_Z:
        f.material_index = 1
        lamp_faces += 1
        cap_faces += 1
        continue
    if not face_has_pink(f):
        continue
    if c.z > HEAD_MIN_Z:
        f.material_index = 1
        lamp_faces += 1
    elif c.z > CHIP_MIN_Z:
        f.material_index = 2
        chip_faces += 1

TEX = os.path.join(OUT, "T_BlackBoxPod_BaseColor.png")
shutil.copyfile(opt["--in-tex"], TEX)
img = bpy.data.images.load(TEX)
ob.data.materials.clear()
mats = []
for name in ("body", "lamp", "chip"):
    m = bpy.data.materials.new(name)
    m.use_nodes = True
    tn = m.node_tree.nodes.new("ShaderNodeTexImage")
    tn.image = img
    m.node_tree.links.new(tn.outputs[0], m.node_tree.nodes["Principled BSDF"].inputs["Base Color"])
    ob.data.materials.append(m)
bm.to_mesh(ob.data)
bm.free()

vs = [v.co for v in ob.data.vertices]
span = max(max(v.x for v in vs) - min(v.x for v in vs), max(v.y for v in vs) - min(v.y for v in vs))
scale = WIDTH / span
ob.data.transform(Matrix.Scale(scale, 4))
vs = [v.co for v in ob.data.vertices]
ob.data.transform(Matrix.Translation((-(min(v.x for v in vs) + max(v.x for v in vs)) / 2,
                                      -(min(v.y for v in vs) + max(v.y for v in vs)) / 2, -min(v.z for v in vs))))
dims_cm = [round(max(v.co[i] for v in ob.data.vertices) - min(v.co[i] for v in ob.data.vertices), 2) for i in range(3)]
top_cm = dims_cm[2]
ob.data.transform(Matrix.Scale(0.01, 4))  # the exporter writes Blender units as metres (FBX_SCALE_UNITS)
ob.name = ob.data.name = "SM_BlackBoxPod"
if not lamp_faces:
    warnings.append("no lamp lens face found")
if not chip_faces:
    warnings.append("no data slot face found")
if boundary > boundary_in:
    warnings.append("%d open boundary edges after the mirror weld (%d in the Meshy input)" % (boundary, boundary_in))

FBX = os.path.join(OUT, "SM_BlackBoxPod.fbx")
rr.export_fbx(FBX, [ob])
rep = rr.write_report(os.path.join(OUT, "SM_BlackBoxPod.report.json"), [ob], materials=["body", "lamp", "chip"], warnings=warnings,
                      tris_in=tris_in, scale=round(scale, 4), head_mirror_plane_y_cm=round(hy, 2), head_faces_replaced=n_target,
                      head_faces_mirrored=n_source, welded_verts=welded, open_boundary_edges_in=boundary_in, open_boundary_edges=boundary,
                      lamp_slot_faces=lamp_faces, lamp_cap_faces=cap_faces, chip_slot_faces=chip_faces, texture=os.path.basename(TEX), texture_size=[W, H],
                      unreal_dimensions_cm=dims_cm)
print("BLACKBOXMESH", json.dumps(rep))

if not NO_RENDER:
    ob.data.transform(Matrix.Scale(100.0, 4))
    for i, m in enumerate(ob.data.materials):
        if i:
            bsdf = m.node_tree.nodes["Principled BSDF"]
            bsdf.inputs["Emission Color"].default_value = (1, 1, 1, 1) if i == 1 else (1, 0.05, 0.6, 1)
            bsdf.inputs["Emission Strength"].default_value = 3.0
    size = max(dims_cm)
    R = os.path.join(os.path.dirname(os.path.dirname(os.path.dirname(OUT))), "Saved", "Scratch", "black-box", "renders")
    os.makedirs(R, exist_ok=True)
    for name, az, el in [("nozzle_side", 0, 12), ("slot_side_a", 90, 12), ("front", 180, 12), ("slot_side_b", 270, 12),
                         ("top", 0, 88), ("game", 180, 55), ("lamp_front", 180, 20)]:
        kw = dict(res=700, ortho_scale=size * 1.3, azimuth=az, elevation=el, distance=size * 4, target=(0, 0, top_cm * 0.5))
        if name == "lamp_front":
            kw.update(ortho_scale=size * 0.35, target=(0, 0, top_cm * 0.9))
        rr.render_preview(os.path.join(R, name + ".png"), **kw)
