"""Rare ore vein and shard meshes, Blender route, crew-built (task-579-03, owner 2026-12-02: no Meshy).

  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/rare_ore.py -- [--outdir Art/Meshes/rare-ore] [--no-preview] [--blend <path>]

Look reference: proposal C (Art/Source/rare-ore/20261121-152748-rare-ore-1.png vein, 20261121-152854-rare-ore-1.png shard);
shape Q7 and variant count Q8 of task-579 (objective-variants): one vein mesh, one shard mesh.

Second pass (owner 2026-12-02, after the first preview: "c'est toujours posé dessus ... posé à plat sur la roche qu'intégré"): the
flat emerald plates over the cell are replaced by ore that grows out of the rock mass, like the Duskite deposit crystals
(ore_deposit.py): chunky faceted hexagonal emerald crystals sunk deep into the rock, a cluster bursting out of the top of the cell
and crystals breaking out of its four faces near the top edge (they overhang the wall edge, so the wall silhouette breaks when seen
from the steep game camera), rooted in a jagged dark emerald seam cracked into the rock top (round 3: the heaved rock wedges read as legs and were removed).

SM_RareOreVein_01: the grid draws the rock cell itself; this mesh adds the crystals and the heaved rock. Pivot = cell centre on the
floor top (z = 0), like ARRRareOreVein; cell 67 x 67, rock top 153. Built near four-fold so a random quarter turn per vein (Q8)
always shows crystals to the floor; crystal parts inside a neighbouring rock cell stay hidden in it.
Slots: emerald_body (crystal sides), emerald_tip (tip facets: pale mint core, emissive in Unreal), emerald_seam (the crack in the top).

SM_RareOreShard_01: a broken-off piece of the vein, about 30 cm, emerald crystals alone (task-622, owner 2026-12-02 "Retirer la
roche": the lilac rock nub is gone): four crystals from one root, cut flat at z = 0 (the broken base it rests on, body slot), the
main one leaning about 18 degrees off vertical, and a small lighter emerald core crystal between them. Pivot at the bounding-box centre.
Slots: shard_body, shard_tip, shard_core (task-620: the core crystal has its own slot; task-622: shard_rock removed).

Third pass (task-620, owner 2026-12-02): no crystal on the four faces (FACE_CRYSTALS emptied), the top cluster leans capped so nothing
hangs over the edge; tip colours barely apart from the body.

Flat shading, flat colour per slot (final colours in the Unreal material instances), UV0 `UVMap` (planar), UV1 `LightMap`
(smart project). FBX in centimetres (rr.export_fbx). Writes <outdir>/<name>.fbx and <name>.report.json, previews in <outdir>/preview."""
import json, math, os, random, sys

import bpy, bmesh
from mathutils import Matrix, Vector

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
OUTDIR = os.path.abspath(argv[argv.index("--outdir") + 1]) if "--outdir" in argv else os.path.join(ROOT, "Art", "Meshes", "rare-ore")
BLEND = os.path.abspath(argv[argv.index("--blend") + 1]) if "--blend" in argv else None
PREVIEW = "--no-preview" not in argv

H = 33.5            # half cell
TOP = 153.0         # rock top (grid BlockHeight)
CHAMFER = 8.0       # top chamfer: the face edge sits 8 uu under the top
PROFILE = [(0.0, 9.0), (73.0, 4.0), (131.0, 1.5), (TOP - CHAMFER, 0.0)]   # (z, outward offset of the face from the cell border)
SINK = 14.0         # how deep a crystal base goes into the rock
TOP_L, TOP_R = 1.35, 1.15     # top cluster length / radius scale (first in-game look: the cluster read too small beside a Duskite deposit)
FACE_L, FACE_R = 1.2, 1.1     # face crystal length / radius scale
SEED = 579

# task-620 (owner Q2, Q3): tips barely apart from the body; the shard core is its own slot, a lighter emerald, never white.
COL = {"emerald_body": "#0B7A47", "emerald_tip": "#108650", "emerald_seam": "#043822",
       "shard_body": "#0B7A47", "shard_tip": "#108650", "shard_rock": "#7E66A8", "shard_core": "#23A866"}


def face_offset(z):
    if z <= PROFILE[0][0]:
        return PROFILE[0][1]
    for (z0, o0), (z1, o1) in zip(PROFILE, PROFILE[1:]):
        if z <= z1:
            t = (z - z0) / (z1 - z0)
            return o0 + (o1 - o0) * t
    t = min(1.0, (z - (TOP - CHAMFER)) / CHAMFER)
    return -CHAMFER * t


