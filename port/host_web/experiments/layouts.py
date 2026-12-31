"""Place whole fields by doorway anchors and test unintended floor overlaps.

Assumes one common floor level. Camera, water and gap faces are excluded.
Extra distance is a straight six-unit-wide floor at every joined doorway.
"""

from pathlib import Path
import sys
import json
from functools import lru_cache
from collections import Counter
from shapely.geometry import Polygon, box
from shapely.ops import unary_union
from shapely.affinity import translate, rotate
from fit import read_samples, SPECIAL
from atlas import STEPS
from check_field_seams import rotate as turn

ROOT = None


@lru_cache(maxsize=None)
def floor(code, rot):
    if code[-3:] in SPECIAL:
        code = "s00a_" + code[-3:]
    data = json.loads((ROOT / "data/stages/collision" / (code + ".collision.json")).read_text())
    vertices = data["vertices"]
    tris = [Polygon([vertices[i] for i in t[:3]]) for t in data["triangles"] if t[3] in (0, 257)]
    poly = unary_union(tris).intersection(box(-28, -28, 28, 28))
    anchors = {}
    for local, door in data["doors"].items():
        x, z = door["waypoint"]
        d = "NESW".index(local)
        if d % 2:
            x = STEPS[d][0] * 28
        else:
            z = STEPS[d][1] * 28
        anchors[(d + rot) % 4] = turn(x, z, rot)
    return rotate(poly, 90 * rot, origin=(0, 0)), anchors


@lru_cache(maxsize=200000)
def conflict(ka, kb, x, z):
    a = shapes[ka]
    b = shapes[kb]
    if abs(x) >= 56 or abs(z) >= 56:
        return 0
    return a.intersection(translate(b, x, z)).area


shapes = {}


def place(rooms, spacing):
    # Topology remains unchanged. The first room is the world origin.
    nodes = []
    for code, r, adj, _ in rooms:
        geom, exits = floor(code, r)
        key = (code, r)
        shapes[key] = geom
        nodes.append((key, exits))
    pts = {0: (0, 0)}
    stack = [0]
    bridges = []
    while stack:
        i = stack.pop()
        for d, j in enumerate(rooms[i][2]):
            if j < 0:
                continue
            assert rooms[j][2][(d + 2) % 4] == i
            ax, az = nodes[i][1][d]
            bx, bz = nodes[j][1][(d + 2) % 4]
            dx, dz = STEPS[d]
            sx, sz = pts[i][0] + ax, pts[i][1] + az
            extra = spacing.get((min(i, j), max(i, j)), 0) if isinstance(spacing, dict) else spacing
            p = (sx - bx + extra * dx, sz - bz + extra * dz)
            if j in pts:
                if max(abs(v - w) for v, w in zip(pts[j], p)) > 0.001:
                    raise ValueError("Non-closing cycle")
                continue
            pts[j] = p
            stack.append(j)
            if extra:
                k = ("link", extra, d % 2)
                if k not in shapes:
                    a, b = (extra / 2, 3) if d % 2 else (3, extra / 2)
                    shapes[k] = box(-a, -b, a, b)
                bridges.append((k, (sx + dx * extra / 2, sz + dz * extra / 2)))
    assert len(pts) == len(rooms)
    parts = [(n[0], pts[i]) for i, n in enumerate(nodes)] + bridges
    clashes = []
    for j, (kb, (x, z)) in enumerate(parts):
        for i, (ka, (u, v)) in enumerate(parts[:j]):
            if abs(x - u) >= 56 or abs(z - v) >= 56:
                continue
            area = conflict(ka, kb, round(x - u, 5), round(z - v, 5))
            if area > 0.05:
                clashes.append((i, j, round(area, 3)))
    return pts, clashes


def main(root, out):
    global ROOT
    ROOT = root
    totals = Counter()
    by_stage = {}
    examples = {}
    for stage, multi, seed, rooms in read_samples(out):
        totals["fields"] += 1
        group = by_stage.setdefault(stage, Counter())
        group["fields"] += 1
        for extra in (0, 6, 12, 18):
            pts, clashes = place(rooms, extra)
            if not clashes:
                continue
            group[extra] += 1
            totals[extra] += 1
            if extra == 0:
                cases = examples.setdefault(stage, [])
                cases.append(
                    dict(seed=seed, multi=multi, rooms=rooms, origins=pts, clashes=clashes)
                )
                cases.sort(key=lambda x: -sum(row[2] for row in x["clashes"]))
                del cases[3:]
    print("FIELDS", totals)
    print("BY STAGE", by_stage)
    (out / "overlap.json").write_text(
        json.dumps(dict(totals=totals, groups=by_stage, examples=examples))
    )


if __name__ == "__main__":
    main(*map(Path, sys.argv[1:3]))
