"""Blender 4.5 static field join studies. Run with bpy installed:
python render_joins.py PATH_TO_GODOT_PORT OUTPUT_DIRECTORY
The .blend files contain embedded art and belong outside the source tree.
"""

import sys
from pathlib import Path
import bpy
import bmesh
from mathutils import Matrix, Vector

ROOT = Path(sys.argv[1]).resolve() / "assets/stages/01/a"
OUT = Path(sys.argv[2]).resolve()
OUT.mkdir(exist_ok=True, parents=True)

# Blender imports GLB (x,y,z) as (x,-z,y). Travel is +Y, height is Z.
# Center each join on Y=0 and keep collision lips 28 units from room origins.
TRANSFORMS = {
    "sa1": ((-1, 0, -2), (0, -1, -28)),
    "tb3": ((0, -1, 12), (1, 0, 28)),
    "lc1": ((0, -1, -13.5), (1, 0, -28)),
    "lc2": ((0, 1, -10.5), (-1, 0, 28)),
}


def unlit(mat):
    nodes, links = mat.node_tree.nodes, mat.node_tree.links
    bs = nodes.get("Principled BSDF")
    tex = next(n for n in nodes if n.type == "TEX_IMAGE")
    tex.interpolation = "Closest"
    color = bs.inputs["Base Color"].links[0].from_socket
    links.new(color, bs.inputs["Emission Color"])
    bs.inputs["Emission Strength"].default_value = 1
    links.remove(bs.inputs["Base Color"].links[0])
    bs.inputs["Base Color"].default_value = (0, 0, 0, 1)
    bs.inputs["Specular IOR Level"].default_value = 0


def keep_outcrops(obj, sign):
    """Keep complete rock groups including their underwater reflections."""
    rock = obj.copy()
    rock.data = obj.data.copy()
    rock.name = obj.name + " outcrops"
    bpy.context.collection.objects.link(rock)
    bm = bmesh.new()
    bm.from_mesh(rock.data)
    bmesh.ops.delete(
        bm,
        geom=[f for f in bm.faces if "rock" not in rock.data.materials[f.material_index].name],
        context="FACES",
    )
    # The exports duplicate positions at UV seams.
    bmesh.ops.remove_doubles(bm, verts=list(bm.verts), dist=0.0001)
    unseen = set(bm.verts)
    while unseen:
        group = set()
        todo = [unseen.pop()]
        while todo:
            v = todo.pop()
            group.add(v)
            for e in v.link_edges:
                other = e.other_vert(v)
                if other in unseen:
                    unseen.remove(other)
                    todo.append(other)
        low, high = min(v.co.y for v in group), max(v.co.y for v in group)
        xmin, xmax = min(v.co.x for v in group), max(v.co.x for v in group)
        if sign * low < 3 and sign * high < 3:
            bmesh.ops.delete(bm, geom=list(group), context="VERTS")
        elif low < 3 and high > -3 and xmax - xmin > 10:
            # TB3 supplies the two large cliffs. SA1's eastern cliff would
            # intersect the same bay and cover the junction.
            if sign < 0:
                bmesh.ops.delete(bm, geom=list(group), context="VERTS")
            else:
                for v in group:
                    v.co.x += -12 if xmax < 0 else 7
        elif low < 3 and high > -3:
            for v in group:
                v.co.y += sign * 4
    bm.to_mesh(rock.data)
    bm.free()


def room(code, sign, gap, revised):
    bpy.ops.import_scene.gltf(filepath=str(ROOT / f"s01a_{code}.glb"))
    obj = bpy.context.object
    mesh = obj.data
    for mat in mesh.materials:
        unlit(mat)
    a, b = TRANSFORMS[code]
    mesh.transform(
        Matrix(((a[0], a[1], 0, a[2]), (b[0], b[1], 0, b[2]), (0, 0, 1, 0), (0, 0, 0, 1)))
    )
    if revised:
        keep_outcrops(obj, sign)
    sky = obj.copy()
    sky.data = mesh.copy()
    sky.name = code + " horizon"
    bpy.context.collection.objects.link(sky)
    for item in (obj, sky):
        bm = bmesh.new()
        bm.from_mesh(item.data)
        unwanted = [
            f
            for f in bm.faces
            if ("view1" in mesh.materials[f.material_index].name) != (item == sky)
            or (revised and "rock" in mesh.materials[f.material_index].name)
        ]
        bmesh.ops.delete(bm, geom=unwanted, context="FACES")
        if item == obj:
            # Keep terrain on its own side. Trim all materials including water.
            bmesh.ops.bisect_plane(
                bm,
                geom=list(bm.verts) + list(bm.edges) + list(bm.faces),
                plane_co=(0, sign * gap / 2, 0),
                plane_no=(0, -sign, 0),
                clear_outer=True,
                dist=0.00001,
            )
        bm.to_mesh(item.data)
        bm.free()
        item.data.update()
    if sign > 0:
        bpy.data.objects.remove(sky, do_unlink=True)
    else:
        sky.location = (-a[2], -b[2], 0)
        sky.data.transform(Matrix.Translation(sky.location))
        sky.location = (0, 0, 0)
        sky.scale = (1.65,) * 3
    return obj


