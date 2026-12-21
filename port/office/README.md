# Mayor’s office and story dialogue

## Play on Mac

Choose your own US `.nds` (C24E) in the app’s first-run setup. In
single-screen mode, the story runs in the city, the Guild, the office and
the fields. Everything needed beyond the ROM is included in the app.
No Meshy account, API key, Godot project or separate download is required.

The app builds a **169.7 MiB** local cache in the data folder on first
graphical launch. Later launches reuse it. You can delete
`story-*.bin` with the game closed to free space or force a rebuild.
The default Mac folder is `~/Library/Application Support/DashGL/PhantasyStarZero/`.
RecompLauncher or `--data` can select a different folder. Keep the ROM,
saves and settings in place. If the cache cannot be created, the original
dialogue still works.

* Press **S** (north face button) at the single-player Hunters Guild
  counter. Use the arrows to climb the stairs. Press **Z** near the desk
  to talk, finish the current line or advance. **X** ends the conversation.
  Press **X** again or walk out along the carpet to return to the counter.
* Press **S** on a highlighted quest for a briefing. The Guild handles
  acceptance, cancellation and rewards. Visits leave quest state intact.
* Story scenes run automatically. Use **Up/Down** and **Z** to choose a
  reply in the floating window. The event script supplies the speaker,
  text, reveal cursor, cast and response list. The game still handles input
  timing, branching, the log and skipping.
  The separate walk-in greeting and briefing introductions live in
  `office_pages` in `../host_mac/psz_story.h`.

Story events run separately from field gameplay. The Mac host stages
conversations in the market, Guild hall, office and quest rooms. The
original game still draws stage titles, illustrated cutaways and scenes
without a matching 3D location.

## Animation review

Open `port/dist/dairon/storylines/index.html` for continuous muted playback
or select a route or side quest on the left. The 33 moments on the
[playtest checklist](ANIMATION_CHECKLIST.md) span 57 event scripts. The
earlier landing scene opens the Human reel. The shared chapters have
their own reel so the batch plays them once. The review cuts between
actions, replies and locations. When the [boss review](BOSS_REVIEW.md)
is available locally, **Boss review** opens the 20 encounters and a
3:15 reel of the 15 changes. **Battle** seeks to the transition in a
full recording. This viewer keeps a separate set of flags and notes.
The earlier **Boss reel** compares the Human route
and quest 04 branches, including the final dialogue, fade and entrance
for Reyburn and Octo Diablo. **Uncut run** opens the matching playthrough
where available, including the original wait between replies and battle.
Use the game to check skipping, other
entrances and the return to movement.

**F** flags one excerpt and **R** replays it. Type a note to pause.
**Copy flags** collects all flagged excerpts with script IDs and both
timestamps. Save the report before moving files or switching browsers
if you need to retain it. The original `animation-checklist.html` keeps
separate scene-level notes, flags and sign-offs. Both viewers work offline.

To assemble a batch from local captures, run `node port/office/storylines.mjs`
with FFmpeg and ffprobe on PATH. It reads `port/build/reel/edits.json`
and `cuts/<file>.mp4` by default. You can pass another capture directory.
Each route has an id, label, title and an ordered clips array. Each clip
specifies a stable file stem, two-digit checklist number, event script ID
and reply label. Use muted H.264 at 960×600 and 30 fps. An optional
`run` stem links a muted 30 fps H.264 recording in `runs/<run>.mp4`.
The exporter checks
event coverage and chapter timing, then writes the movies, local players
and `chapters.json` under the ignored distribution directory. To refresh
only the review UI and notes against the existing movies, run both commands.

```sh
node port/office/storylines.mjs --pages
node port/office/checklist.mjs
```

## Quest locations

Story and side quests share a room lookup. The event background selects
the room, so the same region works at different points in each race's
story. A side quest can select a different entrance or camera within
that room. The field camera matches the walking view at the spawn.
The opening party includes silent companions. Up to six people can stand
with the hunter, including the doubles in side quest 14. Changing portraits
or opening a reply window keeps everyone in place. Guests who join later
walk into the shot. Millio and Cyan leave to hide before the Paru fight.

For an arena entry, the party finishes talking before the game's boss
camera takes over. The host uses the closing event fade to go to black,
then reveals the first ready field frames. The script and destination
room together select this transition. Victory dialogue, illustrations
and the first half of the move between the two Shrine arenas keep their
own timing.

| Event backgrounds | Region |
| --- | --- |
| 08–13 | Gurhacia Valley |
| 14–19 | Ozette Wetlands |
| 20–25 | Rioh Snowfield |
| 26–31 | Makara Ruins |
| 32–37 | Oblivion City Paru |
| 38–43 | Arca Plant |
| 44–50 | Dark Shrine, including its second arena |
| 51–52 | Lunar observation deck and resistance base |

