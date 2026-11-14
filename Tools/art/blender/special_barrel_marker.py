"""Special barrel marker (task-559-02, Blender route): the blue-white-blue company band and the white beacon of the approved
mockup Art/Source/special-barrel/20261114-215319-special-barrel-1.png, built in the space of SM_Barrel (barrel.py: 8 sides,
circumradius 42.5 on the body, lid top z 132, cap at (14, 12)) so the grid can draw it with the barrel's own render transform.

Run: "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/special_barrel_marker.py -- [--preview <png>] [--top <png>]
Output: Art/Meshes/special-barrel/SM_SpecialBarrelMarker.fbx (cm, same pivot as SM_Barrel: bottom centre) + .report.json.
--preview / --top render the marker on the imported SM_Barrel (three-quarter and top views) for checking only.
Material slots (flat colours here; the Unreal materials come with the Blueprint):
  band_blue   cobalt blue stripes of the band
  band_white  white stripe of the band
  housing     dark gunmetal beacon housing
  beacon      white light (MI_ObjectiveBeacon in Unreal, blinking), on a short mast
"""
import math
import os
import sys

import bmesh
import bpy

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import rr_blender as rr  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", ".."))
OUT_DIR = os.path.join(ROOT, "Art", "Meshes", "special-barrel")
FBX = os.path.join(OUT_DIR, "SM_SpecialBarrelMarker.fbx")
REPORT = os.path.join(OUT_DIR, "SM_SpecialBarrelMarker.report.json")
BARREL_FBX = os.path.join(ROOT, "Art", "Meshes", "barrel", "SM_Barrel.fbx")

SIDES = 8
R_BODY = 42.5          # barrel body circumradius (barrel.py)
OFFSET = 0.6           # band stands off the body facets (cm along the facet normal); the warning decal sits at 0.25
# Band on the upper body (barrel.py: upper ring chamfer ends at z 100, lid chamfer starts at z 126): seen best from the steep game camera.
BAND = [(102.0, 106.5, "band_blue"), (106.5, 117.5, "band_white"), (117.5, 122.0, "band_blue")]
# Beacon on a short mast on the lid top (z 132), opposite the cap (14, 12) and clear of the lid sticker (owner 2026-11-14, "B : mât":
# the light rises above the 153 uu rock top so it shows from the game camera for barrels in wall notches and inside rock masses).
# The grid scales SM_Barrel by about 0.742 (one 67 uu cell): light top 222 cm -> about 165 uu.
BEACON_XY = (-2.0, -21.0)
FOOT_R, FOOT_Z0, FOOT_Z1 = 7.5, 131.5, 135.5      # mast foot on the lid
MAST_R, MAST_Z1 = 3.0, 208.0                     # mast
HEAD_R, HEAD_Z1 = 10.0, 212.0                    # beacon housing on the mast
LIGHT_R, LIGHT_Z1 = 8.5, 222.0                   # white light

SLOTS = ["band_blue", "band_white", "housing", "beacon"]
COLOURS = {"band_blue": "#1F4FD8", "band_white": "#F2F2F0", "housing": "#2E3036", "beacon": "#FFFFFF"}


def octagon(bm, z, r_circ, off):
    """Ring of the barrel's octagon (corners at -90 + 45 k deg) pushed out by `off` along each facet normal."""
    r = r_circ + off / math.cos(math.radians(180.0 / SIDES))
    return [bm.verts.new((r * math.cos(math.radians(-90.0 + 45.0 * k)), r * math.sin(math.radians(-90.0 + 45.0 * k)), z)) for k in range(SIDES)]


def ring(bm, cx, cy, z, r, n):
    return [bm.verts.new((cx + r * math.cos(2 * math.pi * k / n), cy + r * math.sin(2 * math.pi * k / n), z)) for k in range(n)]


def wall(bm, a, b, slot):
    n = len(a)
    for k in range(n):
        f = bm.faces.new((a[k], a[(k + 1) % n], b[(k + 1) % n], b[k]))
        f.material_index = SLOTS.index(slot)


def cap(bm, verts, slot, up=True):
    f = bm.faces.new(verts if up else verts[::-1])
    f.material_index = SLOTS.index(slot)


