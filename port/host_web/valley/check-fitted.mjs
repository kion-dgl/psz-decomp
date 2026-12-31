import { relayDeck } from '../../web/valley/relay.js'
// Test the built geometry, including accidental second draws by material.
import { readFileSync } from 'node:fs'
import assert from 'node:assert/strict'
import * as T from '../../web/valley/three.module.min.js'
import { assemble } from '../../web/valley/assembly.js'
import { materials, build } from '../../web/valley/terrain.js'
import { levels, recordsFor } from '../../web/valley/curated.js'
import { followField } from '../../web/valley/lake-camera.js'

const file = (name) => readFileSync(new URL('../../web/valley/' + name, import.meta.url))
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(file('field.wasm'))
const cross = ([x, z], [u, v], [a, b]) => (u - x) * (b - z) - (v - z) * (a - x)
// Rendered triangles are wound upward. A separating edge may touch its
// neighbor, but the interiors must be disjoint.
function separated(a, b) {
  return a.some((p, i) => b.every((q) => cross(p, a[(i + 1) % 3], q) >= -1e-6))
}
for (const level of levels.filter((l) => ['pass', 'relay'].includes(l.id))) {
  const data = JSON.parse(file(level.stage + '.json'))
  Object.assign(data, { curated: true, level: level.id, path: level.path })
  const field = assemble(api, data.models, recordsFor(level), level.gap)
  const palette = materials(data),
    ground = build(field, data, palette, api)
  let expected = field.spans.length * 6 * level.gap
  for (const {
    m: { tri },
  } of field.rooms)
    for (let i = 0; i < tri.length; i += 6)
      expected += Math.abs(cross(...[0, 2, 4].map((k) => tri.slice(i + k, i + k + 2)))) / 2
  const faces = []
  let area = 0
  for (const mesh of ground.children) {
    const pos = mesh.geometry.attributes.position.array
    for (let i = 0; i < pos.length; i += 9) {
      if (pos[i + 1] !== 0 || pos[i + 4] !== 0 || pos[i + 7] !== 0) continue
      const f = [0, 3, 6].map((k) => [pos[i + k], pos[i + k + 2]])
      const size = -cross(...f) / 2
      assert.ok(size > 0, 'Inverted or degenerate floor ' + JSON.stringify(f))
      for (const other of faces)
        assert.ok(separated(f, other) || separated(other, f), 'Floor overlap at ' + f[0])
      faces.push(f)
      area += size
    }
  }
  if (level.id === 'pass')
    assert.ok(Math.abs(expected - area) < 0.01, 'Floor coverage ' + area + ' expected ' + expected)
  else {
    // The authored Arca platforms have steps, recesses and extended lips
    // beyond the room cut. Check the actual support at every walkable sample.
    const deck = relayDeck(ground)
    for (const r of field.rooms)
      for (let x = r.x - 28; x <= r.x + 28; x += 0.5)
        for (let z = r.z - 28; z <= r.z + 28; z += 0.5) {
          if (api.locate(x, z) >= 0) assert.ok(Number.isFinite(deck(x, z)), 'Missing deck at ' + [x, z])
        }
    for (const [x, z, u, v] of field.spans) {
      const dx = (u - x) / level.gap,
        dz = (v - z) / level.gap
      for (let w = -3; w <= 3; w += 0.5)
        for (let t = 0; t <= level.gap; t += 0.25) {
          const a = x + t * dx - w * dz,
            b = z + t * dz + w * dx
          assert.ok(Number.isFinite(deck(a, b)), 'Missing link at ' + [a, b])
        }
    }
  }
  const camera = new T.PerspectiveCamera(44, 16 / 9, 0.4, 500)
  const follow = followField(ground, palette, level.id)
  const ray = new T.Raycaster(),
    aim = new T.Vector3(),
    direction = new T.Vector3()
  // Check all portals, even on side branches the flythrough skips.
  let views = 0
  for (const [x, z, u, v] of field.spans) {
    const dx = (u - x) / level.gap,
      dz = (v - z) / level.gap
    for (const offset of [-2, 0, 2]) {
      ray.set(
        new T.Vector3(x - 2 * dx + offset * dz, 1.25, z - 2 * dz - offset * dx),
        new T.Vector3(dx, 0, dz),
      )
      ray.far = level.gap + 4
      assert.equal(ray.intersectObjects(ground.children, false).length, 0, 'Blocked doorway ' + x + ',' + z)
    }
    for (const t of [0, 0.5, 1])
      for (const angle of Array.from({ length: 12 }, (_, i) => (i * Math.PI) / 6)) {
        aim.set(x + (u - x) * t, 1.15, z + (v - z) * t)
        camera.position.set(aim.x + Math.sin(angle) * 18, 5, aim.z + Math.cos(angle) * 18)
        follow(camera, aim, 0)
        direction.subVectors(aim, camera.position)
        ray.far = direction.length()
        ray.set(camera.position, direction.normalize())
        assert.equal(
          ray.intersectObjects(ground.children, false).length,
          0,
          'Obstructed view ' + aim.toArray(),
        )
        views++
      }
  }
  console.log(level.name, { faces: faces.length, area, views })
}