class Mesh:
    def __init__(self, name, slots):
        self.name, self.slots = name, slots
        self.verts, self.faces, self.mats = [], [], []

    def add(self, pts, faces_with_mat):
        o = len(self.verts)
        self.verts += [tuple(p) for p in pts]
        for f, m in faces_with_mat:
            self.faces.append(tuple(i + o for i in f))
            self.mats.append(m)

    def build(self, clip_z=None):
        me = bpy.data.meshes.new(self.name)
        me.from_pydata(self.verts, [], self.faces)
        me.update()
        for s in self.slots:
            mat = bpy.data.materials.get(s) or rr.make_material(s, COL[s])
            me.materials.append(mat)
        for p, m in zip(me.polygons, self.mats):
            p.material_index = m
        bm = bmesh.new()
        bm.from_mesh(me)
        if clip_z is not None:
            # task-622: a flat broken base. Everything under clip_z is cut away and each cut loop is capped (slot 0, body).
            res = bmesh.ops.bisect_plane(bm, geom=bm.verts[:] + bm.edges[:] + bm.faces[:], dist=1e-4,
                                         plane_co=(0, 0, clip_z), plane_no=(0, 0, 1), clear_inner=True)
            cut = [e for e in res["geom_cut"] if isinstance(e, bmesh.types.BMEdge)]
            caps = bmesh.ops.holes_fill(bm, edges=cut, sides=0)["faces"]
            for f in caps:
                f.material_index = 0
        bmesh.ops.triangulate(bm, faces=bm.faces)
        bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
        bm.to_mesh(me)
        bm.free()
        for p in me.polygons:
            p.use_smooth = False
        ob = bpy.data.objects.new(self.name, me)
        bpy.context.collection.objects.link(ob)
        uv = me.uv_layers.new(name="UVMap")
        for l in me.loops:
            x, y, z = me.vertices[l.vertex_index].co
            uv.data[l.index].uv = ((x + y) / 100.0, z / 100.0)
        me.uv_layers.new(name="LightMap")
        me.uv_layers.active = me.uv_layers["LightMap"]
        bpy.ops.object.select_all(action="DESELECT")
        bpy.context.view_layer.objects.active = ob
        ob.select_set(True)
        bpy.ops.object.mode_set(mode="EDIT")
        bpy.ops.mesh.select_all(action="SELECT")
        bpy.ops.uv.smart_project(angle_limit=math.radians(66), island_margin=0.02)
        bpy.ops.object.mode_set(mode="OBJECT")
        me.uv_layers.active = me.uv_layers["UVMap"]
        return ob


def frame(direction):
    """Rotation taking +Z to `direction`."""
    d = Vector(direction).normalized()
    return Vector((0, 0, 1)).rotation_difference(d).to_matrix()


def crystal(mesh, rng, base, direction, length, r, body=0, tip=1, sink=SINK):
    """A faceted hexagonal crystal (ore_deposit.py crystal_geo): straight prism, a slightly narrower shoulder ring, pointed tip.
    `base` is where it leaves the surface; it starts `sink` behind it along -direction (set into the rock)."""
    m = frame(direction)
    d = Vector(direction).normalized()
    origin = Vector(base) - d * sink
    L = length + sink
    rot = rng.uniform(0, math.pi / 3)

    def ring(rad, z):
        out = []
        for k in range(6):
            a = rot + k * math.pi / 3
            j = rad * rng.uniform(0.88, 1.1)
            out.append(origin + m @ Vector((j * math.cos(a), j * math.sin(a), z)))
        return out

    shoulder = L - max(r * 1.25, length * 0.24)
    pts = ring(r, 0) + ring(r * rng.uniform(0.86, 0.95), shoulder)
    pts.append(origin + m @ Vector((rng.uniform(-.15, .15) * r, rng.uniform(-.15, .15) * r, L)))
    pts.append(origin)
    faces = []
    for k in range(6):
        n = (k + 1) % 6
        faces.append(((k, n, 6 + n, 6 + k), body))
        faces.append(((6 + k, 6 + n, 12), tip))
        faces.append(((n, k, 13), body))
    mesh.add(pts, faces)


