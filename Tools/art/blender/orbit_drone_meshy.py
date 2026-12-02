"""task-621-01: game-ready escort drone from the owner's Meshy mesh (Rusty Space Hopper, owner 2026-12-02). Headless:
  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/orbit_drone_meshy.py -- --in-fbx <meshy.fbx> --in-tex <meshy.png>
      --out-dir Art/Meshes/orbit-drone [--yaw 90] [--width 60] [--max-tris 3000] [--render-dir <dir>]
Steps: import, apply transforms, turn by --yaw degrees about the vertical so the robot front (teal visor band with vents, -Y as delivered) is +X (the
orbit drones code yaws each mesh so +X points along the orbit), uniform scale so the largest width seen from above
(max of the X and Y extents) is --width cm (task-621 Q2: the 60 uu placeholder disc), origin at the bounding-box centre
(robot centre), decimate (collapse, UVs kept) only when over --max-tris. Export SM_OrbitDrone.fbx (one slot) with the
0.01 scene unit scale fix of task-606, T_OrbitDrone_BaseColor.png (the Meshy texture, unchanged, Q3),
SM_OrbitDrone.report.json; with --render-dir, preview renders from +X, -X, -Y, +Y and above (temporary).
Blender only. Nothing is imported in Unreal."""
import bpy, bmesh, sys, os, shutil, math
from mathutils import Matrix

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
opt = {"--in-fbx": "", "--in-tex": "", "--out-dir": "", "--yaw": "90", "--width": "60", "--max-tris": "3000",
       "--render-dir": ""}
for i in range(0, len(argv) - 1, 2):
    opt[argv[i]] = argv[i + 1]
for k in ("--in-fbx", "--in-tex", "--out-dir"):
    if not opt[k]:
        raise SystemExit("missing " + k)
OUT = os.path.abspath(opt["--out-dir"])
os.makedirs(OUT, exist_ok=True)
YAW = float(opt["--yaw"])
WIDTH = float(opt["--width"])
MAX_TRIS = int(opt["--max-tris"])
warnings = []

objs = rr.import_fbx(opt["--in-fbx"])
if len(objs) != 1:
    raise SystemExit("expected one mesh, got %d" % len(objs))
ob = objs[0]
ob.name = "SM_OrbitDrone"
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
tris_in = rr.tri_count(ob)
dims_in = rr.dimensions_cm(ob)
uv_layers = [uv.name for uv in ob.data.uv_layers]
slots_in = [s.material.name if s.material else None for s in ob.material_slots]
bm = bmesh.new()
bm.from_mesh(ob.data)
loose = 0
seen = set()
for f in bm.faces:
    if f.index in seen:
        continue
    loose += 1
    stack = [f]
    seen.add(f.index)
    while stack:
        cur = stack.pop()
        for e in cur.edges:
            for g in e.link_faces:
                if g.index not in seen:
                    seen.add(g.index)
                    stack.append(g)
bm.free()

if YAW:
    ob.data.transform(Matrix.Rotation(math.radians(YAW), 4, "Z"))
vs = [v.co for v in ob.data.vertices]
mn = [min(v[a] for v in vs) for a in range(3)]
mx = [max(v[a] for v in vs) for a in range(3)]
centre = [(mn[a] + mx[a]) / 2 for a in range(3)]
top_width = max(mx[0] - mn[0], mx[1] - mn[1])
ob.data.transform(Matrix.Translation((-centre[0], -centre[1], -centre[2])))
ob.data.transform(Matrix.Scale(WIDTH / top_width, 4))

if tris_in > MAX_TRIS:
    mod = ob.modifiers.new("dec", "DECIMATE")
    mod.decimate_type = "COLLAPSE"
    mod.ratio = MAX_TRIS / float(tris_in) * 0.98
    bpy.ops.object.modifier_apply(modifier=mod.name)
    warnings.append("decimated from %d to %d triangles" % (tris_in, rr.tri_count(ob)))

# One textured material (also used by the preview renders).
mat = bpy.data.materials.new("M_OrbitDrone")
mat.use_nodes = True
nt = mat.node_tree
bsdf = nt.nodes.get("Principled BSDF")
img = bpy.data.images.load(os.path.abspath(opt["--in-tex"]))
tex = nt.nodes.new("ShaderNodeTexImage")
tex.image = img
nt.links.new(tex.outputs["Color"], bsdf.inputs["Base Color"])
bsdf.inputs["Roughness"].default_value = 0.7
ob.data.materials.clear()
ob.data.materials.append(mat)

fbx = os.path.join(OUT, "SM_OrbitDrone.fbx")
# 1 Blender unit = 1 cm in the file (task-606 fix): with the factory metre scene the export would be 100 times too big.
scene_scale = bpy.context.scene.unit_settings.scale_length
bpy.context.scene.unit_settings.scale_length = 0.01
rr.export_fbx(fbx, [ob])
bpy.context.scene.unit_settings.scale_length = scene_scale
shutil.copyfile(opt["--in-tex"], os.path.join(OUT, "T_OrbitDrone_BaseColor.png"))
rep = rr.write_report(os.path.join(OUT, "SM_OrbitDrone.report.json"), [ob], warnings=warnings,
                      tris_in=tris_in, dimensions_in=dims_in, uv_layers_in=uv_layers, slots_in=slots_in,
                      loose_parts_in=loose, yaw_deg=YAW, top_width_cm=WIDTH, max_tris=MAX_TRIS,
                      pivot="bounds centre", texture_px=list(img.size))
print("ORBITDRONEMESH " + str(rep))

if opt["--render-dir"]:
    rd = os.path.abspath(opt["--render-dir"])
    os.makedirs(rd, exist_ok=True)
    for name, (az, el) in (("px", (90.0, 10.0)), ("nx", (-90.0, 10.0)), ("ny", (0.0, 10.0)), ("py", (180.0, 10.0)),
                           ("top", (0.0, 89.0)), ("threeq", (60.0, 35.0))):
        rr.render_preview(os.path.join(rd, "orbit_drone_%s.png" % name), res=500, ortho_scale=WIDTH * 1.5,
                          azimuth=az, elevation=el, distance=200.0, target=(0, 0, 0))
