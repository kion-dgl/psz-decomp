# Field join studies

Open **Blender room studies** in `/?demo=field` or visit `/joins/atlas/` directly. This is a gallery of Blender renders
and measurements. The experiment leaves gameplay collision, seeds and room
selection unchanged.

- Open `results.html` for per-stage counts and example links.
- In `neighbors.html`, select one local exit and inspect generated neighbors
  ordered by measured mismatch. Include hypothetical candidates explicitly
  to explore joins that the generator never selected during this run.
- Start with `?stage=01a&pair=sa1-S_tb3-W&shot=bank_wide`. Toggle **Wide** and
  **Banks wide**. The second treatment matches the two ends of each outer
  bank while preserving a ten-unit central strip. It can stretch textures.
  **Lake wide** adds a common water surface and removes clipped props.
- **Return walk** reverses the camera. **Horizon** and **Shared sky** compare
  the original backdrop choice with one TB3 shell per supported stage half.
  The shared test raises the top edge, which can stretch clouds. **Lower edge**
  extends the bottom of the backdrop in Paru. The neutral pixel count estimates
  exposed background and can misclassify similarly colored textures.
- In `compare.html`, match the same local exits in A and B. Try Ozette with
  **Inlet** and **wide**. The water plane is opaque for this test.
- `fields.html` shows textured cutaways. Gold spans are proposed connector
  lengths. `layouts.html` shows individual overlap cases from the initial run.
  `report.html` compares that run with an independent seed range.
- The JSON export includes hypothetical pairings. Captured links come from
  local fixtures. Seed frequencies combine independent starts for solo and
  multiplayer, including independent B starts. They aren't playthrough odds.

## What to try in the runtime

1. Keep the generated links and rotations. Match the doorway anchors, then
   fit the central path separately from each outer shoreline or wall.
2. Test the entire placed field for intersections, including any proposed
   connector floors. The same local pair occurs in both clear and overlapping
   layouts. A pair exclusion would throw away valid layouts.
3. Lengthen the shortest set of links that clears the conflict. If the search
   fails, try a different ordinary room with the same exit pattern. Rerun
   collision and seam checks on the replacement.
4. Keep the generator deterministic by doing this as a placement pass, with
   the original transitions available when a join cannot be verified. A
   replacement needs separate checks for scripted spawns and interactions.

## Rebuild locally

From the launcher root, prepare the web build and a sibling Godot port with
local stage GLBs, collision exports, fixtures and generator scripts. Import the
Godot project once to register its script classes. The study used Godot 4.7,
Python 3.11 with bpy 4.5, NumPy below 2, Shapely 2.2 and Pillow.

```sh
bash port/host_web/experiments/run_studies.sh ../psz-godot-port
```

Set PYTHON to select a virtual environment interpreter. The full run renders
tens of thousands of images. Existing pair JPEGs are reused by filename.
Use a fresh output directory when changing geometry or rendering settings.
For live updates during rendering, run the following in another shell after
the measurements and initial publication finish.

```sh
python3 port/host_web/experiments/publish_atlas.py \
  port/build/field-studies/atlas port/web/joins/atlas --watch 7200
```

Keep the generated web output on the local network. Packed Blender scenes
contain game art and stay in the ignored `port/build/field-studies` tree.
The `atlas/blends` folder contains direct, extended and fitted versions of
SA1–TB3 and LC1–LC2 for every half, plus the targeted lake, inlet and sky
experiments. Each scene has a matching high-resolution JPEG in `atlas/proofs`.
The output names include the stage, local exits, method and camera.
The `atlas/fields` folder contains the full-field studies.

## Interpretation

Direct cuts at 28 units. Extended doubles the last three units up to the
25-unit cut. Fitted chooses an independent cut from 24 through 28 per exit
and allows up to 0.15 units of vertical movement at each edge. A separate
check samples 70 positions across 3.5 units of deck, flagging missing surfaces
or steps over 0.12 units. Thin gaps between modeled planks may be intentional.
The 52 outer probes flag missing land on one side or differences over 0.5.
Material names, alpha, horizon shells and foliage need visual review.

The layout test uses clipped floor polygons and six-unit-wide proposed
spans on a common plane. Intersections above 0.05 square units count as
conflicts. The search tries increasing up to three links by 3–24 units each,
then a same-shape variant with the same links. It locks starts, goals and
special rooms. A wider candidate search handles residual cases. This tests
geometry only. Check traversal, sight lines, combat and level scripting before
applying changes in a generator.
