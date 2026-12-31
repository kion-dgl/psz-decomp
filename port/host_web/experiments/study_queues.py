"""Build reproducible camera lists from the measured population."""

import json
import sys
from pathlib import Path


def queues(rows):
    pilots = {("sa1-S", "tb3-W"), ("lc1-E", "lc2-E")}
    views = ("trail", "walk", "wide")
    samples = [
        [c["stage"], c["a"], c["b"], view]
        for c in rows
        if c["observed"] or (c["a"], c["b"]) in pilots
        for view in views
    ]
    matched = {(stage[:2], a, b) for stage, a, b, _ in samples}
    samples = [
        [c["stage"], c["a"], c["b"], view]
        for c in rows
        if (c["stage"][:2], c["a"], c["b"]) in matched
        for view in views
    ]
    wet = sorted({(a, b) for stage, a, b, _ in samples if stage.startswith("02")})
    return {
        "samples": samples,
        "lower": [
            [stage, a, b, "lower"]
            for stage, a, b, view in samples
            if view == "trail" and stage.startswith("05")
        ],
        "shared": [
            [stage, a, b, "shared"]
            for stage, a, b, view in samples
            if view == "trail"
            and stage in ("01a", "01b", "02a", "02b", "03a", "03b", "04a", "05a", "05b")
        ],
        "perspectives": [
            [stage, a, b, camera]
            for stage, a, b, view in samples
            if view == "trail"
            for camera in ("reverse", "horizon")
        ],
        "ozette": [
            [stage, a, b, view] for stage in ("02a", "02b") for a, b in wet for view in views
        ],
    }


if __name__ == "__main__":
    out = Path(sys.argv[1])
    for name, rows in queues(json.loads((out / "validated.json").read_text())["cases"]).items():
        (out / f"{name}.json").write_text(json.dumps(rows))
        print(name, len(rows))
