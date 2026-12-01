"""Rare ore vein seam and shard meshes, Blender route, crew-built (task-579-03, owner 2026-12-02: no Meshy).

  "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/rare_ore.py -- [--outdir Art/Meshes/rare-ore] [--no-preview] [--blend <path>]

Look reference: proposal C (Art/Source/rare-ore/20261121-152748-rare-ore-1.png vein, 20261121-152854-rare-ore-1.png shard);
shape Q7 and variant count Q8 of task-579 (objective-variants): one vein mesh, one shard mesh.

SM_RareOreVein_01 = the emerald seam only: the rock itself is the grid's own rock cell (same breakable rock as every wall), so the
vein mesh is a set of faceted emerald plates set into the faces and the top of one 67 x 67 x 153 wall cell. Pivot = cell centre on
the floor top (z = 0), like ARRRareOreVein. Each plate is a low prism sunk PLATE_DEPTH into the rock and standing PLATE_RISE out of it,
following the wall profile of rock_slab_pieces.py (face offset from the cell border: 9 uu at the foot, 4 at z 73, 1.5 at z 131, then
the 8 uu chamfer to the 153 top). All four faces carry a seam (main diagonal seam on +X, other shapes on -X, +Y, -Y) so a random
quarter turn per vein still shows a seam to the floor (Q8); faces against other rock are buried. A band of plates crosses the top.
Slots: emerald_face (plate top facets), emerald_side (plate sides, darker: the setting in the rock).

SM_RareOreShard_01 = a faceted emerald tablet about 30 cm long (Duskite chunk size), pivot at the bounding-box centre.
Slots: shard_body (emerald facets), shard_core (the top facets around the apex: pale mint core, emissive in Unreal).

Flat shading, flat colour per slot (final colours in the Unreal material instances), UV0 `UVMap` (planar), UV1 `LightMap`
(smart project). FBX in centimetres (rr.export_fbx). Writes <outdir>/<name>.fbx and <name>.report.json, previews in <outdir>/preview."""
import json, math, os, random, sys

import bpy, bmesh
from mathutils import Vector

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
OUTDIR = os.path.abspath(argv[argv.index("--outdir") + 1]) if "--outdir" in argv else os.path.join(ROOT, "Art", "Meshes", "rare-ore")
BLEND = os.path.abspath(argv[argv.index("--blend") + 1]) if "--blend" in argv else None
PREVIEW = "--no-preview" not in argv

H = 33.5            # half cell
TOP = 153.0         # rock top (grid BlockHeight)
CHAMFER = 8.0       # top chamfer: the face edge sits 8 uu under the top, 8 uu out from the top edge
PROFILE = [(0.0, 9.0), (73.0, 4.0), (131.0, 1.5), (TOP - CHAMFER, 0.0)]   # (z, outward offset of the face from the cell border)
PLATE_DEPTH = 10.0  # how deep a plate sinks into the rock
PLATE_RISE = 4.5    # apex height out of the rock
SEED = 579

COL = {"emerald_face": "#0E9F5A", "emerald_side": "#064D33", "shard_body": "#0C8F55", "shard_core": "#BFF7DD"}


def face_offset(z):
    if z <= PROFILE[0][0]:
        return PROFILE[0][1]
    for (z0, o0), (z1, o1) in zip(PROFILE, PROFILE[1:]):
        if z <= z1:
            t = (z - z0) / (z1 - z0)
            return o0 + (o1 - o0) * t
    # chamfer: from the face edge (TOP - CHAMFER, offset 0) up to the top edge (TOP, offset -CHAMFER)
    t = min(1.0, (z - (TOP - CHAMFER)) / CHAMFER)
    return -CHAMFER * t


def rotz(v, k):
    x, y, z = v
    for _ in range(k % 4):
        x, y = -y, x
    return Vector((x, y, z))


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

    def build(self):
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


