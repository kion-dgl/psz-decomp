"""Test independent cut depths before considering changes to generation."""

import json
import sys
from collections import Counter
from pathlib import Path

from atlas import fields, primitives, profile, classify, compare

# GLB units from the center of each room. Same 28-unit half span throughout.
DEPTHS = (25, 26, 27, 24, 28)
SPECIAL = ("nr1", "nr3", "nr4", "nr5", "nr6")


def cost(m):
    # Lexicographic: no missing deck, then suppress large height steps, then
    # minimize visible terrain breaks. Preserve 25 on ties.
    return (
        m["missing"],
        max(0, m["step"] - 0.12),
        4 * m["terrain"]
        + m["unknown"]
        + m["materials"] * 0.25
        + 2 * m["pathChange"]
        + 25 * m["step"],
    )


def adjusted(p, q):
    # Translate vertically at the seam, tapering back to zero over 4 units.
    # Use minimax error for a shared offset across all covered deck samples.
    diffs = [b[0] - a[0] for a, b in zip(p[0], reversed(q[0])) if a and b]
    shift = 0
    if diffs:
        shift = round(max(-0.15, min(0.15, (min(diffs) + max(diffs)) / 4)), 4)
    if abs(shift) < 0.01:
        shift = 0

    def move(profile, delta):
        return [[(a[0] + delta, a[1]) if a else None for a in row] for row in profile]

    m = compare(move(p, shift), move(q, -shift))
    m["lift"] = shift
    return m


def best(a, b):
    tests = ((adjusted(p, q), x, y) for x, p in a.items() for y, q in b.items())
    return min(tests, key=lambda item: cost(item[0]))


def load_profiles(root):
    def depths(m, anchor, k):
        d = "NESW".index(k)
        return {value: profile(m, anchor, d, value - max(map(abs, anchor))) for value in DEPTHS}

    result = {}
    for code, k, model, anchor in fields(root):
        result.setdefault(code[1:4], {})[code[-3:] + "-" + k] = depths(model, anchor, k)
    rare = {}
    for short in SPECIAL:
        code = "s00a_" + short
        glb = root / "assets/stages/00/a" / (code + ".glb")
        coll = root / "data/stages/collision" / (code + ".collision.json")
        anchor = json.loads(coll.read_text())["doors"]["S"]["waypoint"]
        rare[short + "-S"] = depths(list(primitives(glb, None)), anchor, "S")
    for group in result.values():
        group.update(rare)
    return result


def links(rooms):
    for i, (code, turn, adj, special) in enumerate(rooms):
        for d, j in enumerate(adj):
            if j <= i:
                continue
            other, rot, back, _ = rooms[j]
            assert back[(d + 2) % 4] == i
            a = code[-3:] + "-" + "NESW"[(d - turn) % 4]
            b = other[-3:] + "-" + "NESW"[(d + 2 - rot) % 4]
            yield i, j, a, b


def read_samples(out):
    with (out / "fields.jsonl").open() as file:
        for row in file:
            yield json.loads(row)


def fit(root, out):
    data = json.loads((out / "cases.json").read_text())
    profiles = load_profiles(root)
    counts = Counter()
    for stage, multi, seed, rooms in read_samples(out):
        for i, j, a, b in links(rooms):
            counts[stage, *sorted((a, b))] += 1
    rows = data["cases"]
    known = {(c["stage"], c["a"], c["b"]) for c in rows}
    for stage, a, b in sorted(counts.keys() - known):
        assert a[:3] in SPECIAL or b[:3] in SPECIAL
        p, q = profiles[stage][a], profiles[stage][b]
        m = compare(p[25], q[25])
        rows.append(
            dict(
                stage=stage,
                a=a,
                b=b,
                observed=[],
                rare=True,
                extend=m,
                lip=compare(p[28], q[28]),
                category=classify(m),
            )
        )
    calls = []
    for c in rows:
        s, a, b = c["stage"], c["a"], c["b"]
        p, q = profiles[s][a], profiles[s][b]
        m, x, y = best(p, q)
        c.update(fit=m, depths=[x, y], uses=counts[s, a, b])
        if c.get("rare"):
            calls.append([s, a, b, "trail"])
    (out / "measured.json").write_text(json.dumps(data, separators=(",", ":")))
    (out / "adaptive.json").write_text(
        json.dumps(
            [
                [c["stage"], c["a"], c["b"], "trail"]
                for c in rows
                if c["fit"]["lift"] or c["depths"] != [25, 25]
            ]
        )
    )
    (out / "rare.json").write_text(json.dumps(calls))
    for method in ["extend", "lip", "fit"]:
        print(method, Counter(classify(c[method]) for c in rows))
        print("weighted", Counter(classify(c[method]) for c in rows for _ in range(c["uses"])))
    print("Generated instances:", sum(counts.values()), "distinct:", len(counts))
    print(
        "Floor outliers",
        [
            (c["stage"], c["a"], c["b"], c["fit"]["step"])
            for c in rows
            if classify(c["fit"]) == "floor"
        ][:10],
    )


if __name__ == "__main__":
    fit(*map(Path, sys.argv[1:3]))
