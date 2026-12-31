## Native field corridor regression tests

From the launcher checkout, run the following after the web build. Set
`CC` to a Clang with wasm32 support and `WASM_LD` to wasm-ld if needed.

```sh
node port/host_web/tests/arca.cjs assets/psz-us.nds
```

The runner links a temporary web host against the web build's game objects.
It uses a blank in-memory save and reads the supplied US ROM locally. The
test-only quest selection uses the verifier's US menu layout and seeds.
The verifier gets the player into Free Field and clears encounter waves.
Movement after setup comes from directional inputs.

The checks cover stopping and reversing in a hall, two successive exits in
Arca A with a turn, a rotated connection in Arca B, and backtracking in Arca A.
Makara Ruins and Dark Shrine each have a round trip in both halves.
Makara A starts with diagonal input to line up with the offset stairs. They
assert the active room sequence and availability of the native actor each
frame. With SELECT open they also check the discovered room coordinates
and that the player marker moves less than one world unit per frame,
including at the handoff. They stub GPU output, so also check rendering in the browser.

For a visual check open the web launcher with
`?nativeField=1&fieldTest=1`. After the normal starting-area load, check
the floor, jambs, camera, HUD, enemy targeting and attacks on both sides
of an unlocked exit. The minimap follows the active room. Changing rooms
repositions the coordinate origin while both models remain resident.


To reproduce the straight corridor coverage table on the landing page,
run `python3 port/host_web/experiments/door_coverage.py PATH_TO_COLLISION`
with Shapely installed. Supply the stage collision directory containing
`s01a_ib1.collision.json` and the other A/B exports. This screens the
centerline and floor only. It does not verify door models or encounter logic.
