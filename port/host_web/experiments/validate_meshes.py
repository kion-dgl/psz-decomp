"""Blender cross-check on the processed meshes at fresh lateral probe locations.

Usage: python validate_meshes.py GODOT_PORT RESULTS
No source field records or gameplay collision are changed.
"""

from pathlib import Path
from collections import Counter
import sys
import json
import bpy

sys.path.insert(0, str(Path(__file__).resolve().parent))
from render_atlas import prepare
from atlas import span, slices

# Use half-offset samples at a much finer pitch than the optimizer did.
TEST_X = [(n + 0.5) / 20 for n in range(-35, 35)]


def edge(mesh):
    mesh.calc_loop_triangles()
    points = [(v.co.x, v.co.z, v.co.y) for v in mesh.vertices]
    triangles = []
    for tri in mesh.loop_triangles:
        pts = [points[i] for i in tri.vertices]
        if (
            max(v[2] for v in pts) < -0.025
            or min(v[0] for v in pts) > 2
            or max(v[0] for v in pts) < -2
        ):
            continue
        triangles.extend(pts)
    # 0.02 units either side of the cut, separate from the depth search.
    parts = list(slices([("surface", triangles)], (0, 0), 2, -0.02))
    return [span(parts, x, True) for x in TEST_X]


def inspect(a, b, lift):
    err = [abs(p[0] - q[0] + 2 * lift) for p, q in zip(a, reversed(b)) if p and q]
    return dict(missing=len(TEST_X) - len(err), step=round(max(err, default=0), 4))


def main(root, out):
    data = json.loads((out / "measured.json").read_text())
    for stage in sorted(set(c["stage"] for c in data["cases"])):
        group = [c for c in data["cases"] if c["stage"] == stage]
        for method in ("extend", "lip", "fit"):
            bpy.ops.wm.read_factory_settings(use_empty=True)

            def keys(c):
                depths = c["depths"] if method == "fit" else (25, 25)
                return list(zip([c["a"], c["b"]], depths))

            meshes, _ = prepare(root, stage, [key for c in group for key in keys(c)], method)
            profiles = {key: edge(mesh) for key, mesh in meshes.items()}
            for c in group:
                a, b = keys(c)
                lift = c["fit"]["lift"] if method == "fit" else 0
                c[method]["check"] = inspect(profiles[a], profiles[b], lift)
        print("CHECKED", stage, flush=True)
    for m in ["lip", "extend", "fit"]:

        def issue(c):
            test = c[m]["check"]
            return "gap" if test["missing"] else ("step" if test["step"] > 0.12 else "clear")

        print(
            "VALIDATION",
            m,
            Counter(issue(c) for c in data["cases"]),
            Counter(issue(c) for c in data["cases"] for _ in range(c["uses"])),
        )
    (out / "validated.json").write_text(json.dumps(data, separators=(",", ":")))


if __name__ == "__main__":
    main(*[Path(p).resolve() for p in sys.argv[1:]])
