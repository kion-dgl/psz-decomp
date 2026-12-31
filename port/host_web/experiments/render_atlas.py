"""Batch Blender studies. All coordinates use units from local GLB exports."""

import argparse
import json
import os
import sys
import time
import math
from pathlib import Path

import bpy
import bmesh
from mathutils import Matrix, Vector

sys.path.insert(0, str(Path(__file__).resolve().parent))
from atlas import sky, STEPS


def material_shader(mat):
    """Retain imported texture x vertex color, alpha and nearest sampling."""
    tree = mat.node_tree
    bs = tree.nodes.get("Principled BSDF")
    if not bs:
        return
    for node in tree.nodes:
        if node.type == "TEX_IMAGE":
            node.interpolation = "Closest"
    base = bs.inputs["Base Color"]
    if base.links:
        tree.links.new(base.links[0].from_socket, bs.inputs["Emission Color"])
        tree.links.remove(base.links[0])
    else:
        bs.inputs["Emission Color"].default_value = base.default_value
    bs.inputs["Emission Strength"].default_value = 1
    base.default_value = (0, 0, 0, 1)
    bs.inputs["Specular IOR Level"].default_value = 0


def clip(mesh, part, method, depth=25):
    """Cut at the waypoint. Extend the last three units to meet at Y=0."""
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.delete(
        bm,
        geom=[f for f in bm.faces if sky(mesh.materials[f.material_index].name) != (part == "sky")],
        context="FACES",
    )
    if part != "sky":
        # The direct control retains the lip. The extension is per room, so the
        # opposite side can have a different surface or silhouette.
        cut = depth - 28
        if method == "fit":
            levels = [cut - 4, cut]
        else:
            levels = [0] if method == "lip" else [-6, -3]
        for y in levels:
            bmesh.ops.bisect_plane(
                bm,
                geom=[*bm.verts, *bm.edges, *bm.faces],
                plane_co=(0, y, 0),
                plane_no=(0, 1, 0),
                clear_outer=y == levels[-1],
                dist=0.00001,
            )
        if method == "fit":
            for v in bm.verts:
                if v.co.y > cut - 4:
                    f = (v.co.y - cut + 4) / 4
                    v.co.y = min(0, v.co.y - cut * f)
        elif method != "lip":
            for v in bm.verts:
                if v.co.y > -6:
                    v.co.y = min(0, 2 * (v.co.y + 3))
    bm.to_mesh(mesh)
    bm.free()
    mesh.update()


def prepare(root, stage, keys, method):
    """Cache each half, centered on the requested doorway and facing +Y."""
    sources, halves, skies = {}, {}, {}
    folder = root / "assets/stages" / stage[:2] / stage[2]
    for key, depth in sorted(set(keys)):
        short, direction = key.split("-")
        special = short.startswith("nr")
        name = ("s00a_" if special else "s" + stage + "_") + short
        path = root / "assets/stages/00/a" if special else folder
        if name not in sources:
            bpy.ops.import_scene.gltf(filepath=str(path / (name + ".glb")))
            src = bpy.context.object
            src.hide_render = True
            src.hide_set(True)
            for mat in src.data.materials:
                material_shader(mat)
            info = json.loads(
                (root / "data/stages/collision" / (name + ".collision.json")).read_text()
            )
            sources[name] = src, info["doors"]
            sky_mesh = src.data.copy()
            clip(sky_mesh, "sky", method)
            if len(sky_mesh.polygons):
                skies[short] = sky_mesh
        src, doors = sources[name]
        x, z = doors[direction]["waypoint"]
        dx, dz = STEPS["NESW".index(direction)]
        # NR6's waypoint is 24 rather than 25. Align at the chosen depth.
        shift = max(abs(x), abs(z)) - 28
        # Blender local XY = (GLB X, -GLB Z). Keep a right-handed basis.
        mesh = src.data.copy()
        mesh.transform(
            Matrix(
                (
                    (-dz, -dx, 0, dz * x - dx * z),
                    (dx, -dz, 0, shift - dx * x - dz * z),
                    (0, 0, 1, 0),
                    (0, 0, 0, 1),
                )
            )
        )
        clip(mesh, "room", method, depth)
        if method == "lake":
            from valley import remove_cut_props

            remove_cut_props(mesh)
        if method == "inlet":
            from inlet import bend

            bend(mesh, stage)
        halves[key, depth] = mesh
    return halves, skies


def setup(args):
    bpy.ops.wm.read_factory_settings(use_empty=True)
    sc = bpy.context.scene
    sc.render.engine = "CYCLES"
    sc.cycles.samples = args.samples
    sc.cycles.use_denoising = False
    sc.cycles.max_bounces = 0
    sc.cycles.transparent_max_bounces = 8
    sc.render.threads_mode = "FIXED"
    sc.render.threads = args.threads
    sc.view_settings.view_transform = "Standard"
    sc.render.resolution_x = args.width
    sc.render.resolution_y = args.width * 9 // 16
    sc.render.resolution_percentage = 100
    sc.render.image_settings.file_format = "JPEG"
    sc.render.image_settings.quality = 90
    sc.world = bpy.data.worlds.new("Neutral exterior")
    sc.world.color = (0.18, 0.25, 0.31)
    bpy.ops.object.camera_add()
    sc.camera = bpy.context.object
    sc.camera.data.clip_end = 500
    return sc