Each six-room group covers the first entrance and exit, checkpoint,
second entrance and exit, and boss arena. The Eternal Tower summit uses
internal slot 55 because its completion event has no numbered background.
The US completion script has no spoken lines.

Kai's Human introduction uses the market spawn, then the Guild entrance
at (0, 0, 13) in the hall's local coordinates. Both cameras aim 1.5 units
above the hunter. At each handoff the last 3D frame fades to black over
130 ms. The host waits at least 50 ms and until the field is ready, then
fades up over 130 ms. Gray's story conversations and his walk-up interaction
use his spot by the crates outside the Guild booth. Speaker 14 maps to
`npc22` and the blue-jacketed `np_009_00_0` model. The two clerks stay at
their desks in the background.

Kai welcomes the Human hunter at the spawn in `s01a_sa1`, the first room
of Gurhacia Valley in quest 30100. After the stage title, `st01h_ev04`
and the optional `tutorial_kai` review share the field camera looking
along the path between the pools. Kai stands a step behind the hunter
on the left, where he joins the party when the field loads. Both branches
use the same fade into gameplay as the city introductions.

At the Valley checkpoint, `st01h_ev06` keeps the field camera through
Sarisa's illustrated close-up (`e12`). The blast knocks the hunter down.
Sarisa walks over, plants her feet to cast Resta, then steps aside as
the hunter wakes up. She jumps back and bolts, kicking up dust.
`../host_mac/psz_story_landing.h` follows the US dialogue and
the pauses between pages. Resta is a story effect and leaves HP and PP
unchanged. Other uses of the illustration stay with the original game.

In Rioh, `st02h_ev04` and `st03n_ev03` share the snowball reply. The
confirmed choice starts the scoop. The script's snowball effect cues
the swing, then Sarisa recoils as the snow bursts. In `st01c_ev00`,
answering Sarisa wakes the CAST immediately. Playing dead lets her
charge Zonde until the hunter stirs. These scenes use the field camera
and follow the US script in `../host_mac/psz_story_snow.h`.

The first meeting with Dairon uses one camera and keeps Kai and the hunter
at the desk through every speaker change, reply window and pause. Visits
on foot keep the follow camera when you talk to Dairon at the desk.

Confirming a nod or “Agree” moves the hunter's head. Emphatic nods get
two beats. Replies asking for a head shake or tilt use separate rotations.
Highlighting an answer leaves the pose alone. The pack stores the idle neck pivot and
the head joint weight in the high byte of each hunter vertex's color.
The sampled HUmar uses the same weights, matched by texture coordinates.
The motion only affects presentation. The script owns timing and branching.

Kai, Sarisa and Dairon use their own models. For characters without a
dedicated model the renderer uses a similar NPC or hunter. The active
hunter uses the saved class, head, hair, skin and costume selections.

Version 13 adds the Rioh Hildegao poses and motions for Ogi, Reve and
Nicolas. `../host_mac/psz_story_approach.h` stages the approach, choices,
traps, dropped flowers and floor effects. The script and room both have
to match. These effects use the existing field camera. The fades into
e27 in `st04s_ev04` and b53 in `sq09_ev06` and `sq15_ev04` mask only
the incoming brightness ramp, leaving later lightning and battle cues
under script control.

Version 12 adds a short Reyburn flyby and a reaching Octo Diablo tentacle
after the field meshes. `arena.mjs` bakes the motions. In the host,
`psz_story_arena.h` stages them only during the relevant conversations.
The tentacle can miss, catch Sarisa’s boot or retreat when the hunter or
Kai steps in. These poses never start the battle or drive its camera.

Version 11 adds the sprint, punch, lift and shout to all hunter meshes,
plus Kai’s supported walk and Sarisa’s mourning pose. The guest wave
and ride follow the hunter clips. Version 10 uses its original clip
indices and approximates the new gestures with existing poses.

Version 10 adds the field reactions, the Ogi head joint weights, Kai’s
fall, lift and carry, Sarisa’s balance, kick, kneel and reach, and the guest
wave and ride. Earlier packs keep the staging they support. In
`../host_mac/psz_story_cues.h`, map each US event to its action and
identify the applicable reply window. The actual animation lives in
`psz_story_actions.h`, `psz_story_finale.h` and `psz_story_dairon.h`
beside it. The cues use the English script, confirmed answer, background
and effect requests. A translation or a script edit can require a new cue.

