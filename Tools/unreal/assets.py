"""Creates or updates editor assets from a JSON sheet, headless, editor closed: `node Tools/unreal/ue.js assets <sheet.json>`.
One sheet replaces one setup_*.py or import_*_icon.py script. Every part is optional and done in this order:
{ "icons": [{ "name": "T_Icon_x", "source": "Art/UI/Icons/T_Icon_x.png", "folder": "/Game/RogueRigs/UI/Icons", "like": "<texture path>" }],
      only name is required; the texture settings are copied from `like` (default T_Icon_carbine)
  "materials": [{ "path": "/Game/.../MI_X", "parent": "/Game/.../M_X", "vectors": { "Color": [r,g,b,a] }, "scalars": { "Opacity": 0.9 }, "textures": {} }],
  "blueprints": [{ "path": "/Game/.../BP_X", "parent": "/Script/RogueRigs.RRX", "copy_of": "/Game/.../BP_Y",
      "components": [{ "name": "Ring", "class": "StaticMeshComponent", "under": "Root", "mesh": "/Engine/BasicShapes/Plane", "materials": ["<path>"],
                       "scale": [x,y,z], "location": [x,y,z], "collision": "NoCollision", "shadow": false, "props": { "generate_overlap_events": false } }],
      "defaults": { "ProjectileClass": "class:/Game/.../BP_Z", "Icon": "asset:/Game/.../T_X", "Range": 800, "Offset": { "vector": [x,y,z] }, "Tint": { "color": [r,g,b,a] } } }],
  "weapon": { "blueprint": "/Game/.../BP_X", "description": "Shown in the offer." } }      adds it to the BP_Miner catalogue when missing
A component that exists (same name, inherited or not) is updated, else it is added. Rerunnable. Materials made of nodes and special logic
still need a script. Prints one "ASSETS" line per asset, read back from the saved asset."""
import json
import os
import unreal

MINER = "/Game/RogueRigs/Blueprints/Player/BP_Miner"
ICONS = "/Game/RogueRigs/UI/Icons"
KEPT = ("compression_settings", "mip_gen_settings", "filter", "srgb", "never_stream", "address_x", "address_y", "lod_group")
tools = unreal.AssetToolsHelpers.get_asset_tools()
lib = unreal.EditorAssetLibrary
mel = unreal.MaterialEditingLibrary
bel = unreal.BlueprintEditorLibrary
sub = unreal.get_engine_subsystem(unreal.SubobjectDataSubsystem)
fl = unreal.SubobjectDataBlueprintFunctionLibrary


def log(text):
    unreal.log("ASSETS " + text)


def known(sheet, keys, where):
    extra = set(sheet) - set(keys)
    if extra:
        raise RuntimeError("{}: unknown field {}".format(where, ", ".join(sorted(extra))))


def load(path):
    asset = lib.load_asset(path) if lib.does_asset_exist(path) else None
    if asset is None:
        raise RuntimeError("no asset " + path)
    return asset


def value(v):
    if isinstance(v, str) and v.startswith("class:"):
        path = v[6:]
        return unreal.load_class(None, path) if path.startswith("/Script/") else bel.generated_class(load(path))
    if isinstance(v, str) and v.startswith("asset:"):
        return load(v[6:])
    if isinstance(v, dict) and "vector" in v:
        return unreal.Vector(*v["vector"])
    if isinstance(v, dict) and "color" in v:
        return unreal.LinearColor(*v["color"])
    return v


def shown(v):
    return v.get_name() if isinstance(v, unreal.Object) else str(v)


def icon(s):
    known(s, ("name", "source", "folder", "like"), "icon")
    folder = s.get("folder", ICONS)
    source = os.path.join(unreal.Paths.convert_relative_path_to_full(unreal.Paths.project_dir()), s.get("source", "Art/UI/Icons/" + s["name"] + ".png"))
    if not os.path.isfile(source):
        raise RuntimeError("no file " + source)
    task = unreal.AssetImportTask()
    for k, v in dict(filename=source, destination_path=folder, destination_name=s["name"], replace_existing=True, automated=True, save=False).items():
        task.set_editor_property(k, v)
    tools.import_asset_tasks([task])
    path = folder + "/" + s["name"]
    tex, ref = load(path), load(s.get("like", ICONS + "/T_Icon_carbine"))
    for p in KEPT:
        tex.set_editor_property(p, ref.get_editor_property(p))
    lib.save_loaded_asset(tex)
    tex = load(path)
    log("{} {}x{} {}".format(path, tex.blueprint_get_size_x(), tex.blueprint_get_size_y(), "settings as " + ref.get_name()))


def material(s):
    known(s, ("path", "parent", "vectors", "scalars", "textures"), s.get("path", "material"))
    folder, name = s["path"].rsplit("/", 1)
    mi = lib.load_asset(s["path"]) if lib.does_asset_exist(s["path"]) else tools.create_asset(name, folder, unreal.MaterialInstanceConstant, unreal.MaterialInstanceConstantFactoryNew())
    parent = load(s["parent"])
    mel.set_material_instance_parent(mi, parent)
    for kind, names, put in (("vectors", mel.get_vector_parameter_names, lambda n, v: mel.set_material_instance_vector_parameter_value(mi, n, unreal.LinearColor(*v))),
                             ("scalars", mel.get_scalar_parameter_names, lambda n, v: mel.set_material_instance_scalar_parameter_value(mi, n, v)),
                             ("textures", mel.get_texture_parameter_names, lambda n, v: mel.set_material_instance_texture_parameter_value(mi, n, load(v)))):
        have = [str(n) for n in names(parent)]
        for n, v in s.get(kind, {}).items():
            if n not in have:
                raise RuntimeError("{} has no {} parameter {} (it has: {})".format(s["parent"], kind[:-1], n, ", ".join(have)))
            put(n, v)
    mel.update_material_instance(mi)
    lib.save_loaded_asset(mi)
    log("{} parent {} {}".format(s["path"], parent.get_name(), {**s.get("vectors", {}), **s.get("scalars", {}), **s.get("textures", {})}))


