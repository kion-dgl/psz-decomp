"""Audit completed local Blender studies. Run with bpy and Pillow installed."""

import json
import sys
from pathlib import Path

from study_queues import queues
from working_scenes import studies


def audit(root, web):
    from PIL import Image
    from collections import Counter

    rows = json.loads((web / "cases.json").read_text())["cases"]
    folder = root / "combined" if (root / "combined/validated.json").exists() else root
    assert rows == json.loads((folder / "validated.json").read_text())["cases"]
    jobs = queues(rows)
    inventory = json.loads((web / "inventory.json").read_text())
    assert len(inventory) == len(set(inventory))
    expected = set()
    for method in ["lip", "extend", "fit", "inlet"]:
        tasks = (
            jobs["ozette"]
            if method == "inlet"
            else jobs["samples"] + [(c["stage"], c["a"], c["b"], "trail") for c in rows]
        )
        for stage, a, b, view in tasks:
            expected.add(f"{stage}/{a}_{b}_{method}_{view}")
    for stage, a, b, view in jobs["perspectives"] + jobs["shared"] + jobs["lower"]:
        expected.add(f"{stage}/{a}_{b}_fit_{view}")
    if (folder / "valley.json").exists():
        for stage, a, b, view in json.loads((folder / "valley.json").read_text()):
            for method in ("extend", "bank", "lake"):
                expected.add(f"{stage}/{a}_{b}_{method}_{view}")
    missing = expected.difference(inventory)
    assert not missing, (len(missing), sorted(missing)[:5])
    fields = json.loads((web / "fields/fields.json").read_text())
    files = [web / (stem + ".jpg") for stem in inventory]
    files.extend(web / "fields" / (f["name"] + ".png") for f in fields)
    examples = []
    if (web / "report.html").exists():
        cases = json.loads((root / "holdout/residual.json").read_text())
        examples = [
            f"{r['stage']}-{r['seed']}-{label}" for r in cases for label in ("Original", "Revised")
        ]
        files.extend(web / "fields" / (name + ".png") for name in examples)
    flat = []
    for path in files:
        with Image.open(path) as im:
            assert im.width and im.height
            if max(hi - lo for lo, hi in im.getextrema()[:3]) < 15:
                flat.append(path)
    print(len(files), "decoded images, low contrast:", len(flat), flat[:5], flush=True)
    assert not flat
    for method in ("lip", "extend", "fit"):
        flags = Counter()
        for c in rows:
            result = c[method]["check"]
            if result["missing"] or result["step"] > 0.12:
                flags.update(pairs=1, links=c["uses"])
        print(method, flags, flush=True)

    import bpy

    scenes = [root / "fields" / (f["name"] + ".blend") for f in fields]
    scenes.extend(
        root / "blends" / f"{stage}_{a}_{b}_{method}_{view}.blend"
        for stage, a, b, method, view in studies(rows)
    )
    scenes.extend(root / "fields" / (name + ".blend") for name in examples)
    for scene in scenes:
        bpy.ops.wm.open_mainfile(filepath=str(scene.resolve()), use_scripts=False)
        sc = bpy.context.scene
        assert sc.camera and any(o.type == "MESH" for o in sc.objects), scene
        assert all(i.packed_file for i in bpy.data.images if i.source == "FILE"), scene
    print(len(scenes), "editable scenes opened", flush=True)


if __name__ == "__main__":
    audit(*map(Path, sys.argv[1:]))
