"""task-606-01: game-ready grenade from the owner's Meshy mesh (Rusty Teal Grenade, owner 2026-11-27). Headless:
  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/grenade_meshy.py -- --in-fbx <meshy.fbx> --in-tex <meshy.png>
      --out-dir Art/Meshes/grenade [--size 32] [--max-tris 4000] [--render-dir <dir>]
Steps: import, apply transforms, uniform scale so the longest side is --size cm (Q1: the 32 uu placeholder sphere), origin at
the bounding-box centre (the shell spins about it), decimate (collapse, UVs kept) only when over --max-tris, no rotation.
Export SM_Grenade.fbx (one slot), T_Grenade_BaseColor.png (the Meshy texture, unchanged), SM_Grenade.report.json; with
--render-dir, three textured preview renders (temporary). Blender only. Nothing is imported in Unreal."""
import bpy, sys, os, shutil
from mathutils import Matrix

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
opt = {"--in-fbx": "", "--in-tex": "", "--out-dir": "", "--size": "32", "--max-tris": "4000", "--render-dir": ""}
for i in range(0, len(argv) - 1, 2):
    opt[argv[i]] = argv[i + 1]
for k in ("--in-fbx", "--in-tex", "--out-dir"):
    if not opt[k]:
        raise SystemExit("missing " + k)
OUT = os.path.abspath(opt["--out-dir"])
os.makedirs(OUT, exist_ok=True)
SIZE = float(opt["--size"])
MAX_TRIS = int(opt["--max-tris"])
warnings = []

objs = rr.import_fbx(opt["--in-fbx"])
if len(objs) != 1:
    raise SystemExit("expected one mesh, got %d" % len(objs))
ob = objs[0]
ob.name = "SM_Grenade"
bpy.context.view_layer.objects.active = ob
ob.select_set(True)
bpy.ops.object.transform_apply(location=True, rotation=True, scale=True)
tris_in = rr.tri_count(ob)
dims_in = rr.dimensions_cm(ob)

vs = [v.co for v in ob.data.vertices]
mn = [min(v[a] for v in vs) for a in range(3)]
mx = [max(v[a] for v in vs) for a in range(3)]
centre = [(mn[a] + mx[a]) / 2 for a in range(3)]
longest = max(mx[a] - mn[a] for a in range(3))
ob.data.transform(Matrix.Translation((-centre[0], -centre[1], -centre[2])))
ob.data.transform(Matrix.Scale(SIZE / longest, 4))

if tris_in > MAX_TRIS:
    mod = ob.modifiers.new("dec", "DECIMATE")
    mod.decimate_type = "COLLAPSE"
    mod.ratio = MAX_TRIS / float(tris_in) * 0.98
    bpy.ops.object.modifier_apply(modifier=mod.name)
    warnings.append("decimated from %d to %d triangles" % (tris_in, rr.tri_count(ob)))

# One textured material (also used by the preview renders).
mat =bpy.data.materials.new("M_Grenade")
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

fbx = os.path.join(OUT, "SM_Grenade.fbx")
# 1 Blender unit = 1 cm in the file: with the factory metre scene FBX_SCALE_UNITS would write 32 m (3200 uu in Unreal).
scene_scale = bpy.context.scene.unit_settings.scale_length
bpy.context.scene.unit_settings.scale_length = 0.01
rr.export_fbx(fbx, [ob])
bpy.context.scene.unit_settings.scale_length = scene_scale
shutil.copyfile(opt["--in-tex"], os.path.join(OUT, "T_Grenade_BaseColor.png"))
rep = rr.write_report(os.path.join(OUT, "SM_Grenade.report.json"), [ob], warnings=warnings,
                      tris_in=tris_in, dimensions_in=dims_in, size_cm=SIZE, max_tris=MAX_TRIS, pivot="bounds centre",
                      texture_px=list(img.size))
print("GRENADEMESH " + str(rep))

if opt["--render-dir"]:
    rd = os.path.abspath(opt["--render-dir"])
    os.makedirs(rd, exist_ok=True)
    for k, (az, el) in enumerate(((-35.0, 28.0), (145.0, 28.0), (0.0, 85.0))):
        rr.render_preview(os.path.join(rd, "grenade_%d.png" % k), res=600, ortho_scale=45.0, azimuth=az, elevation=el,
                          distance=200.0, target=(0, 0, 0))
