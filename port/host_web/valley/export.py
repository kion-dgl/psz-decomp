"""Bake the local field collision cutaways into a web-only terrain cache."""

import base64
import json
import sys
from collections import defaultdict
from pathlib import Path

import bpy
import numpy as np
from shapely import Polygon, box, union_all

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "experiments"))
import layouts
from field_models import cutaway, triangles
from fit import read_samples

root, studies, out = [Path(p).resolve() for p in sys.argv[1:4]]
stage_id = sys.argv[4] if len(sys.argv) > 4 else "01a"
folder = root / "assets/stages" / stage_id[:2] / stage_id[2]
paths = dict(
    zip(
        [
            "01a",
            "01b",
            "02a",
            "02b",
            "03a",
            "03b",
            "04a",
            "04b",
            "05a",
            "05b",
            "06a",
            "06b",
            "07a",
            "07b",
        ],
        [
            "1_pass1",
            "1_bri2",
            "1_hasi",
            "1_hasib",
            "1_snow1",
            "1_yuka1",
            "Material__1497",
            "1_yuka2",
            "1_road1",
            "1_hasi1",
            "0_yuka00",
            "Material__30",
            "1_ayukas",
            "1_yukas",
        ],
    )
)
layouts.ROOT = root
out.mkdir(parents=True, exist_ok=True)
textures = {}
models = {}


def texture(mat):
    node = next((n for n in mat.node_tree.nodes if n.type == "TEX_IMAGE"), None)
    if not node:
        return "plain"
    image = node.image
    key = image.name.split(".")[0]
    if key not in textures:
        w, h = image.size
        linear = np.array(image.pixels[:]).reshape(h, w, 4)
        pixels = np.clip(linear[:, :, :3], 0, 1)
        srgb = np.where(
            pixels <= 0.0031308, 12.92 * pixels, 1.055 * pixels ** (1 / 2.4) - 0.055
        )
        rgba = np.concatenate([srgb, linear[:, :, 3:]], axis=2)
        textures[key] = [
            w,
            h,
            base64.b64encode(np.rint(rgba * 255).astype("uint8")).decode(),
        ]
    return key


def bake(mesh):
    batches = defaultdict(list)
    coords = mesh.uv_layers.active.data
    colors = mesh.color_attributes[0]
    for f in mesh.polygons:
        key = texture(mesh.materials[f.material_index])
        for i in f.loop_indices:
            k = mesh.loops[i].vertex_index
            x, y, _z = mesh.vertices[k].co
            # One collision plane. Preserve the source UVs and baked light.
            batches[key].extend(
                round(a, 5) for a in (x, -y, *coords[i].uv, *colors.data[k].color[:3])
            )
    return batches


def scenery(path, *, prop=False, intact=False):
    """Preserve the original vertical relief and vertex shading outside the floor."""
    bpy.ops.import_scene.gltf(filepath=str(path))
    obj = bpy.context.object
    mesh = obj.data
    attr = mesh.color_attributes[0]
    result = defaultdict(list)
    mesh.calc_loop_triangles()
    for face in mesh.loop_triangles:
        mat = mesh.materials[face.material_index]
        name = mat.name.split(".")[0]
        if not intact and stage_id != "01a":
            if name.startswith(("1_view", "1_sky", "1_sora", "1_water", "1_0moya")):
                continue
            heights = [mesh.vertices[k].co.z for k in face.vertices]
            if max(heights) < -12 or max(map(abs, heights)) < 0.07:
                continue
        elif (
            not intact
            and not prop
            and name
            not in (
                "1_step1",
                "1_step2",
                "1_oas2",
                "1_uf1",
                "1_rock1",
                "1_rock2",
                "1_reaf1",
                "1_reaf2",
                "1_reaf3",
            )
        ):
            continue
        if stage_id == "01a" and max(mesh.vertices[k].co.z for k in face.vertices) < -2:
            continue
        key = texture(mat)
        for i in face.loops:
            k = mesh.loops[i].vertex_index
            x, y, z = mesh.vertices[k].co
            color = attr.data[i if attr.domain == "CORNER" else k].color
            result[key].extend(
                round(v, 5)
                for v in (x, z, -y, *mesh.uv_layers.active.data[i].uv, *color[:3])
            )
    bpy.data.objects.remove(obj, do_unlink=True)
    return result


def chamber(path, footprint):
    """Retain the authored Arca relief. Resolve coplanar rail and wall faces
    in their own plane and close small seams around the recessed inserts."""
    raw = scenery(path, intact=True)
    panels = defaultdict(list)
    ground = []
    result = defaultdict(list)
    for key, values in raw.items():
        for face in np.array(values).reshape(-1, 3, 8):
            if abs(face[:, 1]).max() < 0.55:
                patch = Polygon(face[:, [0, 2]])
                if patch.area:
                    ground.append(patch)
            # The vertical overlaps in 06B are axis-aligned side panels.
            for axis in (0, 2):
                if np.ptp(face[:, axis]) == 0:
                    panels[axis, face[0, axis]].append((key, face))
                    break
            else:
                result[key].extend(face.ravel().tolist())
    for (axis, _), faces in panels.items():
        covered = Polygon()
        for key, face in sorted(faces, key=lambda f: "_bsak" not in f[0]):
            uv = face[:, [2 - axis, 1]]
            shape = Polygon(uv)
            if shape.area < 1e-8:
                continue
            visible = shape.difference(covered)
            covered = covered.union(shape)
            if abs(visible.area - shape.area) < 1e-8:
                result[key].extend(face.ravel().tolist())
                continue
            basis = np.column_stack((uv, np.ones(3)))
            for tri in triangles(visible):
                weights = np.linalg.solve(basis.T, np.column_stack((tri, np.ones(3))).T)
                result[key].extend((weights.T @ face).round(6).ravel().tolist())
    key = next(
        k
        for k in result
        if "_byuk01__" in k or "_eyuk01__" in k or "_yuka00__" in k or "_yuka02__" in k
    )
    for tri in triangles(footprint.difference(union_all(ground))):
        for x, z in tri:
            result[key].extend([x, -0.11, z, x / 8, z / 8, 0.29, 0.15, 0.25])
    return result


