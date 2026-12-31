"""Create static Blender floor cutaways from local rooms and seeded field graphs.

Requires bpy 4.5 and Shapely 2.1+ with GEOS 3.10+. No original scene file is
changed. Exported .blend files are local only.
"""

import argparse
import json
import math
import sys
from pathlib import Path

import bpy
from shapely import constrained_delaunay_triangles, Polygon
from mathutils import Vector

sys.path.insert(0, str(Path(__file__).resolve().parent))
import layouts
from render_atlas import material_shader
from fit import SPECIAL, read_samples


def triangles(geom):
    if geom.is_empty or geom.area < 1e-7:
        return
    if geom.geom_type == "Polygon":
        if len(geom.exterior.coords) == 4 and not geom.interiors:
            yield list(geom.exterior.coords)[:3]
        else:
            for tri in constrained_delaunay_triangles(geom).geoms:
                yield list(tri.exterior.coords)[:3]
    elif hasattr(geom, "geoms"):
        for part in geom.geoms:
            yield from triangles(part)


def cutaway(code):
    """Clip GLB triangles to walkable regions, interpolating UVs and lighting."""
    if code[-3:] in SPECIAL:
        code = "s00a_" + code[-3:]
    glb = layouts.ROOT / "assets/stages" / code[1:3] / code[3] / (code + ".glb")
    bpy.ops.import_scene.gltf(filepath=str(glb))
    src = bpy.context.object
    mesh = src.data
    mesh.calc_loop_triangles()
    poly, _ = layouts.floor(code, 0)
    vertices = []
    filters = []
    uv = []
    colors = []
    source_color = mesh.color_attributes[0] if len(mesh.color_attributes) else None
    layer = mesh.uv_layers.active
    for t in mesh.loop_triangles:
        # X,-Y projects Blender back into the collision file's local X,Z.
        coords = [mesh.vertices[i].co for i in t.vertices]
        if min(p.z for p in coords) > 0.45 or max(p.z for p in coords) < -0.5:
            continue
        points = [(p.x, -p.y) for p in coords]
        (x, y), (u, v), (s, q) = points
        det = (u - x) * (q - y) - (s - x) * (v - y)
        if abs(det) < 0.000001 or abs(t.normal.z) < 0.4:
            continue
        face = Polygon(points)
        if not face.intersects(poly):
            continue
        tex = [layer.data[l].uv[:] for l in t.loops]
        if source_color:
            ids = t.loops if source_color.domain == "CORNER" else t.vertices
            rgb = [source_color.data[i].color[:] for i in ids]
        else:
            rgb = [(1.0, 1.0, 1.0, 1.0)] * 3
        for part in triangles(face.intersection(poly)):
            filters.append(t.material_index)
            for px, py in part:
                b = ((px - x) * (q - y) - (s - x) * (py - y)) / det
                c = ((u - x) * (py - y) - (px - x) * (v - y)) / det
                weights = (1 - b - c, b, c)
                height = sum(w * p.z for w, p in zip(weights, coords))
                vertices.append((px, -py, height))
                uv.append(tuple(sum(w * p[i] for w, p in zip(weights, tex)) for i in range(2)))
                colors.append(tuple(sum(w * p[i] for w, p in zip(weights, rgb)) for i in range(4)))
    dest = bpy.data.meshes.new(code + " floor")
    dest.from_pydata(vertices, [], [(i, i + 1, i + 2) for i in range(0, len(vertices), 3)])
    for mat in mesh.materials:
        material_shader(mat)
        dest.materials.append(mat)
    for f, mid in zip(dest.polygons, filters):
        f.material_index = mid
    newuv = dest.uv_layers.new()
    for i, val in enumerate(uv):
        newuv.data[i].uv = val
    attr = dest.color_attributes.new(
        name=source_color.name if source_color else "Color", type="FLOAT_COLOR", domain="POINT"
    )
    for i, val in enumerate(colors):
        attr.data[i].color = val
    dest.update()
    bpy.data.objects.remove(src, do_unlink=True)
    if not vertices:
        raise ValueError("No terrain " + code)
    return dest


