#!/usr/bin/env bash
# Run from the launcher checkout root after building the web host.
set -euo pipefail
D=port/host_web/experiments
G=${1:-../psz-godot-port}
P=${PYTHON:-python3}
A=port/build/field-studies/atlas
W=port/web/joins/atlas
H=$A/holdout
C=$A/combined
mkdir -p "$W" "$H" "$C"
"$P" "$D/atlas.py" "$G" "$A"
godot --headless --path "$G" --script "$PWD/$D/sample_fields.gd" -- "$PWD/$A" 512
godot --headless --path "$G" --script "$PWD/$D/sample_fields.gd" -- "$PWD/$H" 2048 512
cp "$A/cases.json" "$C/"
cat "$A/fields.jsonl" "$H/fields.jsonl" > "$C/fields.jsonl"
for dir in "$A" "$C"; do
    "$P" "$D/fit.py" "$G" "$dir"
    "$P" "$D/validate_meshes.py" "$G" "$dir"
done
"$P" "$D/study_queues.py" "$C"
"$P" "$D/valley.py" "$G" "$C"
"$P" "$D/layouts.py" "$G" "$A"
for dir in "$A" "$H"; do
    for task in spacing options residual; do
        "$P" "$D/$task.py" "$G" "$dir"
    done
done
"$P" "$D/holdout.py" "$A"
"$P" "$D/diagram_data.py" "$G" "$A" "$W"
"$P" "$D/field_models.py" "$G" "$A" "$W/fields" "$A/fields"
"$P" "$D/report.py" "$G" "$A" "$W"
"$P" "$D/render_joins.py" "$G" "$A/.."
cp "$D/index.html" "$W/../"
cp "$A"/../*.png "$W/../"
"$P" "$D/working_scenes.py" "$G" "$A"

render_views() {
    "$P" "$D/render_atlas.py" "$G" "$W" "$C/$1.json" --method "$2" \
        --measurements "$C/validated.json" --width 800 --samples 6
}
for method in extend lip fit; do
    render_views samples "$method"
done
render_views perspectives fit
render_views shared fit
render_views lower fit
"$P" "$D/sky_check.py" "$W"
render_views ozette inlet
render_views valley bank
render_views valley lake
render_views valley extend
"$P" "$D/publish_atlas.py" "$A" "$W"
for method in extend fit lip; do
    "$P" "$D/render_census.py" "$G" "$C" "$W" --method "$method"
    "$P" "$D/publish_atlas.py" "$A" "$W"
done
"$P" "$D/check_studies.py" "$A" "$W"
