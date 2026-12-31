"""Pair the inner and outer limits of two Valley banks, leaving the trail fixed."""

from pathlib import Path
import sys
import json
import bpy


def banks(mesh):
    bounds = {-1: [], 1: []}
    for face in mesh.polygons:
        if mesh.materials[face.material_index].name.split(".")[0] != "1_step2":
            continue
        for i in face.vertices:
            x, y, _ = mesh.vertices[i].co
            if abs(y) < 0.001 and abs(x) > 5:
                bounds[1 if x > 0 else -1].append(abs(x))
    if all(xs and max(xs) - min(xs) > 0.1 for xs in bounds.values()):
        return {s: (min(xs), max(xs)) for s, xs in bounds.items()}


def reshape(mesh, source, opposite):
    result = mesh.copy()
    for v in result.vertices:
        x, y, _ = v.co
        r = abs(x)
        if r <= 5 or y <= -24:
            continue
        sign = 1 if x > 0 else -1
        a, b = source[sign]
        c, d = opposite[-sign]
        if r < a:
            shift = (c - a) * (r - 5) / (a - 5)
        elif r < b:
            shift = c - a + ((d - b) - (c - a)) * (r - a) / (b - a)
        else:
            shift = d - b
        t = max(0, min(1, 1 + y / 24))
        v.co.x += sign * 0.5 * shift * t * t * (3 - 2 * t)
    result.update()
    return result


def pair(a, b):
    left, right = banks(a), banks(b)
    return reshape(a, left, right), reshape(b, right, left)


def queue(root, out):
    from render_atlas import prepare

    rows = [
        c
        for c in json.loads((out / "validated.json").read_text())["cases"]
        if c["stage"] == "01a" and not c.get("rare")
    ]
    keys = {(c[name], 25) for c in rows for name in ("a", "b")}
    bpy.ops.wm.read_factory_settings(use_empty=True)
    halves, _ = prepare(root.resolve(), "01a", keys, "extend")
    ranges = {k: banks(m) for (k, _), m in halves.items()}
    ranked = []
    for c in rows:
        a, b = c["a"], c["b"]
        if not ranges[a] or not ranges[b]:
            continue
        distance = max(abs(u - v) for s in (-1, 1) for u, v in zip(ranges[a][s], ranges[b][-s]))
        if distance <= 32 and c["uses"]:
            ranked.append((int((a, b) == ("sa1-S", "tb3-W")), bool(c["observed"]), c["uses"], a, b))
    jobs = []
    for *_, a, b in sorted(ranked, reverse=True):
        left, right = pair(halves[a, 25], halves[b, 25])
        l, r = banks(left), banks(right)
        assert max(abs(u - v) for s in (-1, 1) for u, v in zip(l[s], r[-s])) < 0.001
        for view in ("wide", "walk", "trail"):
            jobs.append(["01a", a, b, view])
    print(len(ranked), "eligible", len(jobs), "views")
    (out / "valley.json").write_text(json.dumps(jobs))


if __name__ == "__main__":
    queue(*map(Path, sys.argv[1:]))


def remove_cut_props(mesh):
    """Drop whole islands of rock and foliage sliced at the shared edge."""
    import bmesh

    bm = bmesh.new()
    bm.from_mesh(mesh)
    groups = {}
    remove = set()
    for face in bm.faces:
        name = mesh.materials[face.material_index].name.split(".")[0]
        if name == "1_oas2_1":
            remove.add(face)
        if name.startswith(("1_rock", "1_reaf")):
            for v in face.verts:
                key = name, tuple(round(x, 4) for x in v.co)
                groups.setdefault(key, set()).add(face)
    todo = [f for (_, xyz), fs in groups.items() if abs(xyz[1]) < 0.001 for f in fs]
    while todo:
        f = todo.pop()
        if f in remove:
            continue
        remove.add(f)
        name = mesh.materials[f.material_index].name.split(".")[0]
        for v in f.verts:
            todo.extend(groups.pop((name, tuple(round(x, 4) for x in v.co)), ()))
    bmesh.ops.delete(bm, geom=list(remove), context="FACES")
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()


def lake(mesh):
    """Extend the original water material in one world-space UV frame."""
    plane = bpy.data.meshes.new("Lake")
    corners = [(-84, -92, -2), (84, -92, -2), (84, 92, -2), (-84, 92, -2)]
    plane.from_pydata(corners, [], [(0, 1, 2, 3)])
    uv = plane.uv_layers.new()
    color = plane.color_attributes.new(name="Color", type="FLOAT_COLOR", domain="CORNER")
    uv = plane.uv_layers.active
    for i, (x, y, _) in enumerate(corners):
        uv.data[i].uv = (x * 0.1, y * 0.1)
        color.data[i].color = (0.515, 0.905, 0.905, 1)
    plane.materials.append(next(m for m in mesh.materials if m.name.startswith("1_oas2_1")))
    plane.update()
    bpy.context.collection.objects.link(bpy.data.objects.new("Shared lake", plane))
