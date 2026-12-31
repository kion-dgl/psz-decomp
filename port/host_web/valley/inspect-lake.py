"""Rebuild the exact web mesh in a local Blender scene for inspection.
Run check-lake.mjs --dump first. No geometry is sent to the web server.
"""

import base64
import json
from pathlib import Path

import bpy  # isort: split

import bmesh
import numpy as np
from mathutils import Vector
from mathutils.bvhtree import BVHTree

out = Path(__file__).resolve().parents[2] / "build/field-studies/lake"
data = json.loads((out / "scene.json").read_text())
bpy.ops.wm.read_factory_settings(use_empty=True)
scene = bpy.context.scene
scene.name = "Lake Bend"
scene.world = bpy.data.worlds.new("Valley sky")
scene.world.color = (0.85, 0.78, 0.63)
scene.view_settings.view_transform = "Standard"
scene.render.resolution_x = 1280
scene.render.resolution_y = 720
scene.render.resolution_percentage = 100
scene.render.engine = "CYCLES"
scene.cycles.samples = 8
scene.cycles.use_denoising = False


def image(key):
    w, h, s = data["textures"][key]
    img = bpy.data.images.new(key, width=w, height=h, alpha=True)
    a = (
        np.frombuffer(base64.b64decode(s), dtype=np.uint8)
        .reshape(-1, 4)
        .astype(np.float32)
        / 255
    )
    if key == "shade":
        img.colorspace_settings.name = "Non-Color"
    # Byte images pack these values verbatim. The sRGB conversion happens
    # once on texture lookup, just as it does in the browser.
    img.pixels.foreach_set(a.ravel())
    img.update()
    img.pack()
    return img


def material(key):
    mat = bpy.data.materials.new(key)
    mat.use_nodes = True
    nodes = mat.node_tree.nodes
    link = mat.node_tree.links.new
    nodes.clear()

    def add(t, x, y):
        n = nodes.new("ShaderNode" + t)
        n.location = x, y
        return n

    tex = add("TexImage", -800, 400)
    tex.image = image(key)
    tex.interpolation = "Closest"
    color = add("VertexColor", -800, 0)
    color.layer_name = "Baked light"

    def multiply(a, b, x):
        mult = add("MixRGB", x, 300)
        mult.blend_type = "MULTIPLY"
        mult.inputs[0].default_value = 1
        link(a, mult.inputs[1])
        link(b, mult.inputs[2])
        return mult.outputs[0]

    product = multiply(tex.outputs[0], color.outputs[0], -450)
    if key == "lake":
        uv = add("UVMap", -800, -250)
        uv.uv_map = "Shadows"
        mask = add("TexImage", -500, -180)
        mask.image = image("shade")
        link(uv.outputs[0], mask.inputs[0])
        product = multiply(product, mask.outputs[0], -200)
    light = add("Emission", 40, 300)
    link(product, light.inputs[0])
    clear = add("BsdfTransparent", 40, 80)
    mix = add("MixShader", 280, 250)
    link(tex.outputs["Alpha"], mix.inputs[0])
    link(clear.outputs[0], mix.inputs[1])
    link(light.outputs[0], mix.inputs[2])
    link(mix.outputs[0], add("OutputMaterial", 500, 250).inputs[0])
    return mat


def surface_tree(name):
    mesh = bpy.data.objects[name].data
    return BVHTree.FromPolygons(
        [v.co for v in mesh.vertices],
        [p.vertices[:] for p in mesh.polygons],
        all_triangles=True,
    )


def inspect(obj):
    bm = bmesh.new()
    bm.from_mesh(obj.data)
    bm.faces.ensure_lookup_table()
    assert not any(f.calc_area() <= 1e-9 for f in bm.faces)
    invalid = [e for e in bm.edges if not e.is_boundary and not e.is_contiguous]
    boundary = [e for e in bm.edges if e.is_boundary]
    print(
        obj.name,
        len(bm.verts),
        "vertices",
        len(bm.faces),
        "faces",
        len(boundary),
        "boundary",
        len(invalid),
        "bad edges",
    )
    if obj.name in ("Island", "Sandstone"):
        assert not invalid
        assert all(max(v.co.z for v in e.verts) < -2 for e in boundary)
        # Neighboring cliff shelves overlap deliberately. Check individual
        # connected components for self intersections and flipped normals.
        components = {}
        count = 0
        for f in bm.faces:
            if f.index in components:
                continue
            count += 1
            queue = [f]
            while queue:
                n = queue.pop()
                if n.index in components:
                    continue
                components[n.index] = count
                queue.extend(
                    i
                    for e in n.edges
                    for i in e.link_faces
                    if i.index not in components
                )
        tree = BVHTree.FromBMesh(bm)
        hits = []
        for a, b in tree.overlap(tree):
            if a >= b or components[a] != components[b]:
                continue
            if set(bm.faces[a].verts).isdisjoint(bm.faces[b].verts):
                hits.append((a, b))
        print(count, "components,", len(hits), "self-intersections", hits[:4])
        assert not hits
        if obj.name == "Island":
            assert count == 1
        else:
            assert not boundary
            # A closed shell with every face reversed also has paired edges.
            # Check signed volume per formation before enabling backface culling.
            volumes = np.zeros(count)
            for face in bm.faces:
                a, b, c = (np.asarray(v.co, dtype=float) for v in face.verts)
                volumes[components[face.index] - 1] += a @ np.cross(b, c) / 6
            assert np.all(volumes > 0), "Inside-out sandstone"
            bed = surface_tree("Basin")
            island = surface_tree("Island")
            anchored = {components[i] for i, _ in tree.overlap(bed)}
            print(len(anchored), "formations intersect the bed")
            assert len(anchored) == count, "Floating or buried formation"
            assert not tree.overlap(island), "Cliff cuts through the path"
            assert not bed.overlap(island), "Lake bed cuts through the bank"
    if obj.name == "Scrub":
        # Each foliage card consists of two consecutive triangles.
        cards = BVHTree.FromBMesh(bm)
        rooted = {
            i // 2
            for surface in ("Island", "Basin")
            for i, _ in cards.overlap(surface_tree(surface))
        }
        assert len(rooted) * 2 == len(bm.faces), "Unrooted plant card"
    bm.free()


