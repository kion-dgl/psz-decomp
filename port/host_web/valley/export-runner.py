"""Prepare the local rig and sample clips for the web corridor controller."""

from pathlib import Path
import json
import re
import shutil
import sys

root = Path(sys.argv[1])
out = Path(sys.argv[2])
out.mkdir(parents=True, exist_ok=True)
for item in json.loads((root / "data/config/player_catalog.json").read_text())[
    "classes"
]:
    shutil.copyfile(
        root / item["default_model"].removeprefix("res://"),
        out / f"runner-{item['id']}.glb",
    )


def export_clips(group):
    clips = {}
    for clip in (
        (root / f"data/animations/player/city_{group}.tres")
        .read_text()
        .split("[sub_resource")[1:]
    ):
        name = re.search('resource_name = "(.*?)"', clip)[1]
        if name not in ("wait", "run"):
            continue
        tracks = []
        for line in clip.splitlines():
            if "/type = " in line:
                kind = line.split('"')[1]
            if "/path = " in line:
                node = line.split(":")[1].split('"')[0]
            if "/keys = " in line and kind in ("position_3d", "rotation_3d"):
                values = list(
                    map(float, line.split("(", 1)[1].split(")")[0].split(","))
                )
                n = 6 if kind == "rotation_3d" else 5
                tracks.append(
                    [
                        node,
                        kind,
                        values[::n],
                        [v for i, v in enumerate(values) if i % n >= 2],
                    ]
                )
        clips[name] = tracks
    (out / f"runner-{group}.json").write_text(json.dumps(clips, separators=(",", ":")))


for group in ("m", "w", "sm", "sw"):
    export_clips(group)

# Standard enemies spawned by Arca's wave manager.
for enemy in json.loads((root / "data/config/enemy_db.json").read_text())["enemies"]:
    if enemy["zone"] == "06" and not enemy["is_boss"]:
        shutil.copyfile(root / enemy["model_path"].removeprefix("res://"),
                        out / f"enemy-{enemy['enemy_id']}.glb")
