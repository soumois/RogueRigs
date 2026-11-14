"""Black box wreck (task-558-02, Blender route): crumpled Rig machine with a flight-recorder box and the white objective beacon,
from the approved mockup Art/Source/black-box-wreck/20261114-185849-black-box-wreck-1.png, for a 2 x 2 cell footprint (cell 67 cm).
It stands on the floor inside a rock mass (rock top 153 cm, BlockHeight): only its top, the black box and the beacon show above.

Run: "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/black_box_wreck.py -- [--preview <png>]
Output: Art/Meshes/black-box-wreck/SM_BlackBoxWreck.fbx (cm, bottom-centre pivot) + SM_BlackBoxWreck.report.json.
Material slots (flat colours here; the Unreal materials come with the Blueprint subtask):
  white    Rig white armour plates
  teal     Rig teal armour plates
  metal    dark worn metal: frame, joints, thruster ring, rivets
  rust     rusty brown parts (broken arm, piston)
  box      black flight-recorder box
  chip     magenta light line of the box (emissive in Unreal)
  beacon   white light on top (blinking emissive in Unreal, MI_ObjectiveBeacon)
"""
import math
import os
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
OUT_DIR = os.path.join(ROOT, "Art", "Meshes", "black-box-wreck")
FBX = os.path.join(OUT_DIR, "SM_BlackBoxWreck.fbx")
REPORT = os.path.join(OUT_DIR, "SM_BlackBoxWreck.report.json")

FOOTPRINT = 134.0     # 2 cells
ROCK_TOP = 153.0      # BlockHeight
BEACON_TOP = 196.0

SLOTS = ["white", "teal", "metal", "rust", "box", "chip", "beacon"]
COLOURS = {"white": "#E4E2DA", "teal": "#3F8C8E", "metal": "#3A3D44", "rust": "#8C5A3C",
           "box": "#1E1F24", "chip": "#FF2BD0", "beacon": "#FFFFFF"}


def _tag(verts, slot):
    idx = SLOTS.index(slot)
    for f in {f for v in verts for f in v.link_faces}:
        f.material_index = idx


def box(bm, centre, size, slot, rot=None, bevel=0.0):
    """Box of size (sx, sy, sz) centred at centre, rotated by rot (Matrix 3x3 or None) about its centre; optional chamfer."""
    before = set(bm.verts)
    ret = bmesh.ops.create_cube(bm, size=1.0)
    verts = ret["verts"]
    bmesh.ops.scale(bm, vec=Vector(size), verts=verts)
    if bevel > 0.0:
        edges = list({e for v in verts for e in v.link_edges})
        bmesh.ops.bevel(bm, geom=edges + verts, offset=bevel, segments=1, affect="EDGES", profile=0.5)
    allv = [v for v in bm.verts if v not in before]
    if rot is not None:
        bmesh.ops.rotate(bm, verts=allv, cent=Vector((0, 0, 0)), matrix=rot)
    bmesh.ops.translate(bm, vec=Vector(centre), verts=allv)
    _tag(allv, slot)
    return allv


def cylinder(bm, centre, radius, depth, slot, rot=None, segments=8, chamfer=0.0):
    ret = bmesh.ops.create_cone(bm, cap_ends=True, cap_tris=False, segments=segments, radius1=radius,
                                radius2=radius - chamfer if chamfer > 0 else radius, depth=depth)
    verts = ret["verts"]
    if rot is not None:
        bmesh.ops.rotate(bm, verts=verts, cent=Vector((0, 0, 0)), matrix=rot)
    bmesh.ops.translate(bm, vec=Vector(centre), verts=verts)
    _tag(verts, slot)
    return verts


def R(x=0.0, y=0.0, z=0.0):
    """Rotation matrix from degrees about X, then Y, then Z."""
    return (Matrix.Rotation(math.radians(z), 3, "Z") @ Matrix.Rotation(math.radians(y), 3, "Y")
            @ Matrix.Rotation(math.radians(x), 3, "X"))


