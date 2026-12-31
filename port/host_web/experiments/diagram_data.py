"""Publish simplified local floor outlines and only the conflicting layouts."""

import sys
import json
from pathlib import Path
import layouts


def paths(geom):
    if geom.geom_type == "Polygon":
        for ring in [geom.exterior, *geom.interiors]:
            yield [[round(x, 2), round(z, 2)] for x, z in ring.coords]
    elif hasattr(geom, "geoms"):
        for shape in geom.geoms:
            yield from paths(shape)


def main(root, out, web):
    layouts.ROOT = root
    cases = json.loads((out / "options.json").read_text())
    groups = json.loads((out / "overlap.json").read_text())["groups"]
    shapes = {}

    def store(code, r):
        if code not in shapes:
            geom, _ = layouts.floor(code, 0)
            shapes[code] = list(paths(geom.simplify(0.08, preserve_topology=True)))

    for row in cases:
        rooms = row["rooms"]
        for c, r, *_ in rooms:
            store(c, r)
        edited = rooms.copy()
        if row["remaining"]:
            swap = row["swap"]
            i = swap["room"]
            store(swap["code"], rooms[i][1])
            edited[i] = [swap["code"], *rooms[i][1:]]
            row.update(adjusted=swap["origins"], changes=swap["changes"], swap=i)
        extra = {(i, j): length for i, j, length in row["changes"]}
        pts, clashes = layouts.place(edited, extra)
        assert not clashes
        assert all(list(xz) == row["adjusted"][str(i)] for i, xz in pts.items())
        row["bridges"] = []
        for i, j, length in row["changes"]:
            d = edited[i][2].index(j)
            ax, az = layouts.floor(*edited[i][:2])[1][d]
            x, z = pts[i]
            dx, dz = layouts.STEPS[d]
            row["bridges"].append([x + ax, z + az, x + ax + dx * length, z + az + dz * length])
        row["edges"] = [
            [(j, d) for d, j in enumerate(rec[2]) if j > i] for i, rec in enumerate(rooms)
        ]
        row["before"] = [[c, r, *row["origins"][str(i)]] for i, (c, r, *_) in enumerate(rooms)]
        row["after"] = [[c, r, *pts[i]] for i, (c, r, *_) in enumerate(edited)]
        for key in ("adjusted", "origins", "remaining", "rooms"):
            del row[key]
    cases.sort(key=lambda c: ("swap" not in c, -sum(x[2] for x in c["clashes"])))
    (web / "layouts.json").write_text(
        json.dumps(dict(cases=cases, groups=groups, shapes=shapes), separators=(",", ":"))
    )
    print(len(cases), "corrected layouts checked", len(shapes), "room outlines")


if __name__ == "__main__":
    main(*map(Path, sys.argv[1:4]))