def section(obj, material, y, side, outer=False):
    """Recover the two cut polylines with their per-corner shading."""
    m = obj.data
    colors = m.color_attributes[0]
    result = {}
    for face in m.polygons:
        if not m.materials[face.material_index].name.startswith(material) or (
            outer and "_1" in m.materials[face.material_index].name
        ):
            continue
        for loop in face.loop_indices:
            i = m.loops[loop].vertex_index
            co = tuple(m.vertices[i].co)
            if abs(co[1] - y) > 0.0001 or co[0] * side < 0 or (side and (abs(co[0]) > 5) != outer):
                continue
            uv = tuple(m.uv_layers.active.data[loop].uv)
            color = tuple(colors.data[i if colors.domain == "POINT" else loop].color)
            result[round(co[0], 5)] = (co, uv, color)
    if len(result) < 2:
        raise ValueError(f"Missing {material} cross section at {y}")
    return [result[k] for k in sorted(result)]


def connect(first, second, pair):
    # The assets use different texture phases. Preserve the road edges and
    # unwrap the repeated texture by a whole tile across the new surface.
    for name, material, side in [
        ("Trail", "1_pass1", 0),
        ("Left bank", "1_step", -1),
        ("Right bank", "1_step", 1),
        ("Underlay", "1_oas2_1" if pair == "valley" else "1_uf1", 0),
    ]:
        a = section(first, material, -3, side)
        b = section(second, material, 3, side)
        points = a + b
        uv = []
        for (x, y, z), (u, v), color in points:
            if name == "Trail" and y > 0:
                if pair == "valley":
                    u = 1 - u
                v += 2
            elif name == "Underlay":
                u, v = x / 10, y / 10
            elif side and y > 0:
                u += round(a[0][1][0] - b[0][1][0]) + side
            uv.append((u, v))
        # Advance along the nearer next X. Include every cut vertex even
        # where a diagonal splits only one of the two road edges.
        faces = []
        i, j = 0, len(a)
        while i < len(a) - 1 or j < len(points) - 1:
            if j == len(points) - 1 or (
                i < len(a) - 1 and points[i + 1][0][0] < points[j + 1][0][0]
            ):
                faces.append((i, i + 1, j))
                i += 1
            else:
                faces.append((i, j + 1, j))
                j += 1
        source = next(m for m in first.data.materials if m.name.startswith(material))
        make_strip(name, points, faces, source, uv)


def make_strip(name, points, faces, source, uv):
    mesh = bpy.data.meshes.new(name)
    mesh.from_pydata([p[0] for p in points], [], faces)
    mesh.materials.append(source)
    layer = mesh.uv_layers.new()
    for loop in mesh.loops:
        layer.data[loop.index].uv = uv[loop.vertex_index]
    attr = next(n for n in source.node_tree.nodes if n.type == "VERTEX_COLOR")
    col = mesh.color_attributes.new(
        name=attr.layer_name or "Color", type="FLOAT_COLOR", domain="POINT"
    )
    for i, (_, _, color) in enumerate(points):
        col.data[i].color = color
    ob = bpy.data.objects.new(name, mesh)
    bpy.context.collection.objects.link(ob)


def shape_shore(obj, sign):
    """Ease the outer bank toward the adjacent room without moving the trail."""
    mesh = obj.data
    for v in mesh.vertices:
        x, y, z = v.co
        if abs(x) < 10:
            continue
        weight = max(0, min(1, (24 - abs(y)) / 21))
        weight = weight * weight * (3 - 2 * weight)
        v.co.x -= sign * (6.7 if x < 0 else 5.0) * weight
    # Sink clipped foliage tips into the ground.
    for p in mesh.polygons:
        name = mesh.materials[p.material_index].name
        if not name.startswith("1_reaf"):
            continue
        for i in p.vertices:
            v = mesh.vertices[i]
            if abs(v.co.y - 3 * sign) < 0.001:
                v.co.z = -1.0
    mesh.update()


