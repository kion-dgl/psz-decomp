# Field walk

Choose A or B for any of the seven stages at / or use the stage selector.
For example, /valley/?stage=02b&seed=28621 opens Ozette B. The renderer
uses no distance fog. Only Gurhacia A has the wet and dry bank treatment
described below. Other stages use approximate connector materials.

Open `/valley/?seed=28621` for SA1 south to TB3 west. The gold room on the
map is the goal. Move with WASD, drag to look around, hold Shift to run and
scroll to zoom. Touch controls support walking and turning simultaneously.

## Integration boundary

The launcher exposes the generated field with `psz_web_field_snapshot`.
F4 reads the current room and up to 20 records, each 52 bytes long. The host
passes the five 32-bit AreaKey values at offset 0, the four signed exit indices
at offset 24 and the rotation at offset 36 in the URL fragment. F4 supports only
Gurhacia A layouts. The preview starts near a door of the current
room. It does not move the actual character or modify the game or saves.

`assembly.js` resolves the room keys and feeds local triangles and doorway
anchors to `field.c`. The same C file builds standalone and as a small WASM
module. It places a connected tree, checks floor and connector intersections,
and resolves a world point to its owning room. Spans are six units wide.
The adapter tries different spacings, including lengthening an individual
connection. Room selection, links and rotations stay fixed.

The Three.js renderer combines the clipped textured floor triangles by
material. It clips the original banks, cliffs and plants to each room,
opens the linked exits and interpolates UVs and vertex colors along cuts.
The renderer draws the backdrop first, clears depth, then draws the field.
Each room with the original 1_oas2_1 surface contributes to the lake bed.
Dry rooms use the original soil and the bank rises along mixed connections.
The water mesh follows the intersection of the bed with elevation −2.
All rooms are resident. On seed 1337, use URL parameters `&room=1&to=2`
to test a wet-to-dry join, `&room=2&to=3` for dry-to-dry and `&room=3&to=4`
for dry-to-wet. These indices are zero-based. The initial follow camera uses
the local Godot port’s 44° field of view, 11.25° pitch and five-unit offset.
After changes to the scene export, regenerate terrain.json before testing.
Run `node "$V/check-landscape.mjs"` to scan triangle centers for scenery
inside the walkable area. This sampling check can miss thin intrusions.
The standalone viewer has a flat navigation surface, a proxy avatar
and no encounters, gates or quest progression. Native integration still needs
a game-unit transform, character collision, object activation, gate checks
and a handoff between room-local scripts at each transition.

## Local build

Run from the launcher repository root after building the web host. Use a
Python environment with bpy 4.5, NumPy and Shapely 2.1+. The sibling Godot
project needs locally exported stage models, collision and registered scripts.
Use Node 22.12+, clang with the wasm32 target and wasm-ld on PATH.

```sh
V=port/host_web/valley
G=../psz-godot-port
A=port/build/field-studies/atlas
mkdir -p "$A"
# Skip sampling if the field studies already produced fields.jsonl.
godot --headless --path "$G" --script "$PWD/port/host_web/experiments/sample_fields.gd" -- "$PWD/$A" 512
python3 "$V/export.py" "$G" "$A" port/web/valley
python3 "$V/export-runner.py" "$G" port/web/valley
npm install --prefix port/build/valley-deps --no-save three@0.170.0
THREE_DIR="$PWD/port/build/valley-deps/node_modules/three" bash "$V/build.sh"
for stage in 01b 02a 02b 03a 03b 04a 04b 05a 05b 06a 06b 07a 07b; do
  python3 "$V/export.py" "$G" "$A" port/web/valley "$stage" || exit 1
  node "$V/validate-stages.mjs" "$stage" || exit 1
done
node "$V/check.mjs" "$G/data/fixtures/field_seed_fixtures.json"
cc -std=c99 -Wall -Wextra -Werror "$V/field.c" "$V/test.c" -o port/build/valley-test
port/build/valley-test
```

New field chooses a sampled solo layout for the selected stage.
The validator removes layouts with overlaps or failed crossing probes from
each additional stage cache. The Valley A test checks five parallel paths through each link
and replays captured room codes through the snapshot decoder. Keep the web
cache local. It includes derived game art and is ignored by git.

## Curated levels

Open /valley/?level=shore or use the homepage. Next level cycles through
the collection. Selecting a regular stage returns to sampled fields.
Snapshots take priority over both modes.

Add an entry in curated.js with a unique URL-safe id, name, stage, fixed
gap and room list. The optional path key selects a stage texture for joins.
Start with sa1 and include one ga1 goal. Each subsequent row supplies a
room code, clockwise quarter turns, an earlier parent's zero-based index
and the world direction from that parent. The adapter fills reciprocal
links. No random placement or spacing fallback runs for these routes.

After exporting the relevant stages, rebuild and run
`node port/host_web/valley/check-curated.mjs` from the repository root.
It checks overlaps, five crossing lanes and reachability from spawn on a
half-unit grid. Inspect scenery and material seams in the browser as well.

