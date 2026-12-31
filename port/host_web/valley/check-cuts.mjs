import assert from 'node:assert/strict'
import { landscape } from './landscape.js'

// A synthetic east exit with a two-triangle prop straddling the bisector.
const tri = (y, ...xz) => xz.flatMap(([x, z]) => [x, y, z, 0, 0, 1, 1, 1])
const scenery = {
  s03_1_tree1: [...tri(2, [1, 8], [2, 9], [2, 8]), ...tri(2, [2, 9], [2, 8], [4, 9])],
  s03_1_tree2: tri(2, [1, 8], [2, 9], [2, 8]),
  s03_1_yuka1: tri(1, [1, 8], [1, 10], [5, 9]),
  overhead: tri(8, [0, 0], [1, 1], [2, 0]),
  below: tri(-3, [0, 0], [1, 1], [2, 0]),
  blocked: tri(1, [0, 0], [1, 1], [2, 0]),
}
const rooms = [scenery, {}].map((s, i) => ({ x: 6 * i, z: 0, turn: 0, m: { scenery: s } }))
const out = {}
landscape(
  { rooms, spans: [[0, 0, 6, 0, 0, 1]] },
  { curated: true, stage: '03a', path: 'base' },
  (key, p, uv, col) => {
    assert.ok([...p, ...uv, ...col].every(Number.isFinite))
    ;(out[key] ??= []).push(p)
  },
)
assert.equal(out.s03_1_tree1, undefined)
assert.equal(out.s03_1_tree2.length, 3)
assert.equal(out.blocked, undefined)
assert.equal(out.overhead.length, 3)
assert.equal(out.below.length, 3)
assert.equal(out.s03_1_yuka1.filter(([x, y]) => x === 3 && y === -4).length, 3)
