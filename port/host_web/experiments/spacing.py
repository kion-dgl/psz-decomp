"""Bounded search for per-edge spacing. Geometry experiment only."""

import json
import sys
from collections import Counter
from pathlib import Path
import layouts
from fit import links, read_samples


def solve(rooms, original, bound=24):
    # Lengthening one tree edge translates its entire child subtree.
    # Keep a few alternative repairs for collisions involving multiple branches.
    edges = [(i, j) for i, j, *_ in links(rooms)]

    def merit(bad, changes):
        return bool(bad), sum(row[2] for row in bad), sum(changes.values()), len(changes)

    beam = [(merit(original, {}), {}, original)]
    seen = set()
    for level in range(3):
        options = []
        for _, previous, _ in beam:
            for edge in edges:
                if edge in previous:
                    continue
                for distance in range(3, bound + 1, 3):
                    changes = {**previous, edge: distance}
                    signature = tuple(sorted(changes.items()))
                    if signature in seen:
                        continue
                    seen.add(signature)
                    _, bad = layouts.place(rooms, changes)
                    options.append((merit(bad, changes), changes, bad))
                    if not bad:
                        break
        if not options:
            break
        beam = sorted(options, key=lambda x: x[0])[:4]
        if not beam[0][2]:
            break
    return beam[0][1:]


def run(root, out):
    layouts.ROOT = root
    totals = Counter()
    results = []
    for stage, multi, seed, rooms in read_samples(out):
        pts, original = layouts.place(rooms, 0)
        if not original:
            continue
        changes, bad = solve(rooms, original)
        fixed, _ = layouts.place(rooms, changes)
        totals["unresolved" if bad else "resolved"] += 1
        if not bad:
            totals[len(changes)] += 1
        results.append(
            dict(
                stage=stage,
                multi=multi,
                seed=seed,
                rooms=rooms,
                origins=pts,
                clashes=original,
                adjusted=fixed,
                remaining=bad,
                changes=[[i, j, n] for (i, j), n in changes.items()],
            )
        )
    (out / "spacing.json").write_text(json.dumps(results, separators=(",", ":")))
    print(totals)


if __name__ == "__main__":
    run(*map(Path, sys.argv[1:3]))
