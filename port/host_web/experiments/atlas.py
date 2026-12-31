"""Measure all field exits in local X,Z. Compare opposing exits with reversed transverse samples."""

import json
import sys
import itertools
from pathlib import Path
from collections import Counter

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from check_field_seams import STEPS, primitives


def slices(model, anchor, d, depth):
    dx, dz = STEPS[d]
    cx, cz = anchor
    for mat, vertices in model:
        if sky(mat):
            continue
        points = [
            ((cz - z) * dx + (x - cx) * dz, y, dx * (x - cx) + dz * (z - cz) - depth)
            for x, y, z in vertices
        ]
        for i in range(0, len(points), 3):
            tri = points[i : i + 3]
            if min(p[2] for p in tri) >= 0 or max(p[2] for p in tri) < 0:
                continue
            hits = []
            for (x, y, q), (u, v, r) in zip(tri, tri[1:] + tri[:1]):
                if q < 0 <= r or r < 0 <= q:
                    f = q / (q - r)
                    hits.append((x + f * (u - x), y + f * (v - y)))
            if len(hits) == 2:
                (a, h), (b, k) = sorted(hits)
                yield a, b, h, k, mat


def sky(name):
    return name.startswith(("1_view", "1_sky", "1_sora"))


def fields(root):
    for glb in sorted((root / "assets/stages").glob("0[1-7]/[ab]/*.glb")):
        code = glb.stem
        model = list(primitives(glb, None))
        src = root / "data/stages/collision" / (code + ".collision.json")
        for key, door in json.loads(src.read_text())["doors"].items():
            yield code, key, model, door["waypoint"]


def exit_key(room, world):
    return room["code"][-3:] + "-" + "NESW"[(world - room["rot"]) % 4]


def captures(root):
    groups = {}
    src = root / "data/fixtures/field_seed_fixtures.json"
    for field in json.loads(src.read_text())["fixtures"]:
        stage = field["stage"][1:]
        for i, r in enumerate(field["rooms"]):
            for d, j in enumerate(r["links"]):
                if j <= i:
                    continue
                other = field["rooms"][j]
                if other["links"][(d + 2) % 4] != i:
                    raise ValueError(field["id"])
                pair = tuple(sorted([exit_key(r, d), exit_key(other, d + 2)]))
                groups.setdefault((stage, *pair), []).append(field["id"])
    return groups


def span(lines, x, trail):
    # Cross-section upper envelope. Ignore vertical faces and use a height
    # window for the path so beams, vegetation and ceilings aren't the floor.
    hits = []
    for a, b, h, k, mat in lines:
        if a <= x <= b and b - a > 0.0001 and abs(k - h) / (b - a) < 1.25:
            y = h + (k - h) * (x - a) / (b - a)
            if -0.4 <= y <= 0.4 if trail else -6 <= y <= 4:
                hits.append((round(y, 4), mat))
    return max(hits, default=None)


CENTER = [i / 4 for i in range(-7, 8)]
OUTER = [i for i in range(-30, 31) if abs(i) >= 5]


def profile(model, waypoint, direction, depth):
    lines = list(slices(model, waypoint, direction, depth))
    path = [span(lines, x, True) for x in CENTER]
    outer = [span(lines, x, False) for x in OUTER]
    return path, outer


def compare(first, second):
    trail, scenery = first
    other, reverse = second
    joined = [(x, y) for x, y in zip(trail, reversed(other)) if x and y]
    landscape = list(zip(scenery, reversed(reverse)))
    heights = [abs(x[0] - y[0]) for x, y in joined]
    # These are probes, not pass/fail decisions about gameplay or art.
    return {
        "missing": len(CENTER) - len(joined),
        "step": round(max(heights, default=0), 3),
        "terrain": sum(
            bool(x) != bool(y) or bool(x and y and abs(x[0] - y[0]) > 0.5) for x, y in landscape
        ),
        "materials": sum(bool(x and y and x[1] != y[1]) for x, y in landscape),
        "unknown": sum(not x and not y for x, y in landscape),
        "pathChange": sum(x[1] != y[1] for x, y in joined),
    }


def classify(values):
    if values["missing"] or values["step"] > 0.12:
        return "floor"
    if values["terrain"] >= 8 or values["unknown"] >= 26:
        return "surroundings"
    if values["pathChange"] or values["materials"] >= 8:
        return "materials"
    return "low"


def census(root):
    registry = json.loads((root / "data/config/area_registry.json").read_text())["areas"]
    names = {area["code"]: area["name"] for area in registry}
    observed = captures(root)
    cases = []
    for stage, group in itertools.groupby(fields(root), lambda row: row[0][1:4]):
        by_exit = {}
        for code, d, model, anchor in group:
            by_exit[code[-3:] + "-" + d] = [
                profile(model, anchor, "NESW".index(d), depth) for depth in (0, 3)
            ]
        for a, b in itertools.combinations_with_replacement(by_exit, 2):
            # A two-terminal edge forms an isolated two-room field.
            if a[0] in "nsg" and b[0] in "nsg":
                continue
            extend, lip = [compare(x, y) for x, y in zip(by_exit[a], by_exit[b])]
            cases.append(
                dict(
                    stage=stage,
                    a=a,
                    b=b,
                    observed=observed.pop((stage, a, b), []),
                    extend=extend,
                    lip=lip,
                    category=classify(extend),
                )
            )
    if observed:
        raise ValueError(f"Unmapped captured links: {observed}")
    return dict(names=names, cases=cases)


def queue(data, out):
    # Put captured joins first, then A and B studies with identical local
    # doorway keys. Alternate the remaining pairs across all environments.
    from random import Random

    groups = {}
    for case in data["cases"]:
        groups.setdefault(case["stage"], []).append(case)
    rows = []
    for stage, cases in groups.items():
        Random(24).shuffle(cases)
        cases.sort(key=lambda c: not c["observed"])
    for batch in range(0, max(map(len, groups.values())), 48):
        for stage, cases in groups.items():
            for c in cases[batch : batch + 48]:
                rows.append([stage, c["a"], c["b"], "trail"])
    (out / "queue.json").write_text(json.dumps(rows))
    (out / "observed.json").write_text(
        json.dumps(
            [
                [c["stage"], c["a"], c["b"], view]
                for c in data["cases"]
                if c["observed"]
                for view in ("trail", "walk", "wide")
            ]
        )
    )


if __name__ == "__main__":
    root, out = map(Path, sys.argv[1:3])
    out.mkdir(parents=True, exist_ok=True)
    data = census(root)
    (out / "cases.json").write_text(json.dumps(data, separators=(",", ":")))
    queue(data, out)
    print(len(data["cases"]), Counter(c["category"] for c in data["cases"]))
