// Validate the compiled web scene including the shared floor/shore edge.
// Run after build.sh. --dump emits the optional local Blender inspection data.
import assert from 'node:assert/strict'
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs'
import { addSprings } from '../../web/valley/lake-springs.js'
import * as T from '../../web/valley/three.module.min.js'
import { materials, build } from '../../web/valley/terrain.js'
import { assemble } from '../../web/valley/assembly.js'
import { levels, recordsFor } from '../../web/valley/curated.js'
import { lakeSky } from '../../web/valley/lake-horizon.js'
import { shoreline } from '../../web/valley/lake-bend.js'
import { startPad, exitPad } from '../../web/valley/lake-route.js'
import { transform } from '../../web/valley/landscape.js'

const web = new URL('../../web/valley/', import.meta.url)
const data = JSON.parse(readFileSync(new URL('terrain.json', web)))
data.level = 'shore'
data.curated = true
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(readFileSync(new URL('field.wasm', web)))
const level = levels.find((l) => l.id === data.level)
const field = assemble(api, data.models, recordsFor(level), level.gap)
const palette = materials(data),
  ground = build(field, data, palette, api)
const ring = shoreline(field, transform)
const groups = {},
  floorEdges = new Map(),
  rockEdges = new Map()
const floor = ['pass1', 'step2', 'deco1', 'oas1', 'flo1']
let floorArea = 0,
  total = 0

function addEdge(map, a, b) {
  const key = String(a) + '/' + String(b)
  assert.ok(!map.has(key), 'Duplicate or reversed face at ' + key)
  map.set(key, [a, b])
}
for (const mesh of ground.children) {
  const name = Object.keys(palette).find((k) => palette[k] === mesh.material)
  const key = name.split('__')[0].replace(/^..._._/, '')
  if (floor.includes(key) || ['uf1', 'lake', 'rock1'].includes(key))
    assert.equal(mesh.material.side, T.FrontSide, 'Culling disabled for ' + key)
  const attrs = mesh.geometry.attributes
  const p = attrs.position.array
  for (const v of Object.values(attrs)) assert.ok(v.array.every(Number.isFinite), key)
  for (let i = 0; i < p.length; i += 9) {
    const x = p[i + 3] - p[i],
      y = p[i + 4] - p[i + 1],
      z = p[i + 5] - p[i + 2]
    const a = p[i + 6] - p[i],
      b = p[i + 7] - p[i + 1],
      c = p[i + 8] - p[i + 2]
    const area = Math.hypot(y * c - z * b, z * a - x * c, x * b - y * a) * 0.5
    assert.ok(area > 1e-8, 'Degenerate ' + key + ' at ' + i)
    if (key === 'lake' || key === 'uf1') assert.ok(z * a - x * c > 0, 'Inverted ' + key)
    if (floor.includes(key) || key === 'rock1') {
      const corners = [0, 3, 6].map((k) => p.slice(i + k, i + k + 3))
      const edges = key === 'rock1' ? rockEdges : floorEdges
      for (let k = 0; k < 3; k++) addEdge(edges, corners[k], corners[(k + 1) % 3])
      if (edges === floorEdges) {
        assert.ok(z * a - x * c > 0, 'Inverted ' + key)
        if (corners.every((v) => v[1] === 0)) floorArea += area
      }
    }
    total++
  }
  groups[key] = {
    name,
    ...Object.fromEntries(
      Object.entries(attrs)
        .filter(([k]) => k !== 'normal')
        .map(([k, v]) => [k, Array.from(v.array)]),
    ),
  }
}
// Every copy of a doorway vertex must use the same tile coordinates and
// baked light on the approach and the bridge, including intermediate splits.
const strip = groups.pass1
for (const [x, z, u, v] of field.spans) {
  const dx = (u - x) / level.gap,
    dz = (v - z) / level.gap
  for (const [a, b] of [
    [x, z],
    [u, v],
  ]) {
    const copies = new Map()
    for (let i = 0; i < strip.position.length; i += 3) {
      const sx = strip.position[i] - a,
        sz = strip.position[i + 2] - b
      if (Math.abs(dx * sx + dz * sz) > 1e-5 || Math.hypot(sx, sz) > 3.00001) continue
      const key = sx + ',' + sz
      const attrs = [...strip.uv.slice((i / 3) * 2, (i / 3) * 2 + 2), ...strip.color.slice(i, i + 3)]
      if (copies.has(key)) assert.deepEqual(attrs, copies.get(key), 'Path seam at ' + a + ',' + b)
      copies.set(key, attrs)
    }
    assert.ok(copies.size >= 2, 'Missing approach at ' + a + ',' + b)
  }
}
const outline = ring.reduce((area, [x, z], i) => {
  const [u, v] = ring[(i + 1) % ring.length]
  return area + (u * z - x * v) / 2
}, 0)
assert.ok(Math.abs(floorArea - outline) < 0.001, 'Floor differs from navigation perimeter')
const bottom = new Map()
for (const edges of [rockEdges, floorEdges]) {
  for (const [a, b] of edges.values()) {
    if (edges.has(String(b) + '/' + String(a))) continue
    assert.ok(edges === floorEdges && a[1] < -2 && b[1] < -2, 'Open edge at ' + a)
    assert.ok(!bottom.has(String(a)))
    bottom.set(String(a), String(b))
  }
}
const boundary = bottom.size
let p = bottom.keys().next().value
const first = p
do {
  assert.ok(bottom.has(p), 'Open underwater bank')
  const next = bottom.get(p)
  bottom.delete(p)
  p = next
} while (p !== first)
assert.equal(bottom.size, 0, 'Multiple underwater boundaries')
// A connected floor can still pinch out for a player with a finite radius.
// Sample the walking line in both directions and require ordered room handoffs.
const path = [
  [startPad.x, startPad.z],
  [2, -50],
  [-12, -62],
  [-29, -73],
  [-29, -115],
  [-17, -124],
  [-5, -130],
  [36, -130],
  [51, -126],
  [61, -137],
  [58, -153],
  [64, -159],
  [93, -159],
  [107, -153],
  [115, -151],
  [exitPad.x, exitPad.z],
]
for (const route of [path, [...path].reverse()]) {
  const seen = []
  for (let i = 1; i < route.length; ++i) {
    const [x, z] = route[i - 1],
      [u, v] = route[i]
    const n = Math.ceil(Math.hypot(u - x, v - z) / 0.125)
    for (let j = 0; j <= n; ++j) {
      const a = x + ((u - x) * j) / n,
        b = z + ((v - z) * j) / n
      const id = api.footprint_room(a, b, 0.53)
      assert.ok(id >= 0, 'Blocked walking line at ' + a + ', ' + b)
      if (id !== seen.at(-1)) seen.push(id)
    }
  }
  const rooms = field.rooms.map((_, i) => i)
  assert.deepEqual(seen, route === path ? rooms : rooms.reverse())
}
for (const role of ['start', 'exit']) assert.ok(Object.keys(data.pads[role]).length, role + ' pad missing')
assert.equal(api.locate(startPad.x, startPad.z), 0)
assert.equal(api.locate(exitPad.x, exitPad.z), field.rooms.length - 1)
console.log({ total, floorArea, outline, boundary, closedRockFaces: rockEdges.size / 3 })

