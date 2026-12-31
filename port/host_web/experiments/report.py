"""Render the difficult holdout cases and summarize independent seed tests."""

import json
from pathlib import Path
from types import SimpleNamespace
import sys

from field_models import render
import layouts


def build(root, out, web):
    layouts.ROOT = root.resolve()
    args = SimpleNamespace(web=(web / "fields").resolve(), blends=(out / "fields").resolve())
    table = []
    examples = []
    for name, folder in [("Initial", out), ("Fresh", out / "holdout")]:
        result = json.loads((folder / "summary.json").read_text())
        t = result["totals"]
        extras = json.loads((folder / "residual.json").read_text())
        table.append(f"""<tr><td>{name}</td><td>{t["layouts"]:,}</td><td>{t["overlaps"]:,}</td>
        <td>{t["spacing"]:,}</td><td>{t["swap"]:,}</td><td>{len(extras)}</td>
        <td>{result["all_pairs_seen_clear"]:,}</td></tr>""")
        for r in extras:
            stage, seed = r["stage"], r["seed"]
            images = []
            for label, rooms, changes in [
                ("Original", r["rooms"], []),
                ("Revised", r["revised"], r["changes"]),
            ]:
                card = render(args, stage, rooms, seed, label, changes)
                if label == "Revised":
                    assert card["conflicts"] == 0
                path = "fields/" + card["name"] + ".png"
                images.append(
                    f"<article><h2>{label} · {card['conflicts']} overlaps</h2>"
                    f'<a href="{path}"><img alt="{label} field" src="{path}"></a></article>'
                )
            edits = ", ".join(f"Room {i + 1} · {a[0][-3:]} → {b[0][-3:]}" for i, a, b in r["edits"])
            lengths = " + ".join(str(x[2]) for x in r["changes"])
            examples.append(
                f"<h1>{stage.upper()} · seed {seed}</h1><p>{edits} · Added {lengths} units</p>"
                f"<main>{''.join(images)}</main>"
            )
    base = Path(__file__).with_name("fields.html").read_text().split("<h1>")[0]
    page = (
        base.replace("Floor cutaways ·", "Placement trials ·")
        + f"""
    <style>td,th{{padding:8px;text-align:right}}th{{color:#a2ebca}}tr:nth-child(even){{background:#163033}}</style>
    <h1>When do rooms need to change?</h1>
    <p>Solo and multiplayer layouts for seven stages, A and B. Each half starts independently.
    The fresh run uses a separate seed range. Counts refer to layouts.</p>
    <div style="overflow:auto"><table><tr><th>Run</th><th>Layouts</th><th>Overlapping</th>
    <th>Spacing alone</th><th>Swap ± spacing</th><th>Wider search</th><th>All pairs reused safely*</th></tr>
    {"".join(table)}</table></div>
    <p>* Overlapping layouts where every exit pair also occurred in a layout with no floor overlap
    in that run. Banning those pairs would remove valid arrangements too.</p>
    <p>First try adding up to 24 units on each of up to three links. Then try one same-shape
    replacement, testing the three most promising candidates first. The wider search explores
    more candidates. Gold spans show the added length. Each image is framed independently.</p>
    {"".join(examples)}
    <p>These tests flag walkable polygon intersections above 0.05 square units on a common plane.
    Scenery, water, enemies, traversal and camera behavior still need in-game checks.</p>"""
    )
    (web / "report.html").write_text(page)


if __name__ == "__main__":
    build(*map(Path, sys.argv[1:]))
