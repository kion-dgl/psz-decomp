"""Publish only metadata and a render inventory to the local web build."""

import argparse
import json
import shutil
import time
from pathlib import Path


def inventory(web):
    files = sorted(
        str(p.relative_to(web))[:-4]
        for p in web.glob("0[1-7][ab]/*.jpg")
        if not p.name.endswith(".partial.jpg")
    )
    import os

    tmp = web / f"inventory-{os.getpid()}.tmp"
    tmp.write_text(json.dumps(files, separators=(",", ":")))
    tmp.replace(web / "inventory.json")
    return len(files)


def main():
    p = argparse.ArgumentParser()
    p.add_argument("results", type=Path)
    p.add_argument("web", type=Path)
    p.add_argument("--watch", type=int, default=0, help="Update inventory for this many seconds")
    args = p.parse_args()
    args.web.mkdir(exist_ok=True, parents=True)
    shutil.copyfile(Path(__file__).with_name("atlas.html"), args.web / "index.html")
    shutil.copyfile(Path(__file__).with_name("compare.html"), args.web / "compare.html")
    shutil.copyfile(Path(__file__).with_name("results.html"), args.web / "results.html")
    shutil.copyfile(Path(__file__).with_name("neighbors.html"), args.web / "neighbors.html")
    if (args.web / "layouts.json").exists():
        shutil.copyfile(Path(__file__).with_name("layouts.html"), args.web / "layouts.html")
    if (args.web / "fields/fields.json").exists():
        shutil.copyfile(Path(__file__).with_name("fields.html"), args.web / "fields.html")
    folder = args.results / "combined"
    if not (folder / "validated.json").exists():
        folder = args.results
    src = folder / "validated.json"
    shutil.copyfile(src, args.web / "cases.json")
    end = time.monotonic() + args.watch
    while True:
        size = inventory(args.web)
        if time.monotonic() >= end:
            print(size, "renders")
            break
        time.sleep(20)


if __name__ == "__main__":
    main()