def outline(rng, rx, ry, n=None):
    n = n or rng.choice((5, 6, 6, 7))
    rot = rng.uniform(0, 2 * math.pi)
    pts = []
    for k in range(n):
        a = rot + 2 * math.pi * k / n + rng.uniform(-0.25, 0.25)
        j = rng.uniform(0.82, 1.08)
        pts.append((rx * j * math.cos(a), ry * j * math.sin(a)))
    return pts


def plate(mesh, rng, surf, cu, cv, rx, ry, ang, rise=PLATE_RISE, face=0, side=1):
    """One faceted plate. surf(u, v, h) -> world point on the rock surface at (u, v), h out along the outward normal."""
    ca, sa = math.cos(ang), math.sin(ang)
    out = outline(rng, rx, ry)
    pts2 = [(cu + x * ca - y * sa, cv + x * sa + y * ca) for x, y in out]
    n = len(pts2)
    shrink = rng.uniform(0.55, 0.7)
    au, av = cu + rng.uniform(-0.2, 0.2) * rx, cv + rng.uniform(-0.2, 0.2) * ry
    r = rise * rng.uniform(0.8, 1.2)
    back = [surf(u, v, -PLATE_DEPTH) for u, v in pts2]
    rim = [surf(u, v, r * 0.45) for u, v in pts2]
    top = [surf(au + (u - au) * shrink, av + (v - av) * shrink, r * 0.85) for u, v in pts2]
    apex = surf(au, av, r)
    pts = back + rim + top + [apex]
    faces = [(tuple(range(n))[::-1], side)]
    for i in range(n):
        j = (i + 1) % n
        faces.append(((i, j, n + j, n + i), side))
        faces.append(((n + i, n + j, 2 * n + j, 2 * n + i), face))
        faces.append(((2 * n + i, 2 * n + j, 3 * n), face))
    mesh.add(pts, faces)


def face_surf(k):
    def s(u, v, h):
        x = H + face_offset(v) + h
        return rotz((x, u, v), k)
    return s


def top_surf(u, v, h):
    return Vector((u, v, TOP + h))


def path_at(path, d):
    segs = list(zip(path, path[1:]))
    rem = d
    for a, b in segs:
        L = math.dist(a, b)
        if rem <= L or (a, b) == segs[-1]:
            t = min(1.0, rem / L)
            return (a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t), ((b[0] - a[0]) / L, (b[1] - a[1]) / L)
        rem -= L


def path_len(path):
    return sum(math.dist(a, b) for a, b in zip(path, path[1:]))


def clampv(u, v, box, mu, mv):
    if not box:
        return u, v
    return min(max(u, box[0] + mu), box[1] - mu), min(max(v, box[2] + mv), box[3] - mv)


def bed(mesh, rng, surf, path, width, box):
    """The seam bed: a jagged dark ribbon along the path, 0.8 uu proud, its skirt sunk into the rock (the crack the plates sit in)."""
    total = path_len(path)
    steps = max(2, int(total / 7.0))
    left, right = [], []
    for i in range(steps + 1):
        (pu, pv), (tu, tv) = path_at(path, total * i / steps)
        nu, nv = -tv, tu
        wl, wr = width * 0.5 * rng.uniform(0.75, 1.15), width * 0.5 * rng.uniform(0.75, 1.15)
        left.append(clampv(pu + nu * wl, pv + nv * wl, box, 0, 0))
        right.append(clampv(pu - nu * wr, pv - nv * wr, box, 0, 0))
    n = steps + 1
    pts = [surf(u, v, 0.8) for u, v in left] + [surf(u, v, 0.8) for u, v in right] +           [surf(u, v, -4.0) for u, v in left] + [surf(u, v, -4.0) for u, v in right]
    faces = []
    for i in range(steps):
        faces.append(((i, i + 1, n + i + 1, n + i), 1))                       # top of the bed
        faces.append(((2 * n + i, 2 * n + i + 1, i + 1, i), 1))               # left skirt
        faces.append(((n + i, n + i + 1, 3 * n + i + 1, 3 * n + i), 1))       # right skirt
        faces.append(((3 * n + i, 3 * n + i + 1, 2 * n + i + 1, 2 * n + i), 1))  # bottom
    faces.append(((0, n, 3 * n, 2 * n), 1))
    faces.append(((2 * n - 1, n - 1, 3 * n - 1, 4 * n - 1), 1))
    mesh.add(pts, faces)


