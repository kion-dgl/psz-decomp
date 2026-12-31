"""Ozette: try a shared water level and a curved inlet under the existing deck."""

import math
import bmesh


def bend(mesh, stage):
    if stage not in ("02a", "02b"):
        raise ValueError("Inlet study is specific to stage 02")
    bm = bmesh.new()
    bm.from_mesh(mesh)

    def mat(face):
        return mesh.materials[face.material_index].name.split(".")[0]

    water = [v.co.z for f in bm.faces if mat(f) in ("1_water", "1_water2") for v in f.verts]
    level = min(water)
    target = -3.15 if stage == "02a" else -0.9
    # Retain the deck, poles and near-level gameplay terrain. Subdivide the
    # low shoreline so a curved waterline doesn't stretch a whole island.
    for y in (-10, -8, -6, -5, -4, -3, -2, -1):
        bmesh.ops.bisect_plane(
            bm,
            geom=[*bm.verts, *bm.edges, *bm.faces],
            plane_co=(0, y, 0),
            plane_no=(0, 1, 0),
            dist=0.00001,
        )
    for x in range(-48, 49, 3):
        faces = [
            f
            for f in bm.faces
            if any(v.co.y > -11 for v in f.verts)
            and mat(f) in ("1_ground", "1_wall", "1_wall2", "1_bush", "1_etc2")
        ]
        geom = set(faces)
        for f in faces:
            geom.update(f.edges)
            geom.update(f.verts)
        bmesh.ops.bisect_plane(
            bm, geom=list(geom), plane_co=(x, 0, 0), plane_no=(1, 0, 0), dist=0.00001
        )
    for v in bm.verts:
        tags = {mat(f) for f in v.link_faces}
        if not tags:
            continue
        x, y, z = v.co
        if tags.intersection(("1_water", "1_water2", "1_red")):
            v.co.z += target - level
        elif y > -10 and tags.intersection(("1_ground", "1_wall", "1_wall2", "1_bush", "1_etc2")):
            start = 4.5 + 1.4 * math.sin(0.26 * x) + 0.9 * math.cos(0.54 * x)
            t = max(0, min(1, (start + y + 1.65) / 2.6))
            t = t * t * (3 - 2 * t)
            if stage == "02a" and "1_ground" in tags and z > -0.5 and abs(x) < 5:
                continue
            v.co.z -= (2.45 if stage == "02a" else 1.85) * t
    bmesh.ops.delete(
        bm, geom=[f for f in bm.faces if mat(f) in ("1_water", "1_water2")], context="FACES"
    )
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()


def cover_water(first, stage):
    """Replace mismatched water rectangles with a shared, opaque diagnostic sheet."""
    import bpy

    plane = bpy.data.meshes.new("Inlet surface")
    z = -3.15 if stage == "02a" else -0.9
    verts = [(-80, -90, z), (80, -90, z), (80, 90, z), (-80, 90, z)]
    plane.from_pydata(verts, [], [(0, 1, 2, 3)])
    uv = plane.uv_layers.new()
    for i, (x, y, _) in enumerate(verts):
        uv.data[i].uv = (x * 0.155, y * 0.155)
    mat = next(m for m in first.data.materials if m.name.startswith("1_water")).copy()
    bs = mat.node_tree.nodes.get("Principled BSDF")
    alpha = bs.inputs["Alpha"]
    for link in list(alpha.links):
        mat.node_tree.links.remove(link)
    alpha.default_value = 1.0
    col = plane.color_attributes.new(
        name=first.data.color_attributes[0].name, type="FLOAT_COLOR", domain="POINT"
    )
    for c in col.data:
        c.color = (0.72, 0.78, 0.76, 1)
    plane.materials.append(mat)
    plane.update()
    bpy.context.collection.objects.link(bpy.data.objects.new("Continuous wetland", plane))