// Check the effects separately. The static Blender export has no particle pass.
const effects = new T.Group()
const advance = addSprings(T, effects)
const [sheet, spray, ripples] = effects.children
advance(0)
const sample = spray.instanceMatrix.array.slice()
advance(0.1)
assert.notDeepEqual(sample, spray.instanceMatrix.array)
const down = new T.Raycaster()
const position = sheet.geometry.attributes.position
const rockMaterial = Object.entries(palette).find(([key]) => key.includes('_rock1__'))[1]
for (let i = 0; i < position.count; i++) {
  const t = sheet.geometry.attributes.uv.getY(i) % 3
  if (t !== 0 && t !== 1) continue
  down.set(new T.Vector3(position.getX(i), 60, position.getZ(i)), new T.Vector3(0, -1, 0))
  const hit = down.intersectObjects(ground.children, false)[0]
  if (t === 0)
    assert.ok(
      hit.object.material === rockMaterial && hit.point.y >= position.getY(i),
      'Detached spring at ' + i,
    )
  else assert.ok(hit.object.material === palette.lake, 'Dry waterfall landing at ' + i)
}
assert.ok(ripples.instanceMatrix.array.every(Number.isFinite))
if (process.argv.includes('--dump')) {
  const output = new URL('../../build/field-studies/lake/', import.meta.url)
  mkdirSync(output, { recursive: true })
  const { width, height, data: raw } = palette.lake.lightMap.image
  data.textures.lake = data.textures[data.water]
  data.textures.shade = [width, height, Buffer.from(raw).toString('base64')]
  const scene = {
    horizon: data.horizon,
    sky: lakeSky(),
    groups,
    textures: data.textures,
    spans: field.spans,
    ring,
    startPad,
    exitPad,
  }
  writeFileSync(new URL('scene.json', output), JSON.stringify(scene))
}

if (process.argv.includes('--camera')) {
  const { followField } = await import('../../web/valley/lake-camera.js')
  const camera = new T.PerspectiveCamera(44, 1.777, 0.4, 500)
  const controls = followField(ground, palette)
  const focus = new T.Vector3()
  const rocks = ground.children.filter((m) => m.material === rockMaterial)
  const ray = new T.Raycaster()
  const dir = new T.Vector3(),
    hits = []
  let worst = 99,
    loc,
    warnings = [],
    total = 0,
    adjusted = 0
  for (let i = 0; i < ring.length; i++) {
    const [x, z] = ring[i],
      [u, v] = ring[(i + 1) % ring.length]
    const n = Math.ceil(Math.hypot(u - x, v - z) / 2.5)
    for (let j = 0; j < n; j++) {
      const a = x + ((u - x) * j) / n,
        b = z + ((v - z) * j) / n
      focus.set(a, 1.15, b)
      for (const pitch of [0.12, 0.19635, 0.39, 0.7]) {
        for (let angle = 0; angle < 360; angle += 10) {
          const yaw = (angle * Math.PI) / 180
          const reach = (26 * Math.cos(pitch)) / Math.cos(0.19635)
          camera.position.set(
            a - reach * Math.sin(yaw),
            1.15 + reach * Math.tan(pitch),
            b + reach * Math.cos(yaw),
          )
          controls(camera, focus, 0)
          total++
          const dist = camera.position.distanceTo(focus)
          if (dist < 26) adjusted++
          if (dist < worst) {
            worst = dist
            loc = [a, b, angle, pitch]
          }
          // Independently trace 3 heights from the camera to the explorer.
          for (const h of [0.25, 0.92, 1.65]) {
            const target = new T.Vector3(a, h, b)
            dir.subVectors(target, camera.position)
            ray.far = dir.length()
            ray.set(camera.position, dir.normalize())
            hits.length = 0
            ray.intersectObjects(rocks, false, hits)
            if (hits.length) warnings.push([a, b, angle, pitch, dist, h, hits[0].distance])
          }
        }
      }
    }
  }
  console.log({ total, adjusted, minimumDistance: worst, loc })
  assert.equal(warnings.length, 0, 'Rock occlusions ' + JSON.stringify(warnings.slice(0, 4)))
}