def seam(mesh, rng, surf, path, width, box, rise=PLATE_RISE, r=None, rows=(1, -1)):
    """A seam: its bed plus packed faceted plates in staggered rows along it (rows = lateral offsets in units of width / 4.5)."""
    bed(mesh, rng, surf, path, width, box)
    total = path_len(path)
    r = r or width * 0.36
    step = r * 1.15 * 2 / len(rows)
    d, k, count = 0.0, 0, 0
    while d <= total + 1e-6:
        (pu, pv), (tu, tv) = path_at(path, d)
        nu, nv = -tv, tu
        row = rows[k % len(rows)]
        k += 1
        off = row * width * rng.uniform(0.17, 0.25)
        rx, ry = r * rng.uniform(0.95, 1.25), r * rng.uniform(0.8, 1.0)
        u, v = clampv(pu + nu * off, pv + nv * off, box, ry, ry)
        plate(mesh, rng, surf, u, v, rx, ry, math.atan2(tv, tu) + rng.uniform(-0.35, 0.35), rise=rise)
        count += 1
        d += step * rng.uniform(0.8, 1.05)
    return count


def build_vein():
    rng = random.Random(SEED)
    m = Mesh("SM_RareOreVein_01", ["emerald_face", "emerald_side"])
    fbox = (-H + 3, H - 3, 3.0, TOP - CHAMFER - 1.0)   # u, v limits on a face (v up to the chamfer)
    tbox = (-H + 4, H - 4, -H + 4, H - 4)   # top plates reach over the chamfer (their dark sides show as the setting)
    plates = 0
    # +X: the main seam, low left to high right, over the chamfer, as proposal C
    plates += seam(m, rng, face_surf(0), [(-20, 4), (-12, 50), (0, 95), (10, 142)], 34.0, fbox)
    # +Y, -X, -Y: other seam shapes (shown when the random quarter turn puts that face to the floor)
    plates += seam(m, rng, face_surf(1), [(18, 10), (6, 70), (-10, 142)], 26.0, fbox)
    plates += seam(m, rng, face_surf(2), [(-20, 30), (-4, 88), (10, 142)], 26.0, fbox)
    plates += seam(m, rng, face_surf(3), [(16, 6), (2, 60), (10, 100), (-8, 142)], 26.0, fbox)
    # top band: from the end of the +X seam across the top to the -X edge, flush plates (lower rise)
    plates += seam(m, rng, top_surf, [(30, 12), (12, 4), (-8, -6), (-30, -14)], 54.0, tbox, rise=2.5, r=11.0, rows=(1, -1, 0))
    # the corner block where the +X seam goes over the edge (chunky, as the reference): one plate on the chamfer, its normal at 45 deg
    def chamfer_surf(u, v, h):
        x, z = H - v * 0.7071, TOP - CHAMFER + v * 0.7071   # v in uu along the 45 deg chamfer (0 .. 11.3)
        return Vector((x + h * 0.7071, u, z + h * 0.7071))
    plate(m, rng, chamfer_surf, 13, 5.6, 12, 9, 0.0, rise=6.0)
    return m.build(), plates + 1