def components(bp):
    return [(h, fl.get_object(fl.get_data(h))) for h in sub.k2_gather_subobject_data_for_blueprint(bp)]


def plain(obj):
    name = obj.get_name()
    return name[:-len("_GEN_VARIABLE")] if name.endswith("_GEN_VARIABLE") else name


def component(bp, s):
    known(s, ("name", "class", "under", "mesh", "materials", "scale", "location", "collision", "shadow", "props"), s.get("name", "component"))
    all_of = [(h, o) for h, o in components(bp) if o is not None]
    c = next((o for _, o in all_of if isinstance(o, unreal.ActorComponent) and plain(o) == s["name"]), None)
    if c is None:
        scene = [(h, o) for h, o in all_of if isinstance(o, unreal.SceneComponent)]
        under = next((h for h, o in scene if plain(o) == s["under"]), None) if "under" in s else (scene[0][0] if scene else components(bp)[0][0])
        if under is None:
            raise RuntimeError("{}: no component {} (it has: {})".format(bp.get_name(), s["under"], ", ".join(plain(o) for _, o in scene)))
        params = unreal.AddNewSubobjectParams(parent_handle=under, new_class=getattr(unreal, s.get("class", "StaticMeshComponent")), blueprint_context=bp)
        handle, fail = sub.add_new_subobject(params)
        if not fl.is_handle_valid(handle):
            raise RuntimeError("{}: component {} not added: {}".format(bp.get_name(), s["name"], fail))
        sub.rename_subobject(handle, unreal.Text(s["name"]))
        c = fl.get_object(fl.get_data(handle))
    if "mesh" in s:
        c.set_editor_property("static_mesh", load(s["mesh"]))
    if "materials" in s:
        c.set_editor_property("override_materials", [load(m) for m in s["materials"]])
    if "scale" in s:
        c.set_editor_property("relative_scale3d", unreal.Vector(*s["scale"]))
    if "location" in s:
        c.set_editor_property("relative_location", unreal.Vector(*s["location"]))
    if "collision" in s:
        c.set_collision_profile_name(s["collision"])
    if "shadow" in s:
        c.set_editor_property("cast_shadow", s["shadow"])
    for k, v in s.get("props", {}).items():
        c.set_editor_property(k, value(v))


def blueprint(s):
    known(s, ("path", "parent", "copy_of", "components", "defaults"), s.get("path", "blueprint"))
    folder, name = s["path"].rsplit("/", 1)
    parent = value("class:" + s["parent"]) if "parent" in s else None
    if not lib.does_asset_exist(s["path"]):
        if "copy_of" in s:
            load(s["copy_of"])
            lib.duplicate_asset(s["copy_of"], s["path"])
        else:
            factory = unreal.BlueprintFactory()
            factory.set_editor_property("parent_class", parent)
            tools.create_asset(name, folder, unreal.Blueprint, factory)
    bp = load(s["path"])
    if "copy_of" in s and parent is not None:
        bel.reparent_blueprint(bp, parent)
    for c in s.get("components", []):
        component(bp, c)
    bel.compile_blueprint(bp)
    cdo = unreal.get_default_object(bel.generated_class(bp))
    for k, v in s.get("defaults", {}).items():
        cdo.set_editor_property(k, value(v))
    bel.compile_blueprint(bp)
    lib.save_loaded_asset(bp)
    bp = load(s["path"])
    cdo = unreal.get_default_object(bel.generated_class(bp))
    log("{} {}".format(s["path"], ", ".join("{}={}".format(k, shown(cdo.get_editor_property(k))) for k in s.get("defaults", {}))))
    wanted = [c["name"] for c in s.get("components", [])]
    for _, o in components(bp):
        if o is not None and isinstance(o, unreal.ActorComponent) and plain(o) in wanted:
            mesh = o.get_editor_property("static_mesh") if isinstance(o, unreal.StaticMeshComponent) else None
            log("  {} {}".format(plain(o), "mesh {} scale {} at {} materials {}".format(shown(mesh), o.get_editor_property("relative_scale3d").to_tuple(), o.get_editor_property("relative_location").to_tuple(), [m.get_name() for m in o.get_editor_property("override_materials") if m]) if mesh else type(o).__name__))


def weapon(s):
    known(s, ("blueprint", "description"), "weapon")
    cls = value("class:" + s["blueprint"])
    bp = load(MINER)
    miner = unreal.get_default_object(bel.generated_class(bp))
    catalogue = list(miner.get_editor_property("WeaponCatalogue"))
    found = any(e.get_editor_property("WeaponClass") == cls for e in catalogue)
    if not found:
        entry = unreal.RRWeaponCatalogueEntry()
        entry.set_editor_property("WeaponClass", cls)
        entry.set_editor_property("Description", s["description"])
        miner.set_editor_property("WeaponCatalogue", catalogue + [entry])
        bel.compile_blueprint(bp)
        lib.save_loaded_asset(bp)
    log("catalogue: {} {}".format(cls.get_name(), "already there" if found else "added"))


with open(os.environ["RR_ASSETS"], encoding="utf-8-sig") as f:
    sheet = json.load(f)
known(sheet, ("note", "icons", "materials", "blueprints", "weapon"), "sheet")
for part, make in (("icons", icon), ("materials", material), ("blueprints", blueprint)):
    for item in sheet.get(part, []):
        make(item)
if "weapon" in sheet:
    weapon(sheet["weapon"])
log("done")