def model(name, keys):
    vert_ids = {}
    faces = []
    layers = []
    colors = []
    ids = []
    mats = []
    for key in keys:
        g = data["groups"][key]
        pos = np.asarray(g["position"], np.float32).reshape(-1, 3)
        ids.extend([len(mats)] * (len(pos) // 3))
        mats.append(material(g["name"]))
        for x, y, z in pos:
            xyz = (float(x), float(-z), float(y))
            faces.append(vert_ids.setdefault(xyz, len(vert_ids)))
        layers.extend(g["uv"])
        colors.extend(g["color"])
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata(list(vert_ids), [], np.array(faces).reshape(-1, 3).tolist())
    for mat in mats:
        mesh.materials.append(mat)
    mesh.polygons.foreach_set("material_index", np.array(ids, np.int32))
    uv = mesh.uv_layers.new(name="Surface")
    uv.data.foreach_set("uv", np.array(layers, np.float32))
    if name == "Water":
        mask = mesh.uv_layers.new(name="Shadows")
        mask.data.foreach_set("uv", np.array(data["groups"]["lake"]["uv1"], np.float32))
        mesh.uv_layers["Surface"].active_render = True
    col = mesh.color_attributes.new(
        name="Baked light", type="FLOAT_COLOR", domain="CORNER"
    )
    rgba = np.ones((len(mesh.loops), 4), np.float32)
    rgba[:, :3] = np.asarray(colors).reshape(-1, 3)
    col.data.foreach_set("color", rgba.ravel())
    mesh.update()
    assert not mesh.validate(verbose=True), name
    obj = bpy.data.objects.new(name, mesh)
    scene.collection.objects.link(obj)
    inspect(obj)
    return obj


model("Island", ["deco1", "oas1", "pass1", "flo1", "step2"])
model("Basin", ["uf1"])
model("Sandstone", ["rock1"])
model("Water", ["lake"])
model("Scrub", ["reaf1", "reaf2", "reaf3"])
model("Warp pads", ["swarp1", "bwarp1", "swarp3"])


def camera(name, eye, target, ortho=None):
    cam = bpy.data.cameras.new(name)
    cam.sensor_fit = "VERTICAL"
    cam.angle_y = np.deg2rad(44)
    cam.clip_end = 650
    if ortho:
        cam.sensor_fit = "HORIZONTAL"
        cam.type = "ORTHO"
        cam.ortho_scale = ortho
    obj = bpy.data.objects.new(name, cam)
    scene.collection.objects.link(obj)
    obj.location = eye
    obj.rotation_euler = (
        (Vector(target) - Vector(eye)).to_track_quat("-Z", "Y").to_euler()
    )
    obj.hide_set(True)
    return obj


scene.camera = camera("Plan", (43, 80, 290), (43, 80, 0), 482)
for x, z, u, v, i, j in data["spans"]:
    for a, b, c, d, n in ((x, z, u, v, "out"), (u, v, x, z, "back")):
        camera(f"Crossing {i + 1} {n}", (2 * a - c, d - 2 * b, 2.25), (c, -d, 0.25))
# The browser draws the panorama separately. Keep it outside all playable
# geometry in Blender, locked to the active camera via data-only drivers.
sky = np.asarray(data["sky"]).reshape(-1, 8)
data["groups"]["horizon"] = {
    "name": data["horizon"],
    "position": (sky[:, :3] * 5).ravel(),
    "uv": sky[:, 3:5].ravel(),
    "color": sky[:, 5:].ravel(),
}
rim = model("Horizon", ["horizon"])
for i in range(3):
    driver = rim.driver_add("location", i).driver
    driver.type = "AVERAGE"
    var = driver.variables.new()
    var.type = "SINGLE_PROP"
    var.targets[0].id_type = "SCENE"
    var.targets[0].id = scene
    var.targets[0].data_path = f"camera.location[{i}]"
rim.hide_set(True)
for role in ("startPad", "exitPad"):
    pos = data[role]
    marker = bpy.data.objects.new(role, None)
    marker.location = pos["x"], -pos["z"], 0
    marker.empty_display_type = "CIRCLE"
    marker.empty_display_size = 2
    scene.collection.objects.link(marker)

for screen in bpy.data.screens:
    for area in screen.areas:
        if area.type == "VIEW_3D":
            space = area.spaces.active
            space.region_3d.view_location = (45, 76, 0)
            space.region_3d.view_distance = 188
            space.shading.color_type = "TEXTURE"
            space.overlay.show_overlays = False
bpy.context.preferences.filepaths.save_version = 0
bpy.ops.wm.save_as_mainfile(filepath=str(out / "Lake Bend.blend"), compress=True)