def build():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    bpy.context.scene.unit_settings.scale_length = 0.01
    bm = bmesh.new()

    # Hull core: a dark frame block from the floor, slightly tilted (crashed), carrying the armour plates.
    tilt = R(x=6.0, y=-4.0)
    box(bm, (0, 0, 75), (104, 96, 150), "metal", rot=tilt, bevel=6.0)

    # Lower skirt plates (hidden in the rock, keep the silhouette solid when dug out).
    for sx, sy, slot in ((1, 1, "teal"), (-1, 1, "white"), (1, -1, "white"), (-1, -1, "teal")):
        box(bm, (sx * 33, sy * 31, 48), (52, 48, 92), slot, rot=R(x=sy * 3, y=-sx * 3, z=sx * sy * 4), bevel=4.0)

    # Upper armour: big faceted shoulder plates in mismatched white and teal (the part seen above the rock top).
    box(bm, (-22, 6, 146), (62, 78, 34), "white", rot=R(x=8, y=-14, z=6), bevel=5.0)
    box(bm, (26, -10, 142), (56, 70, 30), "teal", rot=R(x=-6, y=16, z=-4), bevel=5.0)
    box(bm, (4, 34, 140), (78, 26, 28), "white", rot=R(x=-20, z=3), bevel=4.0)
    box(bm, (2, -38, 136), (70, 22, 26), "teal", rot=R(x=18, z=-5), bevel=4.0)
    # A torn plate bent out on the -Y side.
    box(bm, (-30, -44, 150), (34, 6, 26), "white", rot=R(x=-35, z=20), bevel=1.5)

    # Patched rust plate welded on the teal shoulder.
    box(bm, (34, -4, 158.5), (22, 18, 3), "rust", rot=R(x=-6, y=16, z=-4), bevel=0.8)

    # Thruster ring on the -X side (round housing of the mockup).
    cylinder(bm, (-52, 4, 118), 26, 22, "metal", rot=R(y=90), segments=10, chamfer=3.0)
    cylinder(bm, (-61, 4, 118), 17, 6, "box", rot=R(y=90), segments=10)

    # Broken arm on the +X side, sticking up out of the rock: upper arm, elbow, snapped forearm and a two-finger gripper.
    cylinder(bm, (54, 18, 132), 12, 18, "metal", rot=R(y=90), segments=8)
    box(bm, (60, 24, 152), (18, 18, 44), "rust", rot=R(x=-15, y=25), bevel=2.5)
    cylinder(bm, (62, 30, 172), 9, 16, "teal", rot=R(x=75), segments=8)
    box(bm, (52, 38, 178), (14, 14, 30), "rust", rot=R(x=-40, y=-30), bevel=2.0)
    box(bm, (44, 46, 184), (6, 8, 14), "metal", rot=R(x=-20, y=-50), bevel=1.0)
    box(bm, (50, 50, 182), (6, 8, 14), "metal", rot=R(x=-60, y=-20), bevel=1.0)
    # Snapped piston between the hull and the arm.
    cylinder(bm, (40, 30, 150), 4, 34, "metal", rot=R(x=-30, y=40), segments=6)

    # Flight-recorder box on top, strapped down, with a magenta light line around its upper edge.
    top = R(x=4, y=-6, z=8)
    box(bm, (-2, 2, 167), (40, 30, 26), "box", rot=top, bevel=2.5)
    box(bm, (-2, 2, 172.0), (43, 33, 3.0), "chip", rot=top)
    box(bm, (-2, 2, 163.0), (43, 33, 3.0), "chip", rot=top)
    box(bm, (-2, 2, 160), (44, 6, 18), "metal", rot=top, bevel=1.0)  # strap
    # Beacon: housing on the box, white light dome (top at BEACON_TOP).
    cylinder(bm, (-3.5, 2.5, 183.5), 9.0, 7.0, "metal", segments=12, chamfer=1.5)
    cylinder(bm, (-3.5, 2.5, 190.0), 8.0, 6.0, "beacon", segments=12, chamfer=1.0)
    cylinder(bm, (-3.5, 2.5, 194.5), 7.0, 3.0, "beacon", segments=12, chamfer=2.5)

    # Rivets on the shoulder plates.
    for (x, y, z, rx, ry) in ((-40, -18, 162, 8, -14), (-10, 30, 164, 8, -14), (-38, 28, 160, 8, -14),
                              (14, -34, 156, -6, 16), (40, -30, 150, -6, 16), (44, 14, 152, -6, 16)):
        cylinder(bm, (x, y, z), 2.4, 2.4, "metal", rot=R(x=rx, y=ry), segments=6, chamfer=0.8)

    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.01)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)

    # Keep the footprint inside 2 cells (minus 2 cm a side) and the pivot at bottom centre on the floor.
    xs = [v.co.x for v in bm.verts]
    ys = [v.co.y for v in bm.verts]
    zs = [v.co.z for v in bm.verts]
    cx, cy = (max(xs) + min(xs)) * 0.5, (max(ys) + min(ys)) * 0.5
    span = max(max(xs) - min(xs), max(ys) - min(ys))
    s = min(1.0, (FOOTPRINT - 4.0) / span)
    for v in bm.verts:
        v.co.x = (v.co.x - cx) * s
        v.co.y = (v.co.y - cy) * s
        v.co.z = v.co.z - min(zs)
    zmax = max(v.co.z for v in bm.verts)
    k = BEACON_TOP / zmax
    for v in bm.verts:
        v.co.z *= k

    me = bpy.data.meshes.new("SM_BlackBoxWreck")
    bm.to_mesh(me)
    bm.free()
    obj = bpy.data.objects.new("SM_BlackBoxWreck", me)
    bpy.context.scene.collection.objects.link(obj)
    for name in SLOTS:
        me.materials.append(rr.make_material(name, COLOURS[name], roughness=0.7,
                                             metallic=0.3 if name in ("metal", "rust") else 0.0))
    for p in me.polygons:
        p.use_smooth = False

    bpy.context.view_layer.objects.active = obj
    obj.select_set(True)
    me.uv_layers.new(name="UVMap")
    me.uv_layers.new(name="LightMap")
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    me.uv_layers.active = me.uv_layers["UVMap"]
    bpy.ops.uv.smart_project(angle_limit=math.radians(66), island_margin=0.01)
    me.uv_layers.active = me.uv_layers["LightMap"]
    bpy.ops.uv.lightmap_pack(PREF_CONTEXT="ALL_FACES", PREF_MARGIN_DIV=0.3)
    bpy.ops.object.mode_set(mode="OBJECT")
    me.uv_layers.active = me.uv_layers["UVMap"]
    return obj


def main():
    argv = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else []
    preview = argv[argv.index("--preview") + 1] if "--preview" in argv else None
    obj = build()
    dims = rr.dimensions_cm(obj)
    warnings = []
    if dims[0] > FOOTPRINT or dims[1] > FOOTPRINT:
        warnings.append("footprint above 2 cells (134 cm)")
    if abs(dims[2] - BEACON_TOP) > 0.5:
        warnings.append("height differs from %.0f cm" % BEACON_TOP)
    rr.export_fbx(FBX, obj)
    report = rr.write_report(REPORT, obj, warnings=warnings, slots=SLOTS, footprint_cells=2, cell_cm=67,
                             rock_top_cm=ROCK_TOP, pivot="bottom centre",
                             source="Art/Source/black-box-wreck/20261114-185849-black-box-wreck-1.png")
    print("BLACK_BOX_WRECK_REPORT", report)
    if preview:
        rr.render_preview(preview, ortho_scale=230.0, target=(0, 0, 100))


main()