def chunk(mesh, rng, centre, size, height, tilt_dir, tilt_deg, slot, n=5, sink=6.0):
    """A broken rock wedge: an irregular n-gon block with a faceted top, sunk `sink`, tilted `tilt_deg` toward `tilt_dir` (radians)."""
    rot = rng.uniform(0, 2 * math.pi)
    bottom, top = [], []
    for k in range(n):
        a = rot + 2 * math.pi * k / n + rng.uniform(-0.3, 0.3)
        rx = size * rng.uniform(0.7, 1.1)
        ry = size * rng.uniform(0.45, 0.75)
        x, y = rx * math.cos(a), ry * math.sin(a)
        bottom.append(Vector((x, y, -sink)))
        top.append(Vector((x * rng.uniform(0.7, 0.9), y * rng.uniform(0.7, 0.9), height * rng.uniform(0.55, 1.0))))
    peak = Vector((rng.uniform(-0.2, 0.2) * size, rng.uniform(-0.2, 0.2) * size, height * rng.uniform(1.0, 1.25)))
    tilt = Matrix.Rotation(math.radians(tilt_deg), 3, Vector((-math.sin(tilt_dir), math.cos(tilt_dir), 0)))
    spin = Matrix.Rotation(tilt_dir, 3, "Z")
    pts = [Vector(centre) + tilt @ (spin @ p) for p in bottom + top + [peak]]
    faces = [(tuple(range(n))[::-1], slot)]
    for i in range(n):
        j = (i + 1) % n
        faces.append(((i, j, n + j, n + i), slot))
        faces.append(((n + i, n + j, 2 * n), slot))
    mesh.add(pts, faces)


def polar(deg, lean_deg):
    a, l = math.radians(deg), math.radians(lean_deg)
    return Vector((math.sin(l) * math.cos(a), math.sin(l) * math.sin(a), math.cos(l)))


def rotz(v, k):
    x, y, z = v
    for _ in range(k % 4):
        x, y = -y, x
    return Vector((x, y, z))


# Top cluster: (x, y, length above the top, radius, lean deg, lean azimuth deg)
# task-620 (owner 2026-12-02, Q1): roots pulled in and leans capped at 30 degrees so every crystal grows out of the top and none hangs
# over the faces or reads as detached near the edge.
TOP_CLUSTER = [
    (2, -2, 64, 12.5, 8, 25),
    (-12, 10, 46, 10, 20, 135),
    (12, 12, 40, 9, 22, 55),
    (-10, -13, 36, 9, 22, 235),
    (14, -12, 32, 8, 26, 315),
    (-17, -1, 24, 7, 28, 180),
    (18, 2, 20, 6.5, 30, 5),
    (0, 18, 18, 6, 30, 95),
    (-2, -19, 16, 5.5, 30, 265),
]
# Face crystals per face k (rotated k quarter turns): (u along the face, z where it leaves the face, length, radius, up-tilt deg, side deg)
# task-620 (owner 2026-12-02, Q1 "pas de cristaux sur le versant"): no face crystal any more; the faces are plain rock.
FACE_CRYSTALS = [[], [], [], []]
# Heaved rock wedges on the top: (x, y, size, height, tilt deg); tilted away from the cell centre
TOP_CHUNKS = []   # removed after critic round 3 (thin wedges read as legs); the top seam replaces them


def build_vein():
    rng = random.Random(SEED)
    m = Mesh("SM_RareOreVein_01", ["emerald_body", "emerald_tip", "emerald_seam"])
    n = 0
    for x, y, L, r, lean, az in TOP_CLUSTER:
        crystal(m, rng, (x, y, TOP), polar(az, lean), L * TOP_L, r * TOP_R, sink=SINK + 6)
        n += 1
    for k, items in enumerate(FACE_CRYSTALS):
        for u, z, L, r, up, side in items:
            out = Vector((math.cos(math.radians(up)) * math.cos(math.radians(side)),
                          math.cos(math.radians(up)) * math.sin(math.radians(side)), math.sin(math.radians(up))))
            base = Vector((H + face_offset(z), u, z))
            crystal(m, rng, rotz(base, k), rotz(out, k), L * FACE_L, r * FACE_R)
            n += 1
    # Critic round 3: the heaved rock wedges read as thin legs from the game camera; replaced by the seam the crystals grow from: a
    # jagged dark emerald crack flush with the rock top (0.4 uu proud), around and between the crystal roots.
    seam = []
    for k in range(11):
        a = 2 * math.pi * k / 11 + rng.uniform(-0.12, 0.12)
        rad = (H - CHAMFER - 1.0) * (rng.uniform(0.85, 1.0) if k % 2 == 0 else rng.uniform(0.5, 0.68))
        seam.append(Vector((rad * math.cos(a), rad * math.sin(a), TOP + 0.4)))
    m.add(seam + [Vector((0, 0, TOP + 0.4))], [((i, (i + 1) % 11, 11), 2) for i in range(11)])
    return m.build(), n