for p in sorted(folder.glob("*.glb")):
    code = p.stem
    poly, doors = layouts.floor(code, 0)
    # Some Ozette B planks end diagonally before the 28-unit cut.
    # Extend the prototype floor under the connector's three-unit texture overlap.
    if stage_id == "02b":
        for direction, (x, z) in doors.items():
            dx, dz = layouts.STEPS[direction]
            cx, cz = x - dx * 1.5, z - dz * 1.5
            w, h = (1.5, 3) if dx else (3, 1.5)
            poly = poly.union(box(cx - w, cz - h, cx + w, cz + h)).simplify(0.001)
    mesh = cutaway(code)
    shapes = list(poly.geoms) if poly.geom_type == "MultiPolygon" else [poly]
    rings = [
        list(r.coords) for part in shapes for r in [part.exterior, *part.interiors]
    ]
    collision = [round(v, 5) for t in triangles(poly) for pt in t for v in pt]
    models[code[-3:]] = {
        "wet": any(mat.name.split(".")[0] == "1_oas2_1" for mat in mesh.materials),
        "doors": doors,
        "tri": collision,
        "rings": rings,
        "mesh": bake(mesh),
        "scenery": scenery(p),
    }
    if stage_id in ("06a", "06b"):
        # The chamber model preserves consoles, recessed tiles, trim, and
        # illuminated paths that would overlap if projected onto y=0.
        models[code[-3:]]["chamber"] = chamber(p, poly)
    if stage_id == "01a" and code.endswith("_sa1"):
        water = texture(
            next(m for m in mesh.materials if m.name.startswith("1_oas2_1"))
        )
        path = texture(next(m for m in mesh.materials if m.name.startswith("1_pass1")))

    elif code.endswith("_sa1"):
        water = next(
            (texture(m) for m in mesh.materials if m.name.startswith("1_water")), None
        )
        path = next(
            (
                texture(m)
                for m in mesh.materials
                if m.name.split(".")[0] == paths[stage_id]
            ),
            None,
        )
        # Some exports use opaque Blender material IDs. Resolve the textured floor by image name.
        if stage_id in ("04a", "06b"):
            token = {"04a": "_yukas__", "06b": "_eyuk04__"}[stage_id]
            path = next((key for key in models["sa1"]["mesh"] if token in key), path)
        if not path or path == "plain":
            path = max(
                models["sa1"]["mesh"], key=lambda k: len(models["sa1"]["mesh"][k])
            )
horizon = None
sky_room = "tb3" if stage_id in ("03b", "04a") else "sa1"
bpy.ops.import_scene.gltf(filepath=str(folder / f"s{stage_id}_{sky_room}.glb"))
source = bpy.context.object.data
sky = []
attr = source.color_attributes[0]
for f in source.polygons:
    mat = source.materials[f.material_index]
    if not mat.name.startswith(("1_view", "1_sky", "1_sora")):
        continue
    horizon = texture(mat)
    for i in f.loop_indices:
        k = source.loops[i].vertex_index
        x, y, z = source.vertices[k].co
        col = attr.data[i if attr.domain == "CORNER" else k].color
        sky.extend(
            [
                x,
                z + max(0, z - 12) * 1.2,
                -y,
                *source.uv_layers.active.data[i].uv,
                *col[:3],
            ]
        )
# Keep these local to the Valley cache. Older asset sets can still be
# used to inspect the terrain without the start and exit markers.
pads = {}
if stage_id == "01a":
    for role, model in (
        ("start", "special_e/o0s_warps.glb"),
        ("exit", "special_e/o0s_warpb.glb"),
    ):
        source_path = root / "assets/objects" / model
        if source_path.is_file():
            pads[role] = scenery(source_path, prop=True)

fields = []
for stage, multi, seed, rooms in read_samples(studies):
    if stage != stage_id or multi or any(r[0][-3:] not in models for r in rooms):
        continue
    fields.append([seed, 8, [[code[-3:], rot, links] for code, rot, links, _ in rooms]])
(out / ("terrain.json" if stage_id == "01a" else stage_id + ".json")).write_text(
    json.dumps(
        {
            "stage": stage_id,
            "horizon": horizon,
            "sky": sky,
            "models": models,
            "pads": pads,
            "textures": textures,
            "fields": fields,
            "water": water,
            "path": path,
        },
        separators=(",", ":"),
    )
)
print(len(models), len(fields), len(textures), path, water)