def build():
    bm = bmesh.new()
    # Band: open octagonal shell (outer faces) plus its thin top and bottom lips back to the body.
    for z0, z1, slot in BAND:
        wall(bm, octagon(bm, z0, R_BODY, OFFSET), octagon(bm, z1, R_BODY, OFFSET), slot)
    lo_in, lo_out = octagon(bm, BAND[0][0], R_BODY, 0.0), octagon(bm, BAND[0][0], R_BODY, OFFSET)
    wall(bm, lo_in, lo_out, "band_blue")
    hi_out, hi_in = octagon(bm, BAND[-1][1], R_BODY, OFFSET), octagon(bm, BAND[-1][1], R_BODY, 0.0)
    wall(bm, hi_out, hi_in, "band_blue")
    # Beacon: 12-sided foot on the lid, 8-sided mast, housing at its top, then a domed white light.
    cx, cy = BEACON_XY
    f0, f1 = ring(bm, cx, cy, FOOT_Z0, FOOT_R, 12), ring(bm, cx, cy, FOOT_Z1, FOOT_R, 12)
    wall(bm, f0, f1, "housing")
    cap(bm, f0, "housing", up=False)
    cap(bm, f1, "housing")
    m0, m1 = ring(bm, cx, cy, FOOT_Z1, MAST_R, 8), ring(bm, cx, cy, MAST_Z1, MAST_R, 8)
    wall(bm, m0, m1, "housing")
    hd0, hd1 = ring(bm, cx, cy, MAST_Z1, HEAD_R, 12), ring(bm, cx, cy, HEAD_Z1, HEAD_R, 12)
    wall(bm, hd0, hd1, "housing")
    cap(bm, hd0, "housing", up=False)
    h_in = ring(bm, cx, cy, HEAD_Z1, LIGHT_R, 12)
    for k in range(12):
        q = bm.faces.new((hd1[k], hd1[(k + 1) % 12], h_in[(k + 1) % 12], h_in[k]))
        q.material_index = SLOTS.index("housing")
    l1 = ring(bm, cx, cy, LIGHT_Z1 - 4.0, LIGHT_R, 12)
    l2 = ring(bm, cx, cy, LIGHT_Z1, LIGHT_R * 0.55, 12)
    wall(bm, h_in, l1, "beacon")
    wall(bm, l1, l2, "beacon")
    cap(bm, l2, "beacon")
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)

    me = bpy.data.meshes.new("SM_SpecialBarrelMarker")
    bm.to_mesh(me)
    bm.free()
    obj = bpy.data.objects.new("SM_SpecialBarrelMarker", me)
    bpy.context.scene.collection.objects.link(obj)
    for name in SLOTS:
        me.materials.append(rr.make_material(name, COLOURS[name], roughness=0.6))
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
    top = argv[argv.index("--top") + 1] if "--top" in argv else None
    bpy.ops.wm.read_factory_settings(use_empty=True)
    # 1 Blender unit = 1 cm: with FBX_SCALE_UNITS the FBX then holds centimetres (the legacy Unreal import read metres, 100 x).
    bpy.context.scene.unit_settings.scale_length = 0.01
    obj = build()
    dims = rr.dimensions_cm(obj)
    warnings = []
    if dims[0] > 92.0 or dims[1] > 92.0:
        warnings.append("wider than the barrel rings (90 cm)")
    rr.export_fbx(FBX, obj)
    report = rr.write_report(REPORT, obj, warnings=warnings, slots=SLOTS, pivot="bottom centre, SM_Barrel space",
                             source="Art/Source/special-barrel/20261114-215319-special-barrel-1.png", band_z=[BAND[0][0], BAND[-1][1]],
                             beacon_xy=list(BEACON_XY), beacon_top_z=LIGHT_Z1, mast_top_z=MAST_Z1)
    print("SPECIAL_BARREL_MARKER_REPORT", report)
    if preview or top:
        bpy.ops.import_scene.fbx(filepath=BARREL_FBX)
        for o in bpy.data.objects:
            if o.type == "MESH" and o.name.startswith("SM_Barrel"):
                h = max(v.co.z for v in o.data.vertices) * o.scale.z
                if h > 0 and abs(h - 134.0) > 1.0:
                    o.scale = o.scale * (134.0 / h)
        if preview:
            rr.render_preview(preview, ortho_scale=250.0, target=(0, 0, 110))
        if top:
            rr.render_preview(top, ortho_scale=150.0, target=(0, 0, 70), elevation=75.0)


main()
