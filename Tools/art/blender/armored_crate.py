"""Armored crate (task-557-02, Blender route): squat riveted steel vault crate of the approved mockup
Art/Source/armored-crate/20261114-171825-armored-crate-1.png, for a 2 x 2 cell footprint (cell 67 cm).

Run: "$BLENDER_EXE" -b --factory-startup -P Tools/art/blender/armored_crate.py -- [--preview <png>]
Output: Art/Meshes/armored-crate/SM_ArmoredCrate.fbx (cm, bottom-centre pivot) + SM_ArmoredCrate.report.json.
Material slots (flat colours here; the Unreal materials come with the Blueprint subtask):
  steel  dark gunmetal body and lid panels
  band   lighter gunmetal bands, corner caps, rivets, beacon housing
  seam   Duskite violet glow at the seams (emissive in Unreal)
  beacon white light on top of the lid (blinking emissive in Unreal)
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
OUT_DIR = os.path.join(ROOT, "Art", "Meshes", "armored-crate")
FBX = os.path.join(OUT_DIR, "SM_ArmoredCrate.fbx")
REPORT = os.path.join(OUT_DIR, "SM_ArmoredCrate.report.json")

# Sizes in cm. Footprint 2 cells = 134; the crate leaves 3 cm each side. Top of the beacon = 100 (grid crate height).
HALF = 63.0          # half width of the widest part (corner caps)
BODY_HALF = 59.0     # lower body
LID_HALF = 61.0      # lid overhang
SEAM_Z0, SEAM_Z1 = 54.0, 58.0
LID_Z0, LID_Z1 = 58.0, 88.0
BAND_W = 16.0        # steel band width
BAND_T = 2.5         # band thickness
CAP = 22.0           # corner cap size
BEACON_Z1 = 100.0

SLOTS = ["steel", "band", "seam", "beacon"]
COLOURS = {"steel": "#2E3036", "band": "#4A4D55", "seam": "#9B3DFF", "beacon": "#FFFFFF"}


def box(bm, cx, cy, cz, sx, sy, sz, slot, bevel=0.0):
    """Axis-aligned box centred at (cx, cy, cz) of size (sx, sy, sz); optional chamfer (one segment) on every edge."""
    ret = bmesh.ops.create_cube(bm, size=1.0)
    verts = ret["verts"]
    bmesh.ops.scale(bm, vec=Vector((sx, sy, sz)), verts=verts)
    bmesh.ops.translate(bm, vec=Vector((cx, cy, cz)), verts=verts)
    idx = SLOTS.index(slot)
    for f in {f for v in verts for f in v.link_faces}:
        f.material_index = idx
    if bevel > 0.0:
        edges = list({e for v in verts for e in v.link_edges})
        res = bmesh.ops.bevel(bm, geom=edges + verts, offset=bevel, segments=1, affect="EDGES", profile=0.5)
        for f in res.get("faces", []):
            f.material_index = idx


def cylinder(bm, cx, cy, z0, z1, radius, slot, segments=8, top_chamfer=0.0):
    ret = bmesh.ops.create_cone(bm, cap_ends=True, cap_tris=False, segments=segments, radius1=radius,
                                radius2=radius - top_chamfer if top_chamfer > 0 else radius, depth=z1 - z0)
    verts = ret["verts"]
    bmesh.ops.translate(bm, vec=Vector((cx, cy, (z0 + z1) * 0.5)), verts=verts)
    idx = SLOTS.index(slot)
    for f in {f for v in verts for f in v.link_faces}:
        f.material_index = idx


def build():
    bpy.ops.wm.read_factory_settings(use_empty=True)
    # 1 Blender unit = 1 cm: with FBX_SCALE_UNITS the FBX then holds centimetres (the legacy Unreal import read metres, 100 x).
    bpy.context.scene.unit_settings.scale_length = 0.01
    bm = bmesh.new()

    # Lower body, violet seam ring, lid.
    box(bm, 0, 0, SEAM_Z0 * 0.5 + 2.0, 2 * BODY_HALF, 2 * BODY_HALF, SEAM_Z0 - 4.0, "steel", bevel=3.0)
    box(bm, 0, 0, (SEAM_Z0 + SEAM_Z1) * 0.5, 2 * BODY_HALF - 3.0, 2 * BODY_HALF - 3.0, SEAM_Z1 - SEAM_Z0 + 0.4, "seam")
    box(bm, 0, 0, (LID_Z0 + LID_Z1) * 0.5, 2 * LID_HALF, 2 * LID_HALF, LID_Z1 - LID_Z0, "steel", bevel=4.0)
    # Plinth under the body (keeps the bottom seam off the floor).
    box(bm, 0, 0, 2.0, 2 * BODY_HALF - 2.0, 2 * BODY_HALF - 2.0, 4.0, "band")

    # Vertical violet seams between the side plates: two per face of the lower body.
    for s in (-1, 1):
        for off in (-30.0, 30.0):
            box(bm, s * (BODY_HALF + 0.3), off, SEAM_Z0 * 0.5 + 4.0, 1.2, 2.6, SEAM_Z0 - 14.0, "seam")
            box(bm, off, s * (BODY_HALF + 0.3), SEAM_Z0 * 0.5 + 4.0, 2.6, 1.2, SEAM_Z0 - 14.0, "seam")

    # Two steel bands crossing the lid and running down every side to the plinth.
    top = LID_Z1 + BAND_T * 0.5
    box(bm, 0, 0, top, 2 * LID_HALF + 2 * BAND_T, BAND_W, BAND_T, "band", bevel=0.8)
    box(bm, 0, 0, top + 0.05, BAND_W, 2 * LID_HALF + 2 * BAND_T, BAND_T, "band", bevel=0.8)
    for s in (-1, 1):
        # Lid sides.
        box(bm, s * (LID_HALF + BAND_T * 0.5), 0, (LID_Z0 + LID_Z1) * 0.5 + BAND_T * 0.5, BAND_T, BAND_W, LID_Z1 - LID_Z0 + BAND_T, "band", bevel=0.6)
        box(bm, 0, s * (LID_HALF + BAND_T * 0.5), (LID_Z0 + LID_Z1) * 0.5 + BAND_T * 0.5, BAND_W, BAND_T, LID_Z1 - LID_Z0 + BAND_T, "band", bevel=0.6)
        # Body sides.
        box(bm, s * (BODY_HALF + BAND_T * 0.5), 0, SEAM_Z0 * 0.5, BAND_T, BAND_W, SEAM_Z0, "band", bevel=0.6)
        box(bm, 0, s * (BODY_HALF + BAND_T * 0.5), SEAM_Z0 * 0.5, BAND_W, BAND_T, SEAM_Z0, "band", bevel=0.6)

    # Chunky corner caps, top and bottom.
    for sx in (-1, 1):
        for sy in (-1, 1):
            cx, cy = sx * (HALF - CAP * 0.5), sy * (HALF - CAP * 0.5)
            box(bm, cx, cy, LID_Z1 - CAP * 0.5 + 3.0, CAP, CAP, CAP, "band", bevel=4.0)
            box(bm, cx, cy, CAP * 0.5, CAP, CAP, CAP, "band", bevel=4.0)

    # Rivets along the bands: lid top (4 per arm) and every band side (2 on the lid, 3 on the body).
    rivet_r, rivet_h = 2.2, 1.6
    z_top = top + BAND_T * 0.5
    for d in (-44.0, -26.0, 26.0, 44.0):
        for off in (-5.0, 5.0):
            cylinder(bm, d, off, z_top - 0.2, z_top + rivet_h, rivet_r, "band", segments=6, top_chamfer=0.8)
            cylinder(bm, off, d, z_top - 0.2, z_top + rivet_h, rivet_r, "band", segments=6, top_chamfer=0.8)
    side_z = (66.0, 80.0, 12.0, 28.0, 44.0)
    for z in side_z:
        half = LID_HALF if z > LID_Z0 else BODY_HALF
        for s in (-1, 1):
            for off in (-5.0, 5.0):
                for axis in ("x", "y"):
                    ret = bmesh.ops.create_cone(bm, cap_ends=True, cap_tris=False, segments=6, radius1=rivet_r,
                                                radius2=rivet_r - 0.8, depth=rivet_h + 0.2)
                    verts = ret["verts"]
                    rot = Matrix.Rotation(math.radians(90 * s), 4, "Y" if axis == "x" else "X")
                    if axis == "y":
                        rot = Matrix.Rotation(math.radians(-90 * s), 4, "X")
                    bmesh.ops.rotate(bm, verts=verts, cent=Vector((0, 0, 0)), matrix=rot)
                    out = half + BAND_T + rivet_h * 0.5 - 0.1
                    pos = Vector((s * out, off, z)) if axis == "x" else Vector((off, s * out, z))
                    bmesh.ops.translate(bm, vec=pos, verts=verts)
                    for f in {f for v in verts for f in v.link_faces}:
                        f.material_index = SLOTS.index("band")

    # Beacon: low housing on the band crossing, white light cap on it.
    housing_z0 = top + BAND_T * 0.5 - 0.2
    cylinder(bm, 0, 0, housing_z0, housing_z0 + 5.0, 11.0, "band", segments=12, top_chamfer=1.5)
    cylinder(bm, 0, 0, housing_z0 + 4.8, BEACON_Z1, 7.0, "beacon", segments=12, top_chamfer=2.0)

    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.01)
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)

    me = bpy.data.meshes.new("SM_ArmoredCrate")
    bm.to_mesh(me)
    bm.free()
    obj = bpy.data.objects.new("SM_ArmoredCrate", me)
    bpy.context.scene.collection.objects.link(obj)
    for name in SLOTS:
        me.materials.append(rr.make_material(name, COLOURS[name], roughness=0.6, metallic=0.3 if name in ("steel", "band") else 0.0))
    for p in me.polygons:
        p.use_smooth = False

    # UV0 (flat colours, any layout) and a non-overlapping lightmap UV1.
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
    if dims[0] > 134.0 or dims[1] > 134.0:
        warnings.append("footprint above 2 cells (134 cm)")
    if abs(dims[2] - BEACON_Z1) > 0.5:
        warnings.append("height differs from 100 cm")
    rr.export_fbx(FBX, obj)
    report = rr.write_report(REPORT, obj, warnings=warnings, slots=SLOTS, footprint_cells=2, cell_cm=67,
                             pivot="bottom centre", source="Art/Source/armored-crate/20261114-171825-armored-crate-1.png")
    print("ARMORED_CRATE_REPORT", report)
    if preview:
        rr.render_preview(preview, ortho_scale=190.0, target=(0, 0, 50))


main()