def build_shard():
    rng = random.Random(SEED + 1)
    m = Mesh("SM_RareOreShard_01", ["shard_body", "shard_tip", "shard_core"])
    # task-622 (owner "Retirer la roche"): no rock nub; the crystals share one root just under z = 0 and the cut at z = 0 is the
    # flat broken base. A low fourth crystal widens the footprint the nub used to give.
    crystal(m, rng, (1.0, 0.0, 0.0), polar(0, 18), 28.0, 6.4, body=0, tip=1, sink=5.0)
    crystal(m, rng, (-4.0, 4.0, 0.0), polar(140, 38), 17.0, 4.6, body=0, tip=1, sink=4.0)
    crystal(m, rng, (-3.0, -4.5, 0.0), polar(235, 48), 14.0, 4.0, body=0, tip=1, sink=4.0)
    crystal(m, rng, (4.0, -3.5, 0.0), polar(320, 60), 11.0, 3.6, body=0, tip=1, sink=4.0)
    # core: a small crystal all in its own core slot (task-620: lighter emerald, dimmer, not white)
    crystal(m, rng, (-2.0, -0.5, 0.0), polar(200, 14), 15.0, 3.6, body=2, tip=2, sink=4.0)
    ob = m.build(clip_z=0.0)
    bb = [ob.matrix_world @ Vector(c) for c in ob.bound_box]
    ctr = sum(bb, Vector()) / 8.0
    ob.data.transform(Matrix.Translation(-ctr))
    return ob


def stand_in_rock():
    """Preview only (not exported): a plain violet cell with the profile of the wall faces and a lilac top."""
    bm = bmesh.new()
    rings = []
    for z in (0.0, 73.0, 131.0, TOP - CHAMFER):
        o = H + face_offset(z)
        rings.append([bm.verts.new((sx * o, sy * o, z)) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))])
    tr = [bm.verts.new((sx * (H - CHAMFER), sy * (H - CHAMFER), TOP)) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    rings.append(tr)
    for r0, r1 in zip(rings, rings[1:]):
        for i in range(4):
            j = (i + 1) % 4
            bm.faces.new((r0[i], r0[j], r1[j], r1[i]))
    bm.faces.new(tr)
    me = bpy.data.meshes.new("rock")
    bm.to_mesh(me)
    bm.free()
    me.materials.append(rr.make_material("rock_side", "#4A2F73"))
    me.materials.append(rr.make_material("rock_top", "#9F86C9"))
    me.polygons[-1].material_index = 1
    ob = bpy.data.objects.new("rock", me)
    bpy.context.collection.objects.link(ob)
    return ob


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    vein, crystals = build_vein()
    shard = build_shard()
    out = {}
    for ob, extra in ((vein, {"crystals": crystals, "rock_chunks": len(TOP_CHUNKS),
                              "pivot": "cell centre, z = 0 floor top; +X = wall face to the floor", "cell_uu": [67, 67, TOP]}),
                      (shard, {"pivot": "bounding-box centre", "target_largest_cm": 30})):
        bpy.ops.object.select_all(action="DESELECT")
        fbx = os.path.join(OUTDIR, ob.name + ".fbx")
        bpy.context.scene.unit_settings.scale_length = 0.01   # 1 Blender unit = 1 cm in the FBX (else Unreal imports it 100 times too large)
        rr.export_fbx(fbx, [ob])
        bpy.context.scene.unit_settings.scale_length = 1.0
        rep = rr.write_report(os.path.join(OUTDIR, ob.name + ".report.json"), ob,
                              task="task-622-01-shard-no-rock-preview", script="Tools/art/blender/rare_ore.py", seed=SEED, **extra)
        out[ob.name] = {"tris": rep.get("tris"), "dimensions_cm": rep.get("dimensions_cm")}
    print("RARE_ORE " + json.dumps(out))
    if BLEND:
        os.makedirs(os.path.dirname(BLEND), exist_ok=True)
        bpy.ops.wm.save_as_mainfile(filepath=BLEND, compress=True)
    if PREVIEW:
        pdir = os.path.join(OUTDIR, "preview")
        os.makedirs(pdir, exist_ok=True)
        rock = stand_in_rock()
        shard.location = (75, -30, 8)
        rr.render_preview(os.path.join(pdir, "rare_ore_front.png"), ortho_scale=240, azimuth=-25, elevation=25, target=(10, -10, 100))
        rr.render_preview(os.path.join(pdir, "rare_ore_game.png"), ortho_scale=260, azimuth=-90, elevation=62, target=(20, 0, 100))
        for ob in (vein, rock):
            ob.hide_render = True
        shard.location = (0, 0, 0)
        rr.render_preview(os.path.join(pdir, "rare_ore_shard.png"), ortho_scale=45, azimuth=-35, elevation=35, target=(0, 0, 0))


main()
