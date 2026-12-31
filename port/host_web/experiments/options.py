"""Counterfactuals for residual overlaps. Never edit the actual generator."""

import json
from collections import Counter
from pathlib import Path
import sys
import layouts
from spacing import solve

VARIANTS = {
    "i": ["ib1", "ib2", "ic1", "ic3"],
    "l": ["lb1", "lb3", "lc1", "lc2"],
    "t": ["tb3", "tc3", "td1", "td2"],
    "n": ["na1", "nb2", "nc2"],
}


def alternatives(rooms):
    # Keep world link slots fixed. Starts, goals and special records are locked.
    for i, (code, rotation, adj, special) in enumerate(rooms):
        if special != -1:
            continue
        kind = code[-3]
        neighbors = {rooms[j][0] for j in adj if j >= 0}
        for variant in VARIANTS.get(kind, []):
            new = code[:-3] + variant
            if new != code and new not in neighbors:
                yield i, [new, rotation, adj, special]


def trial(rooms):
    candidates = []
    for i, alt in alternatives(rooms):
        edited = rooms.copy()
        edited[i] = alt
        origins, bad = layouts.place(edited, 0)
        candidates.append((sum(r[2] for r in bad), i, alt, origins, bad))
    # Prefer no extra distance. Try bounded spacing for the best three near misses.
    candidates.sort(key=lambda row: row[0])
    for _, i, alt, origins, bad in candidates[:3]:
        changes = {}
        if bad:
            edited = rooms.copy()
            edited[i] = alt
            changes, bad = solve(edited, bad)
            if bad:
                continue
            origins, _ = layouts.place(edited, changes)
        return dict(
            room=i,
            code=alt[0],
            origins=origins,
            changes=[[a, b, t] for (a, b), t in changes.items()],
        )


def main(root, out):
    layouts.ROOT = root
    rows = json.loads((out / "spacing.json").read_text())
    totals = Counter()
    for row in rows:
        if not row["remaining"]:
            continue
        rooms = row["rooms"]
        extra, bad = solve(rooms, row["clashes"], bound=48)
        if not bad:
            totals["longer"] += 1
            row["longer"] = [[a, b, t] for (a, b), t in extra.items()]
        alt = trial(rooms)
        if alt:
            totals["swap + spacing" if alt["changes"] else "swap"] += 1
            row["swap"] = alt
        if bad and not alt:
            totals["unresolved"] += 1
    print(totals)
    (out / "options.json").write_text(json.dumps(rows, separators=(",", ":")))


if __name__ == "__main__":
    main(*map(Path, sys.argv[1:3]))
