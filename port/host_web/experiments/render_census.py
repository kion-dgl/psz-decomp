"""Resumable background render queue. Run with the Python that provides bpy."""

import argparse
import json
import subprocess
import sys
import time
from pathlib import Path
from collections import defaultdict


def main():
    p = argparse.ArgumentParser()
    p.add_argument("root", type=Path)
    p.add_argument("results", type=Path)
    p.add_argument("web", type=Path)
    p.add_argument("--method", choices=["fit", "extend", "lip"], required=True)
    p.add_argument("--width", type=int, default=640)
    p.add_argument("--samples", type=int, default=4)
    p.add_argument("--threads", type=int, default=3)
    p.add_argument("--batch", type=int, default=48, help="Rows per half per round")
    p.add_argument("--view", default="trail")
    p.add_argument("--limit", type=int, help="Maximum number of renders")
    args = p.parse_args()
    if args.batch < 1:
        p.error("batch must be positive")
    groups = defaultdict(list)
    path = args.results / "validated.json"
    for c in json.loads(path.read_text())["cases"]:
        target = args.web / c["stage"] / f"{c['a']}_{c['b']}_{args.method}_{args.view}.jpg"
        if not target.exists():
            groups[c["stage"]].append(c)
    for g in groups.values():
        g.sort(key=lambda c: (not c["observed"], c["category"] != "floor", -c["uses"]))
    logdir = args.results / "jobs"
    logdir.mkdir(exist_ok=True)
    started = time.monotonic()
    total = 0
    for offset in range(0, max(map(len, groups.values()), default=0), args.batch):
        rows = [
            [s, c["a"], c["b"], args.view]
            for s, g in groups.items()
            for c in g[offset : offset + args.batch]
        ]
        if args.limit is not None:
            rows = rows[: max(0, args.limit - total)]
        if not rows:
            break
        prefix = logdir / f"{args.method}-{args.view}-{offset:04}"
        job = prefix.with_suffix(".json")
        job.write_text(json.dumps(rows))
        cmd = [
            sys.executable,
            str(Path(__file__).with_name("render_atlas.py")),
            str(args.root),
            str(args.web),
            str(job),
            "--method",
            args.method,
            "--measurements",
            str(path),
            "--samples",
            str(args.samples),
            "--threads",
            str(args.threads),
            "--width",
            str(args.width),
        ]
        print(time.strftime("%H:%M:%S"), job, len(rows), flush=True)
        with prefix.with_suffix(".log").open("w") as log:
            subprocess.run(cmd, check=True, stdout=log, stderr=log)
        total += len(rows)
        print("Done", total, "in", int(time.monotonic() - started), "s", flush=True)


if __name__ == "__main__":
    main()
