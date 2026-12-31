"""Check straight-room reversal and up to two same-topology substitutions."""

import sys
from pathlib import Path
from collections import Counter
import json

import layouts
from options import alternatives
from spacing import solve


def revisions(rooms):
    for i, (code, rot, adj, spec) in enumerate(rooms):
        if spec == -1 and code[-3] == "i":
            yield i, [code, (rot + 2) % 4, adj, spec]
    yield from alternatives(rooms)


def test(rooms, count):
    candidates = []
    for i, alt in revisions(rooms):
        edited = rooms.copy()
        edited[i] = alt
        for j, other in revisions(edited) if count == 2 else [(i, alt)]:
            if count == 2 and i >= j:
                continue
            target = edited.copy()
            target[j] = other
            _, bad = layouts.place(target, 0)
            candidates.append((sum(r[2] for r in bad), target, bad))
    for _, target, bad in sorted(candidates, key=lambda c: c[0]):
        changes = {}
        if bad:
            changes, bad = solve(target, bad)
        if not bad:
            return target, changes


def verify(root, out):
    layouts.ROOT = root
    rows = json.loads((out / "options.json").read_text())
    results = []
    stats = Counter()
    for r in rows:
        rooms = r["rooms"]
        if not r["remaining"]:
            revised = rooms
            changes = {(i, j): n for i, j, n in r["changes"]}
        elif "swap" in r:
            revised = [room.copy() for room in rooms]
            swap = r["swap"]
            revised[swap["room"]][0] = swap["code"]
            changes = {(i, j): n for i, j, n in swap["changes"]}
        else:
            found = test(rooms, 1) or test(rooms, 2)
            if not found:
                stats["unresolved"] += 1
                continue
            revised, changes = found
            edits = [[i, a[:2], b[:2]] for i, (a, b) in enumerate(zip(rooms, revised)) if a != b]
            print(r["stage"], r["seed"], edits, changes, flush=True)
            results.append(
                dict(
                    stage=r["stage"],
                    seed=r["seed"],
                    multi=r["multi"],
                    rooms=rooms,
                    revised=revised,
                    edits=edits,
                    changes=[[i, j, n] for (i, j), n in changes.items()],
                )
            )
        assert not layouts.place(revised, changes)[1]
        assert all(a[2:] == b[2:] for a, b in zip(rooms, revised))
        stats["checked"] += 1
    print(stats)
    (out / "residual.json").write_text(json.dumps(results))


if __name__ == "__main__":
    verify(*map(Path, sys.argv[1:]))
