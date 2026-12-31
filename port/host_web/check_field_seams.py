"""Measure Stage 01a joins using local GLB, collision and field fixture exports.

Run with the path to a psz-godot-port checkout. No assets are copied or served.
Coordinates are X,Z in exported model units. The measured section is the
passage material at the outer collision edge, not the full terrain silhouette.
"""
import argparse
import json
import math
import struct
from pathlib import Path

STEPS = [(0, -1), (1, 0), (0, 1), (-1, 0)]


def rotate(x, z, turns):
    for _ in range(turns % 4):
        x, z = -z, x
    return x, z


def primitives(path, materials=("1_pass1", "1_view1")):
    # These exports contain a single mesh in local coordinates.
    raw = path.read_bytes()
    size, kind = struct.unpack_from("<I4s", raw, 12)
    if kind != b"JSON" or raw[24+size:28+size] != b"BIN\0":
        raise ValueError(f"Expected embedded GLB data in {path}")
    doc = json.loads(raw[20:20+size])
    buf = memoryview(raw)[28+size:]

    def values(index):
        accessor = doc["accessors"][index]
        view = doc["bufferViews"][accessor["bufferView"]]
        fmt = {5126: "<fff", 5121: "<B", 5123: "<H", 5125: "<I"}[accessor["componentType"]]
        start = view.get("byteOffset", 0) + accessor.get("byteOffset", 0)
        stride = view.get("byteStride", struct.calcsize(fmt))
        return [struct.unpack_from(fmt, buf, start + i*stride) for i in range(accessor["count"])]

    for p in doc["meshes"][0]["primitives"]:
        name = doc["materials"][p["material"]]["name"]
        if materials is not None and name not in materials:
            continue
        points = values(p["attributes"]["POSITION"])
        indices = [i for i, in values(p["indices"])]
        yield name, [points[i] for i in indices]


def section(triangles, x, z, dx, dz):
    # Slice triangles by the door plane. Ignore remote passages on this plane.
    hits = []
    for i in range(0, len(triangles), 3):
        tri = triangles[i:i+3]
        for (a, b, c), (u, v, w) in zip(tri, tri[1:] + tri[:1]):
            q = (a-x)*dx + (c-z)*dz
            r = (u-x)*dx + (w-z)*dz
            if q <= 0 < r or r <= 0 < q:
                t = q/(q-r)
                lateral = (a+t*(u-a)-x)*dz - (c+t*(w-c)-z)*dx
                if abs(lateral) < 5:
                    hits.append((lateral, b+t*(v-b)))
    if not hits:
        raise ValueError(f"No passage at {x}, {z}")
    return min(hits)[0], max(hits)[0], max(abs(y) for _, y in hits)


def measure(root):
    doors, shells = {}, set()
    for path in sorted((root/"assets/stages/01/a").glob("s01a_*.glb")):
        collision = root/"data/stages/collision"/(path.stem+".collision.json")
        data = json.loads(collision.read_text())
        for material, triangles in primitives(path):
            if material == "1_view1":
                shells.add(tuple(triangles))
                continue
            for key, door in data["doors"].items():
                i = "NESW".index(key)
                dx, dz = STEPS[i]
                # Stage 01a waypoints lie three units inside the collision lip.
                x, z = door["waypoint"]
                x, z = x+3*dx, z+3*dz
                doors[path.stem, i] = (x, z, *section(triangles, x, z, dx, dz))
    if not doors:
        raise ValueError("No Stage 01a passage meshes found")
    print(f"{len(doors)} doors, {len(shells)} distinct ordered view triangle streams")
    return doors


def check(rooms, doors):
    def edge(room, direction):
        turns = room["rot"]
        x, z, left, right, height = doors[room["code"], (direction-turns) % 4]
        return *rotate(x, z, turns), left, right, height

    positions = {0: (0, 0)}
    pending = [0]
    while pending:
        i = pending.pop()
        room = rooms[i]
        for direction, j in enumerate(room["links"]):
            if j < 0:
                continue
            other = rooms[j]
            if other["links"][(direction+2) % 4] != i:
                raise ValueError(f"Broken reverse link {i} to {j}")
            x, z, left, right, h = edge(room, direction)
            u, v, lo, hi, k = edge(other, direction+2)
            # Match the world-space centers of the two collision lips.
            target = positions[i][0]+x-u, positions[i][1]+z-v
            if j not in positions:
                positions[j] = target
                pending.append(j)
            elif math.dist(target, positions[j]) > .01:
                raise ValueError(f"Cycle cannot close at {j}")
            if i < j:
                dx, dz = STEPS[direction]
                miss = math.hypot(x-u-56*dx, z-v-56*dz)
                gap = max(abs(left+hi), abs(right+lo))
                yield i, j, miss, gap, max(h, k)
    if len(positions) != len(rooms):
        raise ValueError("Disconnected field")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path)
    args = parser.parse_args()
    doors = measure(args.root)
    fixtures = args.root/"data/fixtures/field_seed_fixtures.json"
    joins = []
    for field in json.loads(fixtures.read_text())["fixtures"]:
        if field["stage"] != "s01a":
            continue
        rooms = field["rooms"]
        for i, j, miss, gap, height in check(rooms, doors):
            joins.append((miss, gap, height))
            if gap > .02:
                print(field["id"], rooms[i]["code"], rooms[j]["code"], f"edge error {gap:.4f}")
    print(f"Fixed grid misses >0.1: {sum(m > .1 for m,g,h in joins)}/{len(joins)}")
    print(f"Aligned edge errors <=0.02: {sum(g <= .02 for m,g,h in joins)}/{len(joins)}")
    print(f"Max passage height above/below zero: {max(h for m,g,h in joins):.4f}")


if __name__ == "__main__":
    main()