def build_shard():
    rng = random.Random(SEED + 1)
    m = Mesh("SM_RareOreShard_01", ["shard_body", "shard_core"])
    # tablet: an irregular 7-gon girdle, a bottom ring, a crown ring and a table apex (like a cut gem lying flat)
    n = 7
    rot = 0.3
    L, W = 19.5, 13.6      # half length, half width at the girdle (1.3 x the first pass: critic, facets read on the floor)
    girdle, bottom, crown = [], [], []
    for k in range(n):
        a = rot + 2 * math.pi * k / n + rng.uniform(-0.18, 0.18)
        j = rng.uniform(0.88, 1.06)
        x, y = L * j * math.cos(a), W * j * math.sin(a)
        girdle.append(Vector((x, y, 0.0 + rng.uniform(-0.8, 0.8))))
        bottom.append(Vector((x * 0.72, y * 0.72, -7.0)))
        crown.append(Vector((x * 0.5 + 1.0, y * 0.48, 8.5 + rng.uniform(-1.0, 1.0))))
    apex = Vector((2.5, 1.0, 11.5))
    base = Vector((0.0, 0.0, -8.5))
    pts = girdle + bottom + crown + [apex, base]
    A, B = 3 * n, 3 * n + 1
    faces = []
    for i in range(n):
        j = (i + 1) % n
        faces.append(((i, j, 2 * n + j, 2 * n + i), 0))   # crown facets
        faces.append(((2 * n + i, 2 * n + j, A), 1))       # core (table)
        faces.append(((j, i, n + i, n + j), 0))           # pavilion
        faces.append(((n + j, n + i, B), 0))
    m.add(pts, faces)
    ob = m.build()
    # pivot at the bounding-box centre
    bb = [ob.matrix_world @ Vector(c) for c in ob.bound_box]
    ctr = sum(bb, Vector()) / 8.0
    ob.data.transform(__import__("mathutils").Matrix.Translation(-ctr))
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
    f = bm.faces.new(tr)
    me = bpy.data.meshes.new("rock")
    bm.to_mesh(me)
    bm.free()
    me.materials.append(rr.make_material("rock_side", "#4A2F73"))
    me.materials.append(rr.make_material("rock_top", "#9F86C9"))
    me.polygons[-1].material_index = 1
    ob = bpy.data.objects.new("rock", me)
    bpy.context.collection.objects.link(ob)
    return ob


def report(ob, path, **extra):
    rr.write_report(path, ob, **extra)


def main():
    os.makedirs(OUTDIR, exist_ok=True)
    bpy.ops.wm.read_factory_settings(use_empty=True)
    vein, plates = build_vein()
    shard = build_shard()
    shard.location = (0, 0, 0)
    out = {}
    for ob, extra in ((vein, {"plates": plates, "pivot": "cell centre, z = 0 floor top; +X = wall face to the floor",
                              "cell_uu": [67, 67, TOP]}),
                      (shard, {"pivot": "bounding-box centre", "target_largest_cm": 30})):
        bpy.ops.object.select_all(action="DESELECT")
        fbx = os.path.join(OUTDIR, ob.name + ".fbx")
        bpy.context.scene.unit_settings.scale_length = 0.01   # 1 Blender unit = 1 cm in the FBX (else Unreal imports it 100 times too large)
        rr.export_fbx(fbx, [ob])
        bpy.context.scene.unit_settings.scale_length = 1.0
        rep = rr.write_report(os.path.join(OUTDIR, ob.name + ".report.json"), ob,
                              task="task-579-03-rare-ore-mesh-import", script="Tools/art/blender/rare_ore.py", seed=SEED, **extra)
        out[ob.name] = {"tris": rep.get("tris"), "dimensions_cm": rep.get("dimensions_cm")}
    print("RARE_ORE " + json.dumps(out))
    if BLEND:
        os.makedirs(os.path.dirname(BLEND), exist_ok=True)
        bpy.ops.wm.save_as_mainfile(filepath=BLEND, compress=True)
    if PREVIEW:
        pdir = os.path.join(OUTDIR, "preview")
        os.makedirs(pdir, exist_ok=True)
        rock = stand_in_rock()
        shard.location = (75, -30, 6.5)
        rr.render_preview(os.path.join(pdir, "rare_ore_front.png"), ortho_scale=230, azimuth=-25, elevation=25, target=(10, -10, 80))
        rr.render_preview(os.path.join(pdir, "rare_ore_game.png"), ortho_scale=260, azimuth=-90, elevation=62, target=(20, 0, 80))
        for ob in (vein, rock):
            ob.hide_render = True
        shard.location = (0, 0, 0)
        rr.render_preview(os.path.join(pdir, "rare_ore_shard.png"), ortho_scale=45, azimuth=-35, elevation=35, target=(0, 0, 0))


main()