def render(args, stage, rooms, seed, label, adjustments):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    scene = bpy.context.scene
    scene.world = bpy.data.worlds.new("Slate")
    scene.world.color = (0.004, 0.012, 0.016)
    scene.render.engine = "CYCLES"
    scene.cycles.samples = 4
    scene.cycles.use_denoising = False
    scene.cycles.max_bounces = 0
    scene.render.threads_mode = "FIXED"
    scene.render.threads = 2
    scene.render.resolution_x = 1200
    scene.render.resolution_y = 900
    scene.render.resolution_percentage = 100
    scene.view_settings.view_transform = "Standard"
    spacing = {(i, j): dist for i, j, dist in adjustments}
    positions, hits = layouts.place(rooms, spacing)
    models = {}
    for i, (code, rot, adj, _) in enumerate(rooms):
        if code not in models:
            models[code] = cutaway(code)
        obj = bpy.data.objects.new(f"{i:02} {code}", models[code])
        scene.collection.objects.link(obj)
        x, z = positions[i]
        obj.location = (x, -z, 0)
        obj.rotation_euler.z = -rot * math.pi / 2
    for i, j, dist in adjustments:
        code, rot, adj, _ = rooms[i]
        d = adj.index(j)
        u, v = layouts.floor(code, rot)[1][d]
        dx, dz = layouts.STEPS[d]
        x, z = positions[i]
        bpy.ops.mesh.primitive_plane_add(
            size=1, location=(x + u + dist * dx / 2, -z - v - dist * dz / 2, -0.01)
        )
        ob = bpy.context.object
        ob.name = f"Extra span {i} to {j}"
        ob.scale = (dist, 6, 1) if dx else (6, dist, 1)
        mat = bpy.data.materials.new("Spacing study")
        mat.use_nodes = True
        bs = mat.node_tree.nodes.get("Principled BSDF")
        bs.inputs["Emission Color"].default_value = (1, 0.52, 0.13, 1)
        bs.inputs["Emission Strength"].default_value = 1
        ob.data.materials.append(mat)
    bpy.context.view_layer.update()
    corners = [ob.matrix_world @ Vector(v) for ob in scene.objects for v in ob.bound_box]
    x0, x1 = min(p.x for p in corners), max(p.x for p in corners)
    y0, y1 = min(p.y for p in corners), max(p.y for p in corners)
    bpy.ops.object.camera_add(location=((x0 + x1) / 2, (y0 + y1) / 2, 90))
    cam = scene.camera = bpy.context.object
    cam.data.type = "ORTHO"
    cam.data.ortho_scale = max(x1 - x0, (y1 - y0) * 4 / 3) * 1.08
    name = f"{stage}-{seed}-{label}"
    scene.render.filepath = str(args.web / (name + ".png"))
    bpy.ops.render.render(write_still=True)
    bpy.ops.file.pack_all()
    bpy.ops.wm.save_as_mainfile(filepath=str(args.blends / (name + ".blend")), compress=True)
    return dict(
        name=name,
        stage=stage,
        seed=seed,
        label=label,
        rooms=len(rooms),
        conflicts=len(hits),
        additions=adjustments,
    )


def main():
    p = argparse.ArgumentParser()
    p.add_argument("root", type=Path)
    p.add_argument("results", type=Path)
    p.add_argument("web", type=Path)
    p.add_argument("blends", type=Path)
    args = p.parse_args()
    layouts.ROOT = args.root.resolve()
    args.web = args.web.resolve()
    args.blends = args.blends.resolve()
    args.web.mkdir(parents=True, exist_ok=True)
    args.blends.mkdir(parents=True, exist_ok=True)
    report = []
    for stage, multi, seed, rooms in read_samples(args.results):
        if multi or seed != 1337:
            continue
        report.append(render(args, stage, rooms, seed, "base", []))
    rows = json.loads((args.results / "options.json").read_text())
    for stage in sorted(set(r["stage"] for r in rows)):
        row = max(
            (r for r in rows if r["stage"] == stage and not r["remaining"]),
            key=lambda r: sum(item[2] for item in r["clashes"]),
        )
        for label, changes in [("overlap", []), ("adjusted", row["changes"])]:
            report.append(render(args, stage, row["rooms"], row["seed"], label, changes))
            report[-1]["multi"] = row["multi"]
    (args.web / "fields.json").write_text(json.dumps(report))


if __name__ == "__main__":
    main()
