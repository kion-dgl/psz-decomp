"""Screen A/B collision exports for Arca's straight, centered connector."""
import json
from pathlib import Path
import sys

from shapely.geometry import Polygon, box
from shapely.ops import unary_union


def measure(path):
    data = json.loads(path.read_text())
    vertices = data["vertices"]
    ground = unary_union([Polygon([vertices[i] for i in tri[:3]])
                          for tri in data["triangles"] if tri[3] in (0, 257)])
    for direction, door in data["doors"].items():
        x, z = door["waypoint"]
        offset = x if direction in "NS" else z
        # A six-unit strip from the spawn line to the normal exit trigger.
        strip = {"N": (-3, -25, 3, -22), "S": (-3, 22, 3, 25),
                 "E": (22, -3, 25, 3), "W": (-25, -3, -22, 3)}[direction]
        yield abs(offset) < 0.001 and box(*strip).difference(ground).area < 0.01


def main(folder):
    print("half  ready exits  all exits ready per room")
    for area in range(1, 8):
        for half in "ab":
            code = f"s{area:02d}{half}"
            files = sorted(folder.glob(code + "_*.collision.json"))
            if not files:
                raise ValueError(f"No collision files for {code}")
            rooms = [list(measure(p)) for p in files if "_sa1." not in p.name]
            print(code, f"{sum(map(sum,rooms))}/{sum(map(len,rooms))}",
                  f"{sum(bool(r) and all(r) for r in rooms)}/{len(rooms)}")


if __name__ == "__main__":
    main(Path(sys.argv[1]))