Version 9 adds the hunter's throw and Sarisa's recoil. Each hunter mesh
also stores 16 right-hand positions for the throw, and Sarisa's meshes
store 16 left-hand positions for the charge. Older packs keep the usual
field dialogue in Rioh.
Version 8 adds the hunter's knockdown and recovery and Sarisa's run,
lean and cast. Version 7 includes all 71 field views and keeps the
original illustration during the healing sequence. Earlier packs still
work for the locations they include. Version 6 has the first Valley
room and version 5 has only the city locations. The host looks for
`office.bin` in the data directory first, then beside the executable.
A valid custom pack takes priority. Move it out of those folders to use
the automatic version, which includes a procedurally modeled Dairon.
Keep the signed app bundle intact.

## Desktop build and verification

The desktop build scripts embed [the authored scene seed](rom/README.md).
They never need a developer ROM or the optional custom model. To test
the installed-ROM path against an isolated game data directory, use a
desktop binary with no adjacent `office.bin`.

```sh
python3 port/office/test_first_run.py --game port/build/psz-mac --rom "$ROM"
```

This runs muted with dummy video and audio, checks cold and warm starts,
truncated-cache recovery, custom override and failure handling. The test
only writes to a disposable directory. Normal headless and self-test
launches skip story generation.

## Optional authoring workflow for a custom Meshy pack

Keep the GLBs and generated pack in the ignored output directories. These
commands assume a sibling `psz-godot` checkout with its assets and installed
`three`, `sharp` and `meshoptimizer` modules. Run them from the repository root.
The first two commands below are only needed to regenerate the character
from the local Meshy A-pose export. The rig and reduction are specific to
this model.

```sh
out=port/dist/dairon
uv run port/office/rig_dairon.py "$out/dairon.glb" "$out/dairon-rigged.glb"
uv run --with nodejs-wheel node port/office/rig_game.mjs ../psz-godot "$out/dairon-rigged.glb" "$out/dairon-game.glb"
python3 tools/port/build_mac.py
sh port/office/sample_market.sh ../psz-decomp/assets/psz-us.nds
uv run --with nodejs-wheel node port/office/bake.mjs ../psz-godot port/build/office.bin "$out/dairon-game.glb" port/build/market.bin
port/build/psz-mac --rom ../psz-decomp/assets/psz-us.nds --layout single
```

The sampler reuses the native Mac build objects. It runs character creation
with five disposable saves for the starter Mag colors. It collects 3D
geometry, UVs, textures and animation samples for the children, visitor,
birds, shop staff, Mag and default HUmar idle. Other hunter heads and
classes use their Godot models. The sampler also captures the waterwheel
and light shafts. The local `market.bin` uses the US intro's material
bindings. Keep both generated packs out of version control. Omitting the
sampler and its final argument to `bake.mjs` gives a Godot-only market
with stand-in residents and no Mag.

Edit `fields.mjs` for room paths and spawn coordinates. To add an alternate
view, add the background number, side quest numbers, X, Z and optional
yaw in radians to `variants`, then rerun the bake. The pack carries the
room lookup and the camera-specific geometry together. `city.mjs` imports
the stage geometry and `moon.mjs` builds the two story-only lunar sets.
In `../host_mac/psz_story.h`, `story_location` handles scripts that reuse
another room's background and `story_field` places the party. Edit
`story_opening_cast` and `story_boss_room` in `../host_mac/psz_story_staging.h`
for party membership and arena entry scripts. Rebuild the Mac host with
`python3 tools/port/build_mac.py --host-only` after changing these rules
if the generated game code is already present. The pack can stay the same.

The pack stores
color variations as 128 × 128 RGB5551 textures. Only the current hunter's
32 KiB texture is read from the variant table when the appearance changes.

Edit `library.mjs` for office geometry, `bindings.mjs` for the book spines and
`glass.svg` for the window. The game version projects the detailed bindings
onto shelf panels and uses a single textured quad for the glass. Rerun
`bake.mjs` after edits. To export both standalone room meshes for inspection,
run the following command.

```sh
uv run --with nodejs-wheel node port/office/export.mjs ../psz-godot port/dist/dairon
```

## Test the pack

The SDL software-renderer test needs no ROM or save. It checks the
field views for missing geometry and exercises room selection, tutorial
continuity, silent party members, arrivals, reply gestures, Sarisa's landing,
the Rioh choices, dragon passes, tentacle rescues, trap reactions,
pre-battle actions, boss handoffs and illustration fades.
Pass an existing directory as a second argument to save
four office BMP captures.

```sh
clang -O2 -Iport/host_mac $(pkg-config --cflags --libs sdl2) port/office/test.c -o port/build/office-check
port/build/office-check port/build/office.bin
```
