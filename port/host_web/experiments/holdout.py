"""Check whether exit pairs alone identify floor conflicts in a fresh seed range."""

from collections import Counter
import json
from pathlib import Path
import sys

from fit import links, read_samples


def analyze(root):
    cases = json.loads((root / "validated.json").read_text())["cases"]
    known = {(c["stage"], c["a"], c["b"]) for c in cases}
    initial = set()
    for sample in [root, root / "holdout"]:
        rows = json.loads((sample / "options.json").read_text())
        conflicts = {(r["stage"], r["multi"], r["seed"]) for r in rows}
        counts = Counter()
        clear = set()
        bad = []
        stages = {}
        for stage, multi, seed, rooms in read_samples(sample):
            key = stage, multi, seed
            if sample == root:
                initial.add(key)
            else:
                assert key not in initial
            pairs = [(stage, *sorted((a, b))) for _, _, a, b in links(rooms)]
            counts.update(pairs)
            totals = stages.setdefault(stage, Counter())
            totals["layouts"] += 1
            if key in conflicts:
                totals["overlaps"] += 1
                bad.append(pairs)
            else:
                clear.update(pairs)
        assert len(bad) == len(conflicts) == len(rows)
        for r in rows:
            status = "spacing" if not r["remaining"] else "swap" if "swap" in r else "unresolved"
            stages[r["stage"]][status] += 1
        result = dict(
            stages=stages,
            links=sum(counts.values()),
            pairs=len(counts),
            outside_atlas=len(counts.keys() - known),
            outside_links=sum(n for pair, n in counts.items() if pair not in known),
            all_pairs_seen_clear=sum(clear.issuperset(pairs) for pairs in bad),
            totals=dict(sum(stages.values(), Counter())),
        )
        print(sample.name, {k: v for k, v in result.items() if k != "stages"})
        (sample / "summary.json").write_text(json.dumps(result, indent=2))


if __name__ == "__main__":
    analyze(Path(sys.argv[1]))