def shoreline(first, second, side):
    """Stitch the outer shore and its grass separately from the path banks."""
    for mat, label in [("1_step2", "Shore slope"), ("1_oas2", "Meadow")]:
        source = next(m for m in first.data.materials if m.name == mat)
        curves = []
        for obj, y in [(first, -3), (second, 3)]:
            edge = section(obj, mat, y, side, outer=True)
            edge.sort(key=lambda p: abs(p[0][0]))
            curves.append(edge)
        a, b = curves

        # Merge along normalized distance from the lake, preserving split edges.
        def offsets(line):
            start, end = line[0][0][0], line[-1][0][0]
            return [(p[0][0] - start) / (end - start) for p in line]

        def sample(line, t):
            s = offsets(line)
            j = next(i for i in range(1, len(s)) if s[i] >= t)
            f = (t - s[j - 1]) / (s[j] - s[j - 1])
            return [
                tuple(l + f * (r - l) for l, r in zip(x, y)) for x, y in zip(line[j - 1], line[j])
            ]

        ts = sorted(set(offsets(a) + offsets(b)))
        points, faces = [], []
        for row in range(7):
            f = row / 6
            for t in ts:
                pa, pb = sample(a, t), sample(b, t)
                xyz, _, color = [
                    tuple(l + f * (r - l) for l, r in zip(x, y)) for x, y in zip(pa, pb)
                ]
                x, y, z = xyz
                if mat == "1_step2":
                    uv = (y * 0.15, 0.007 + 0.493 * t)
                else:
                    uv = (x * 0.10, y * 0.10)
                points.append(((x, y, z), uv, color))
                if row and t:
                    k = len(points) - 1
                    faces.append((k - len(ts) - 1, k - len(ts), k, k - 1))
        make_strip(
            label + (" west" if side < 0 else " east"),
            points,
            faces,
            source,
            [p[1] for p in points],
        )


def study(pair, codes, gap, revised=False):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 12
    scene.cycles.use_denoising = False
    scene.cycles.max_bounces = 0
    scene.cycles.transparent_max_bounces = 8
    scene.view_settings.view_transform = "Standard"
    scene.render.resolution_x, scene.render.resolution_y = 960, 540
    scene.render.resolution_percentage = 100
    scene.world = bpy.data.worlds.new("Daylight")
    scene.world.color = (0.38, 0.65, 0.85)
    first = room(codes[0], -1, gap, revised)
    second = room(codes[1], 1, gap, revised)
    if revised:
        # A continuous bed stops the sky showing through the transparent lake.
        bpy.ops.mesh.primitive_plane_add(size=145, location=(0, 0, -6))
        bed = bpy.context.object
        bed.name = "Lake bed"
        mat = bpy.data.materials.new("Deep water")
        mat.use_nodes = True
        mat.node_tree.nodes.get("Principled BSDF").inputs["Emission Color"].default_value = (
            0.07,
            0.16,
            0.14,
            1,
        )
        mat.node_tree.nodes.get("Principled BSDF").inputs["Emission Strength"].default_value = 1
        bed.data.materials.append(mat)
        shape_shore(first, -1)
        shape_shore(second, 1)
        for side in (-1, 1):
            shoreline(first, second, side)
    if gap:
        connect(first, second, pair)
    bpy.ops.object.camera_add()
    camera = scene.camera = bpy.context.object
    camera.data.lens = 30
    camera.data.clip_end = 500
    label = pair + ("-bridge" if gap else "-direct")
    views = [
        ("overhead", (0, -0.01, 38), (0, 0, 0)),
        ("detail", (1, -10, 10), (0, 0, 0)),
        ("walk", (0, -10, 3.6), (0, 5, 0.6)),
    ]
    if pair == "valley":
        views += [
            ("shore", (1, -9, 7), (-20, 2, 0)),
            ("lake", (0, -0.01, 54), (0, 0, 0)),
            ("east", (-1, -10, 8), (33, 0, 0)),
        ]
    if revised:
        label = "valley-shore"
    for view, eye, aim in views:
        camera.data.lens = 16 if view == "lake" else 30
        camera.location = eye
        camera.rotation_euler = (Vector(aim) - Vector(eye)).to_track_quat("-Z", "Y").to_euler()
        scene.render.filepath = str(OUT / f"{label}-{view}.png")
        bpy.ops.render.render(write_still=True)
    bpy.ops.file.pack_all()
    bpy.ops.wm.save_as_mainfile(filepath=str(OUT / f"{label}.blend"), compress=True)


for pair, codes in [("valley", ("sa1", "tb3")), ("corner", ("lc1", "lc2"))]:
    for gap in (0, 6):
        study(pair, codes, gap)

study("valley", ("sa1", "tb3"), 6, True)
