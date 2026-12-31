"""Estimate exposed world pixels in the two level-camera passes."""

from pathlib import Path
from collections import defaultdict
import json
import sys

import numpy as np
from PIL import Image


def exposure(path):
    with Image.open(path) as frame:
        rgb = np.asarray(frame, dtype=np.int16)
    # Neutral exterior in Standard view, with a small JPEG tolerance.
    mask = np.max(np.abs(rgb - [118, 137, 151]), axis=2) <= 3
    # Require a small contiguous region to reduce false hits on textures.
    interior = mask[1:-1, 1:-1] & mask[2:, 1:-1] & mask[:-2, 1:-1]
    interior &= mask[1:-1, :-2] & mask[1:-1, 2:]
    return round(100 * interior.mean(), 3)


def check(web):
    groups = defaultdict(list)
    results = {}
    for shared in sorted(web.glob("0[1-7][ab]/*_fit_shared.jpg")):
        stem = shared.name.removesuffix("_fit_shared.jpg")
        before = shared.with_name(stem + "_fit_horizon.jpg")
        pair = [exposure(before), exposure(shared)]
        lower = shared.with_name(stem + "_fit_lower.jpg")
        if lower.exists():
            pair.append(exposure(lower))
        groups[shared.parent.name].append(pair)
        results[shared.parent.name + "/" + stem] = pair
    for stage, values in groups.items():
        print(
            stage,
            len(values),
            "above 1%",
            (np.array(values) > 1).sum(axis=0),
            "max",
            np.max(values, axis=0),
        )
    (web / "sky.json").write_text(json.dumps(results))


if __name__ == "__main__":
    check(Path(sys.argv[1]))