VIEWS = {
    "trail": ((1, -9, 6), (0, 2, 0.1), 25),
    "walk": ((0, -10, 3.6), (0, 5, 0.6), 30),
    "wide": ((0, -0.01, 46), (0, 0, 0), 17),
    "oblique": ((-8, -11, 10), (0, 0, 0), 22),
    "reverse": ((0, 10, 3.6), (0, -5, 0.6), 30),
    "horizon": ((0, -5, 2.4), (0, 15, 2.4), 22),
    "shared": ((0, -5, 2.4), (0, 15, 2.4), 22),
    "lower": ((0, -5, 2.4), (0, 15, 2.4), 22),
}


def render(args, stage, tasks):
    sc = setup(args)

    def params(a, b):
        if args.method != "fit":
            return 25, 25, 0
        rec = args.fits[stage, a, b]
        return *rec["depths"], rec["fit"]["lift"]

    keys = [(k, d) for a, b, _ in tasks for k, d in zip((a, b), params(a, b))]
    if any(view in ("shared", "lower") for _, _, view in tasks):
        keys.append(("tb3-W", 25))
    halves, skies = prepare(args.root, stage, keys, args.method)

    def place(name, mesh):
        obj = bpy.data.objects.new(name, mesh)
        sc.collection.objects.link(obj)
        return obj

    first = place("Approach", halves[keys[0]])
    last = place("Destination", halves[keys[1]])
    last.rotation_euler.z = math.pi
    if args.method == "lake":
        from valley import lake

        lake(first.data)
    if args.method == "inlet":
        from inlet import cover_water

        cover_water(first, stage)
    shell = place("Horizon", next(iter(skies.values()))) if skies else None
    if shell:
        shell.scale = (1.6,) * 3
    common = {}
    for a, b, view in tasks:
        out = args.out / stage / f"{a}_{b}_{args.method}_{view}.jpg"
        if out.is_file() and not args.replace:
            continue
        da, db, lift = params(a, b)
        if args.method in ("bank", "lake"):
            from valley import pair

            banks = iter(pair(halves[a, da], halves[b, db]))
        for ob, key, d, z in [(first, a, da, lift), (last, b, db, -lift)]:
            mesh = next(banks) if args.method in ("bank", "lake") else halves[key, d]
            if args.method == "fit" and z:
                mesh = mesh.copy()
                # Move only the final cut ring. The previous one is four
                # source units inwards. This keeps both room interiors fixed.
                for v in mesh.vertices:
                    if abs(v.co.y) < 0.0001:
                        v.co.z += z
                mesh.update()
            old = ob.data
            ob.data = mesh
            if old.users == 0 and old not in halves.values():
                bpy.data.meshes.remove(old)
        if shell:
            if view in ("shared", "lower"):
                if view not in common:
                    common[view] = skies["tb3"].copy()
                    # Raise the top edge above the level camera's field of view.
                    for v in common[view].vertices:
                        v.co.z += max(0, v.co.z - 10) * 1.3
                        if view == "lower" and v.co.z < 4:
                            v.co.z -= 54
                    common[view].update()
                shell.data = common[view]
            else:
                shell.data = skies.get(a.split("-")[0], next(iter(skies.values())))
        eye, target, lens = VIEWS[view]
        sc.camera.location = eye
        sc.camera.data.lens = lens
        # Section through roofs and backdrop shells that hide the top view.
        sc.camera.data.type = "ORTHO" if view == "wide" else "PERSP"
        sc.camera.data.ortho_scale = 92
        sc.camera.data.clip_start = 42 if view == "wide" else 0.1
        sc.camera.rotation_euler = (
            (Vector(target) - Vector(eye)).to_track_quat("-Z", "Y").to_euler()
        )
        out.parent.mkdir(parents=True, exist_ok=True)
        tmp = out.with_suffix(".partial.jpg")
        sc.render.filepath = str(tmp)
        bpy.ops.render.render(write_still=True)
        os.replace(tmp, out)
        if args.blend:
            args.blend.mkdir(parents=True, exist_ok=True)
            # Keep the scene and workspace so Blender opens in the correct view layer.
            sc.render.filepath = "//" + out.name
            bpy.context.preferences.filepaths.save_version = 0
            bpy.ops.wm.save_as_mainfile(
                filepath=str((args.blend / (stage + "_" + out.stem + ".blend")).resolve()),
                copy=True,
                compress=True,
            )
        print("COMPLETE", time.time(), out, flush=True)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("root", type=Path)
    p.add_argument("out", type=Path)
    p.add_argument("queue", type=Path, help="JSON list of [stage,exit,exit,view]")
    p.add_argument(
        "--method", choices=["lip", "extend", "fit", "inlet", "bank", "lake"], default="extend"
    )
    p.add_argument("--width", type=int, default=640)
    p.add_argument("--samples", type=int, default=4)
    p.add_argument("--threads", type=int, default=5)
    p.add_argument("--replace", action="store_true")
    p.add_argument("--blend", type=Path)
    p.add_argument("--measurements", type=Path)
    args = p.parse_args()
    if args.method == "fit":
        records = json.loads(args.measurements.read_text())["cases"]
        args.fits = {(c["stage"], c["a"], c["b"]): c for c in records}
    args.out = args.out.resolve()
    args.root = args.root.resolve()
    groups = {}
    for stage, a, b, view in json.loads(args.queue.read_text()):
        if args.replace or not (args.out / stage / f"{a}_{b}_{args.method}_{view}.jpg").is_file():
            groups.setdefault(stage, []).append((a, b, view))
    for stage, tasks in groups.items():
        render(args, stage, tasks)


if __name__ == "__main__":
    main()
