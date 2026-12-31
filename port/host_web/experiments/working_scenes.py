"""Save local paired comparisons with one source pair per editable Blender scene."""

import json
import sys
from collections import defaultdict
from pathlib import Path
from types import SimpleNamespace

from study_queues import queues


def studies(rows):
    jobs = queues(rows)
    for stage, a, b, view in jobs["samples"]:
        if view != "trail" or (a, b) not in [("sa1-S", "tb3-W"), ("lc1-E", "lc2-E")]:
            continue
        for method in ("lip", "extend", "fit"):
            yield stage, a, b, method, view
        if stage.startswith("02"):
            yield stage, a, b, "inlet", "wide"
        if stage == "01a" and a == "sa1-S":
            for method in ("bank", "lake"):
                yield stage, a, b, method, "wide"
    for stage, a, b, view in jobs["shared"] + jobs["lower"]:
        if (a, b) == ("sa1-S", "tb3-W"):
            yield stage, a, b, "fit", view


def save(root, out):
    from render_atlas import render

    rows = json.loads((out / "combined/validated.json").read_text())["cases"]
    fits = {(c["stage"], c["a"], c["b"]): c for c in rows}
    args = SimpleNamespace(
        root=root.resolve(),
        out=(out / "proofs").resolve(),
        blend=(out / "blends").resolve(),
        threads=5,
        width=1440,
        samples=10,
        fits=fits,
        replace=True,
    )
    groups = defaultdict(list)
    for stage, a, b, method, view in studies(rows):
        groups[stage, a, b, method].append((a, b, view))
    for (stage, a, b, method), tasks in groups.items():
        args.method = method
        render(args, stage, tasks)


if __name__ == "__main__":
    save(*map(Path, sys.argv[1:]))
