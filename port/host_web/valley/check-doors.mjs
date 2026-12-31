import { approach, movementOnly, isEntrance } from '../../web/valley/arca-crossing.js'
import { relayDoors } from '../../web/valley/relay-doors.js'
import { relayDeck } from '../../web/valley/relay.js'

import { readFileSync } from 'node:fs'
import assert from 'node:assert/strict'
import * as T from '../../web/valley/three.module.min.js'
import { assemble } from '../../web/valley/assembly.js'
import { materials, build } from '../../web/valley/terrain.js'

assert.equal(movementOnly([959, 0x2c00, 0, 0, 0, 0]), true)
for (const bit of [1, 2, 4, 8]) assert.equal(movementOnly([959 ^ bit, 0x2c00]), false)
for (const bit of [1024, 2048]) assert.equal(movementOnly([959, 0x2c00 ^ bit]), false)
assert.equal(movementOnly([959, 0x2c00, 0, 0, 0, 1]), false)

const file = (name) => readFileSync(new URL('../../web/valley/' + name, import.meta.url))
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(file('field.wasm'))
const data = JSON.parse(file(process.argv.includes('--a') ? '06a.json' : '06b.json'))
Object.assign(data, { level: 'relay', curated: true, trimShells: true })
let walks = 0,
  corridors = 0
const seen = new Set()
for (const [seed, , records] of data.fields) {
  const field = assemble(api, data.models, records, 28)
  assert.equal(api.overlaps(), 0, String(seed))
  for (const r of field.rooms) {
    for (const [dir, to] of r.links.entries()) {
      if (to < 0) continue
      const dx = [0, 1, 0, -1][dir],
        dz = [-1, 0, 1, 0][dir]
      const actor = { x: dx * 23, z: dz * 23, mask: 1 << dir }
      const before = { x: dx * 22.8, z: dz * 22.8 }
      assert.equal(approach(r, actor, before)?.to, to)
      const early = { ...actor, x: dx * 17, z: dz * 17 }
      const prior = { x: dx * 16.8, z: dz * 16.8 }
      assert.equal(approach(r, early, prior)?.to, to)
      assert(!approach(r, { ...early, mask: 0 }, prior))
      assert(!approach(r, { ...early, x: early.x - 3 * dz, z: early.z + 3 * dx }, prior))
      assert(!approach(r, { ...actor, mask: 0 }, before))
      assert(!approach(r, actor, actor))
      assert(!approach(r, actor, { x: 24 * dx, z: 24 * dz }))
      assert(!approach(r, actor, { x: 0, z: 0 }))
    }
  }
  const rooms = field.rooms.map((r) => ({ areaKey: [6, 0, r.code.startsWith('s') ? 5 : 0] }))
  assert(isEntrance(rooms, 0))
  for (const [, , , , a, b] of field.spans) {
    assert.equal(isEntrance(rooms, a), field.rooms[a].code.startsWith('s'))
    assert.equal(isEntrance(rooms, b), field.rooms[b].code.startsWith('s'))
    if (!isEntrance(rooms, a) && !isEntrance(rooms, b)) corridors++
  }
  walks += field.spans.length
  for (const [x, z, u, v, a, b] of field.spans) {
    assert.equal(Math.hypot(u - x, v - z), 28)
    for (let k = 1; k < 28; k++) {
      assert.equal(api.locate(x + ((u - x) * k) / 28, z + ((v - z) * k) / 28), k < 14 ? a : b, String(seed))
    }
  }
  for (const [i, r] of field.rooms.entries()) {
    const key = r.code
    if (seen.has(key)) continue
    seen.add(key)
    const palette = materials(data)
    const ground = build(field, data, palette, api)
    const deck = relayDeck(ground)
    for (const [x, z, u, v, a, b] of field.spans) {
      if (a !== i && b !== i) continue
      if (!isEntrance(rooms, a) && !isEntrance(rooms, b)) {
        const hall = { ...field, hallOnly: true, spans: [[x, z, u, v, a, b]] }
        const geom = build(hall, { ...data, hallOnly: true }, palette, api)
        const floor = relayDeck(geom)
        for (let j = 1; j < 28; j++)
          assert(Number.isFinite(floor(x + ((u - x) * j) / 28, z + ((v - z) * j) / 28)))
        const move = relayDoors(hall, geom, palette)
        const panels = geom.children.filter((m) => m.userData.slidingDoor)
        assert.equal(panels.length, 2)
        move({ x: u, z: v }, 1, null, b)
        assert(panels[1].visible)
        move({ x: u, z: v }, 1)
        assert(!panels[1].visible)
      }
      for (const side of [-2, 0, 2])
        for (const h of [1, 3]) {
          const dx = (u - x) / 28,
            dz = (v - z) / 28
          const ray = new T.Raycaster(
            new T.Vector3(x - 4 * dx + side * dz, h, z - 4 * dz - side * dx),
            new T.Vector3(dx, 0, dz),
            0,
            36,
          )
          assert(!ray.intersectObject(ground, true).length, key + ' blocked')
        }
      for (let k = -5; k <= 28; k += 0.25) {
        const t = (a === i ? k : 28 - k) / 28
        assert(Number.isFinite(deck(x + (u - x) * t, z + (v - z) * t)), key + ' ' + k)
      }
    }
    {
      const move = relayDoors(field, ground, palette)
      const panels = ground.children.filter((m) => m.userData.slidingDoor)
      assert.equal(panels.length, 2 * field.spans.length)
      for (const panel of panels) {
        const { x, z } = panel.position
        move({ x: x + 2000, z }, 1)
        assert(panel.visible)
        assert.equal(panel.geometry.attributes.position.getY(2), Math.fround(-3.9))
        move({ x, z }, 0.2)
        assert(Math.abs(panel.geometry.attributes.position.getY(2)) < 0.001)
        move({ x, z }, 0.25)
        assert(!panel.visible)
        move({ x: x + 11, z }, 1)
        assert(!panel.visible)
        move({ x: x + 14, z }, 1)
        assert(panel.visible)
      }
    }
  }
}
console.log({ walks, corridors, profiles: seen.size })
