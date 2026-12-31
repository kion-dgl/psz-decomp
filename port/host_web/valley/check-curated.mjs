import { readFileSync } from 'node:fs'
import assert from 'node:assert/strict'
import { levels, recordsFor } from './curated.js'
import { assemble } from './assembly.js'
const web = new URL('../../web/valley/', import.meta.url)
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(readFileSync(new URL('field.wasm', web)))
assert.equal(new Set(levels.map((l) => l.id)).size, levels.length)
for (const level of levels) {
  const { models, textures } = JSON.parse(
    readFileSync(new URL((level.stage === '01a' ? 'terrain' : level.stage) + '.json', web)),
  )
  if (level.path) assert.ok(textures[level.path])
  const { rooms, spans } = assemble(api, models, recordsFor(level), level.gap)
  assert.equal(api.overlaps(), 0, level.id)
  assert.equal(rooms[0].code, 'sa1')
  assert.equal(rooms.filter((r) => r.code === 'ga1').length, 1)
  for (const [x, z, u, v, i, j] of spans) {
    const dx = (u - x) / level.gap,
      dz = (v - z) / level.gap
    for (let w = -2; w <= 2; w++)
      for (let t = -1; t <= level.gap + 1; t += 0.125)
        assert.equal(
          api.locate(x + t * dx + w * dz, z + t * dz - w * dx),
          t < level.gap / 2 ? i : j,
          level.id + ' ' + i + ' to ' + j,
        )
  }
  // Flood from the first approach in half-unit steps, checking each midpoint too.
  const [x, z, u, v] = spans[0]
  const queue = [[x - (5 * (u - x)) / level.gap, z - (5 * (v - z)) / level.gap]]
  const seen = new Set(),
    reached = new Set()
  for (const [a, b] of queue) {
    const id = api.locate(a, b)
    assert.ok(id >= 0)
    reached.add(id)
    for (const [dx, dz] of [
      [0.5, 0],
      [-0.5, 0],
      [0, 0.5],
      [0, -0.5],
    ]) {
      const key = (a + dx) * 8192 + b + dz
      if (seen.has(key) || api.locate(a + dx / 2, b + dz / 2) < 0) continue
      seen.add(key)
      if (api.locate(a + dx, b + dz) >= 0) queue.push([a + dx, b + dz])
    }
  }
  console.log(level.id, [...reached])
  assert.equal(reached.size, rooms.length)
}