### Lake Bend

Open `/valley/?level=shore`. Follow the trail from the start pad through
SA1, IB1, LB3, IB2 and GA1. The exit registers when the player steps into
the far warp. The player can walk back or reset. This preview has no warp
destination or saved progression.

Only this route uses the custom lake. The shoreline is the joined navigation
outline with the four door openings removed. The floor and banks share
edge positions and the banks end below the water. Local sandstone,
plants, projected water shading and a camera-centered horizon replace
the sliced perimeter panels. The circular footprint test and camera
clearance run during play. Five cliff springs share landing coordinates with their carved pools in
`lake-springs.js`. Adjust the rock face, throw and pool together. The
web renderer adds moving water, spray and ripples after terrain assembly.
The Blender scene includes the pools and static water surface only.
The layout, grove placements, rock formations
and pad positions are coupled. Recheck them together after any room edit.

Regenerate the 01A cache after updating the exporter. It reads the local
o0s_warps and o0s_warpb models for both markers. After the local build,
use the same Python environment and V from above.

```sh
node "$V/check-lake.mjs" --dump --camera
python3 "$V/inspect-lake.py"
```

The base check compares floor area, paired edges, the submerged outline,
closed rock faces, doorway UVs and shading. It walks the route both ways
using the same footprint as the player. Solid terrain uses backface culling.
The Blender inspection checks rock orientation, ground contact and path
clearance. The spring check casts rays at both ends of the water sheets and checks spray movement. The optional camera sweep casts rays
toward three body heights from samples around the rim at maximum zoom.
The dump feeds Blender directly from the web geometry. Look in
`port/build/field-studies/lake/Lake Bend.blend` for the packed inspection
scene. Check the crossing cameras in both directions. The Blender scene
is a static review of the meshes. Use the browser for animated materials,
collision and follow camera behavior. The optional cover, walkthrough and
comparison sheet are local files in `port/web/valley` named lake-bend.jpg,
lake-bend.mp4 and lake-crossings.jpg. Run build.sh again after adding them.

### Frost Pass and Relay Station

Frost Pass uses `fitted-floor.js` to split the navigation triangles at the
approaches and paint each piece once. The path material must be opaque.
A shared snowfield and tree groves follow the route. The tree template
comes from the local TC3 room.

Relay Station uses the original seven 06B chambers at their authored
elevations. Re-export 06B and rerun its stage validator after changing
the chamber bake. The 84-unit room spacing leaves nine units of tunnel
between the painted walks. The shorter start platform needs an extra
9.5 units of tunnel. The C navigation area still spans the entire 28-unit
link. The renderer samples the deck height for the player and clips
openings only at connected doors. Keep the generic underlay and fade
decals out of these two levels.

Run `node port/host_web/valley/check-fitted.mjs` after building. It checks
rendered floor coverage, winding and overlapping triangles, plus passage
clearance and camera sight lines at each end and the midpoint of every link.

## Curated flythroughs

The field lab shows Watch links when a matching local MP4 and JPEG are
present in `port/web/valley` at build time. Use the basenames `lake-bend`,
`pass`, `relay` and `vault`. Run build.sh again after updating captures.
These videos follow the main routes and omit the explorer, goal beacon
and interface. Side branches remain available in the playable levels.

### Walking between Arca rooms

Export 06a and 06b, run `python3 export-runner.py <godot-project> ../../web/valley`
from this directory, then run build.sh with the matching Three.js package.
Use `node check-doors.mjs --a` and `node check-doors.mjs` to check the two
halves. These tests cover floor continuity, door motion, approach direction
and door locks. The standalone previews use `?stage=06a` and `?stage=06b`.

Open `/launcher.html?arca=1` for a solo walk or add `&fieldTest=1` for
the temporary save and Free Field boost. Select Arca Plant (10600) and
leave the starting pad through the normal loading zone. Begin testing
hallways in room 1. The starting pad uses native transitions in both
directions. Standalone previews still show the full exported field.

In the solo launcher the game renders rooms, combat and UI. Three.js
builds just the active hallway between two unlocked field doors. On
approach, arca-stride.js separates the nearby player from the rest of
the native draw batches before the game's fade compositor. The hallway
uses that native view as a backdrop and replays up to 16 running poses.
The class model covers turns and reversing. The backdrop is a projection,
so the view through the door has approximate parallax. The draw selection
can miss accessories or include nearby effects.

At 22.8 units from the room center the host parks the simulation while
the player walks the corridor. Reverse or press an action to cancel early.
At 36 units the host drives the original trigger and keeps the far door
closed until the destination is ready. After this point the player can
stop but cannot reverse until arrival. The destination advances through
spawn, then waits after 0.85 units of movement or 26 valid ticks. At
about 65 units the hallway releases the view to the native renderer.
Synchronous loads can still stall a frame. The clips use fixed playback speed.
