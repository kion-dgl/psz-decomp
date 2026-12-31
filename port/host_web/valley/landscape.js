import { frostForest } from './frost.js'
import { relayHall } from './relay.js'
import { poolBed } from './lake-springs.js'
import { addPads } from './lake-route.js'
import { outcrops, talus } from './lake-rocks.js'
import { shorelinePlants, grovesAtLake } from './lake-bend.js'
import { horizonHeight, horizonTint } from './lake-horizon.js'

// Room planes use XZ. The optional fourth coefficient limits doorway height.
function distance([a, b, c, h = 0], p) {
  return a * p[0] + b * p[2] + c + h * p[1]
}
function intersects(poly, planes) {
  return planes.every((plane) => poly.some((p) => distance(plane, p) > 0))
}
// Clip in world space while interpolating height, UV and baked vertex lighting.
export function clip(poly, plane, sign = 1) {
  const result = []
  let prev = poly[poly.length - 1]
  let f = sign * distance(plane, prev)
  for (const next of poly) {
    const g = sign * distance(plane, next)
    if (f < 0 !== g < 0) {
      const t = f / (f - g)
      result.push(prev.map((v, k) => v + (next[k] - v) * t))
    }
    if (g >= 0) result.push(next)
    prev = next
    f = g
  }
  return result
}

// Keep the outside fragments of a convex cut. Test bounds first so distant
// faces keep their original triangulation.
function carve(poly, planes) {
  if (!intersects(poly, planes)) return [poly]
  const parts = []
  for (const plane of planes) {
    const outside = clip(poly, plane, -1)
    if (outside.length >= 3) parts.push(outside)
    poly = clip(poly, plane)
    if (poly.length < 3) break
  }
  return parts
}

export function transform(room, x, z) {
  for (let k = 0; k < room.turn; k++) [x, z] = [-z, x]
  return [room.x + x, room.z + z]
}

// Scenery arrives as unindexed triangles. Rejoin coincident corners across
// UV seams before deciding whether a prop survives a room or doorway cut.
function wholeProps(verts, room, cell, corridors, api, vertex, key) {
  const groups = new Map(),
    corners = new Map()
  for (let k = 0; k < verts.length; k += 24) {
    const face = [],
      ids = []
    for (let i = k; i < k + 24; i += 8) {
      const [x, z] = transform(room, verts[i], verts[i + 2])
      face.push([x, verts[i + 1] - 0.045, z, ...verts.slice(i + 3, i + 8)])
      ids.push(verts.slice(i, i + 3).join(','))
    }
    const adjacent = new Set(ids.map((id) => corners.get(id)).filter(Boolean))
    const group = adjacent.values().next().value || { ids: [], faces: [] }
    for (const other of adjacent) {
      if (other === group) continue
      for (const id of other.ids) {
        corners.set(id, group)
        group.ids.push(id)
      }
      group.faces.push(...other.faces)
      groups.delete(other)
    }
    for (const id of ids) {
      corners.set(id, group)
      group.ids.push(id)
    }
    group.faces.push(face)
    groups.set(group, group.faces)
  }
  for (const faces of groups.values()) {
    if (
      faces.some(
        (face) =>
          cell.some(([a, b, c]) => face.some((p) => a * p[0] + b * p[2] + c < 0)) ||
          corridors.some((cut) => intersects(face, cut)) ||
          (api && obstructs(face, api)),
      )
    )
      continue
    for (const face of faces) for (const v of face) vertex(key, v.slice(0, 3), v.slice(3, 5), v.slice(5))
  }
}

function obstructs([a, b, c], api) {
  const y = (a[1] + b[1] + c[1]) / 3
  return y > 0 && y < 4 && api.locate((a[0] + b[0] + c[0]) / 3, (a[2] + b[2] + c[2]) / 3) >= 0
}

// Close only newly exposed ground edges. Project UVs down the side,
// darkening the bottom where it meets the water or foundation.
function closeCuts(poly, planes, key, base, vertex) {
  for (let i = 0; i < poly.length; i++) {
    const p = poly[i],
      q = poly[(i + 1) % poly.length]
    const length = Math.hypot(q[0] - p[0], q[2] - p[2])
    if (length < 0.001 || Math.min(p[1], q[1]) <= base) continue
    if (!planes.some(([a, b, c]) => [p, q].every((v) => Math.abs(a * v[0] + b * v[2] + c) < 1e-5))) continue
    for (const [v, low] of [
      [p, false],
      [q, false],
      [p, true],
      [p, true],
      [q, false],
      [q, true],
    ]) {
      vertex(
        key,
        [v[0], low ? base : v[1], v[2]],
        [v === p ? 0 : length / 6, low ? (v[1] - base) / 6 : 0],
        v.slice(5).map((n) => n * (low ? 0.35 : 0.82)),
      )
    }
  }
}

export function landscape(field, data, vertex, api) {
  if (data.level === 'relay') return relayHall(field, data, vertex, transform, clip, carve)
  if (data.level === 'shore') {
    const sampleBed = basin(field, data, vertex)
    outcrops(field, vertex)
    addPads(data, vertex)
    shorelinePlants(field, transform, vertex, api)
    grovesAtLake(data, vertex, sampleBed)
    return
  }
  if (data.level === 'pass') frostForest(field, data, vertex, api, transform)
  const corridors = field.spans.map(([x, z, u, v]) => {
    const width = data.stage === '01a' ? 14 : 4.5
    const w = x === u ? width : 3,
      h = z === v ? width : 3
    return [
      [1, 0, w - Math.min(x, u)],
      [-1, 0, w + Math.max(x, u)],
      [0, 1, h - Math.min(z, v)],
      [0, -1, h + Math.max(z, v)],
      ...(data.curated
        ? [
            [0, 0, 1.5, 1],
            [0, 0, 6, -1],
          ]
        : []),
    ]
  })
  for (const room of field.rooms) {
    // Connected rooms meet across the doorway, even with offset origins.
    // Use the centre bisector only for unrelated neighbors.
    const cell = field.rooms
      .filter((r) => r !== room)
      .map((r) => {
        const i = field.rooms.indexOf(room),
          j = field.rooms.indexOf(r)
        const span = field.spans.find((s) => (s[4] === i && s[5] === j) || (s[4] === j && s[5] === i))
        if (span) {
          const [x, z, u, v, from] = span,
            sign = from === i ? 1 : -1
          const dx = sign * (x - u),
            dz = sign * (z - v)
          return [dx, dz, -0.5 * (dx * (x + u) + dz * (z + v))]
        }
        const a = room.x - r.x,
          b = room.z - r.z
        return [a, b, -0.5 * (a * (room.x + r.x) + b * (room.z + r.z))]
      })
    const localCuts = corridors.filter((_, idx) =>
      field.spans[idx].slice(4).includes(field.rooms.indexOf(room)),
    )
    for (const [key, verts] of Object.entries(room.m.scenery)) {
      const material = key.split('__')[0].slice(6)
      if (data.level === 'pass' && !material.startsWith('lamp')) continue
      if (
        data.curated &&
        /^(reaf|tree|lamp|moss|etc|light|apole|saku|asaku|bsak|ebsak|zbsak|akusa|table|earth)/.test(
          material,
        )
      ) {
        // Sink the pole foot into the shared snowfield, including lamps
        // originally placed on the raised start and end platforms.
        const emit =
          data.level === 'pass'
            ? (material, p, uv, c) => vertex(material, [p[0], p[1] < 0 ? -1.55 : p[1], p[2]], uv, c)
            : vertex
        wholeProps(verts, room, cell, corridors, api, emit, key)
        continue
      }
      for (let k = 0; k < verts.length; k += 24) {
        let face = []
        for (let i = k; i < k + 24; i += 8) {
          const [x, z] = transform(room, verts[i], verts[i + 2])
          face.push([x, verts[i + 1] - 0.045, z, ...verts.slice(i + 3, i + 8)])
        }
        if (api && data.stage !== '01a' && obstructs(face, api)) continue
        // Avoid exposing slices through leaf cards where two shells meet.
        if (key.includes('reaf') && cell.some(([a, b, c]) => face.some((v) => a * v[0] + b * v[2] + c < 0)))
          continue
        for (const plane of cell) {
          face = clip(face, plane)
          if (face.length < 3) break
        }
        if (face.length < 3) continue
        // Subdivide tall cliff faces before tapering the exposed ends into
        // the bank. Keep the original height and UVs away from a cut.
        let pieces = [face]
        if (key.includes('rock') && face.some((v) => v[1] > 0)) {
          for (const [a, b, c] of cell) {
            const width = 10 * Math.hypot(a, b)
            const cut = [a, b, c - width]
            if (face.every((v) => a * v[0] + b * v[2] + c >= width)) continue
            const next = []
            for (const poly of pieces) {
              const inside = clip(poly, cut),
                edge = clip(poly, cut, -1)
              if (inside.length >= 3) next.push(inside)
              if (edge.length >= 3)
                next.push(
                  edge.map((v) => {
                    const t = Math.max(0, Math.min(1, (a * v[0] + b * v[2] + c) / width))
                    const h = Math.min(v[1], (v[1] + 2.2) * t - 2.2)
                    return [v[0], h, ...v.slice(2)]
                  }),
                )
            }
            pieces = next
          }
        }
        const sides = data.curated && /^(step|oas|yuka|snow|tile|byuk|eyuk|ayuk)/.test(material)
        const planes = sides
          ? cell.filter(([a, b, c]) => face.some((v) => Math.abs(a * v[0] + b * v[2] + c) < 1e-5))
          : []
        if (sides) for (const cut of localCuts) if (intersects(face, cut)) planes.push(...cut.slice(0, 4))
        for (const cut of corridors) pieces = pieces.flatMap((poly) => carve(poly, cut))
        for (const poly of pieces) {
          if (planes.length)
            closeCuts(
              poly,
              planes,
              key,
              { '01a': -2.3, '03a': -4, '06b': -6.6, '07a': -3 }[data.stage] ?? -2,
              vertex,
            )
          for (let i = 2; i < poly.length; i++)
            for (const v of [poly[0], poly[i - 1], poly[i]])
              vertex(key, v.slice(0, 3), v.slice(3, 5), v.slice(5))
        }
      }
    }
  }
  if (data.level === 'pass') return
  if (!data.stage || data.stage === '01a') basin(field, data, vertex)
  else foundation(field, data, vertex)
}

// One continuous outer ground surface. A low strip along connected paths
// leaves room for the original shores. Distant gaps rise into the valley rim.
function basin(field, data, vertex) {
  const xs = field.rooms.map((r) => r.x),
    zs = field.rooms.map((r) => r.z)
  const minX = Math.min(...xs) - 68,
    maxX = Math.max(...xs) + 68
  const minZ = Math.min(...zs) - 68,
    maxZ = Math.max(...zs) + 68
  const soil = Object.keys(data.textures).find((key) => key.includes('_uf1_'))
  const lake = data.level === 'shore'
  const samples = []
  for (const r of field.rooms) {
    samples.push([r.x, r.z, r.m.wet])
    for (const ring of r.m.rings) {
      for (let i = 1; i < ring.length; i++) {
        const [x, z] = ring[i - 1],
          [u, v] = ring[i]
        const n = Math.ceil(Math.hypot(u - x, v - z) / 6)
        for (let j = 0; j < n; j++)
          samples.push([...transform(r, x + ((u - x) * j) / n, z + ((v - z) * j) / n), r.m.wet])
      }
    }
  }
  for (const [x, z, u, v, from, to] of field.spans) {
    const count = Math.ceil(Math.hypot(x - u, z - v) / 4)
    for (let j = 0; j <= count; j++) {
      const t = j / count
      const wet = field.rooms[from].m.wet,
        other = field.rooms[to].m.wet
      if (wet !== other && Math.abs(t - 0.5) * count < 1) continue
      samples.push([x + (u - x) * t, z + (v - z) * t, t < 0.5 ? wet : other])
    }
  }
  function point(x, z) {
    let wet = 1e8,
      dry = 1e8
    for (const sample of samples) {
      const a = sample[0],
        b = sample[1],
        lake = sample[2]
      const dist = (a - x) ** 2 + (b - z) ** 2
      if (lake) wet = Math.min(wet, dist)
      else dry = Math.min(dry, dist)
    }
    wet = Math.sqrt(wet)
    dry = Math.sqrt(dry)
    const d = Math.min(wet, dry)
    const noise = Math.sin(x * 0.18 + z * 0.07) + Math.cos(z * 0.21 - x * 0.14)
    // At mixed joins grade the lake bed up to dry ground before the midpoint.
    // All wet rooms share one elevation, including connected pools.
    const margin = dry - wet + noise * 1.9
    const t = Math.min(1, Math.max(0, (margin + 1) / 7))
    // Keep the generated bed under the original dry terrain except at the
    // raised sandy lip. Its taper hides the old straight edge of that terrain.
    const lip = Math.max(0, 1 - Math.abs(margin + 1) / 10)
    const bed = -1.91 + lip * (1.17 + 0.16 * noise) - 1.9 * t * t * (3 - 2 * t)
    const base = Math.max(bed, Math.min(1, (d - 22) * 0.65 + noise))
    const h = lake
      ? horizonHeight(x, z, d, talus(x, z, d, base, noise), noise)
      : base + Math.max(0, d - 32 + noise * 3) * 0.48
    return [x, lake ? poolBed(x, z, h) : h, z]
  }
  const stride = lake ? 2 : 3
  let last = []
  for (let z = minZ; z <= maxZ; z += stride) {
    const row = []
    for (let x = minX; x <= maxX; x += stride) {
      const i = row.length,
        p = point(x, z)
      row.push(p)
      if (!i || !last.length) continue
      const a = last[i - 1],
        b = last[i],
        c = row[i - 1]
      // Intersect water with the same triangles used by the ground.
      for (const tri of [
        [a, c, b],
        [b, c, p],
      ]) {
        const level = -2,
          pool = []
        let prev = tri[2]
        for (const curr of tri) {
          if (prev[1] < level !== curr[1] < level) {
            const f = (level - prev[1]) / (curr[1] - prev[1])
            pool.push([prev[0] + f * (curr[0] - prev[0]), prev[2] + f * (curr[2] - prev[2])])
          }
          if (curr[1] < level) pool.push([curr[0], curr[2]])
          prev = curr
        }
        for (let k = 2; k < pool.length; k++)
          for (const [u, w] of [pool[0], pool[k - 1], pool[k]])
            vertex('lake', [u, level, w], [u / 10, -w / 10], [0.34, 0.78, 0.84])
      }
      for (const v of [a, c, b, b, c, p]) {
        const [u, h, w] = v
        const shade = 0.5 + 0.5 * Math.sin(u * 0.28) * Math.cos(w * 0.41)
        const tint =
          lake && h > 1
            ? horizonTint(u, w, h)
            : h > 2
              ? [0.45, 0.23, 0.13]
              : h < -0.5
                ? [0.42 + 0.25 * shade, 0.32 + 0.18 * shade, 0.16 + 0.1 * shade]
                : [0.56, 0.51, 0.2]
        const relief = lake ? Math.max(0, h - 1) : 0
        vertex(soil, v, [(u + relief * 0.65) / 10, (w + relief * 0.8) / 10], tint)
      }
    }
    last = row
  }
  return point
}

// Fill uncovered terrain below the stage's original scenery with a matching
// material. Ozette has water under the timber decks in both halves.
function foundation(field, data, vertex) {
  if (data.stage.startsWith('07')) return
  const stage = data.stage
  const wet = stage.startsWith('02')
  const key = wet ? 'lake' : data.path
  const h =
    { '01b': -12, '02a': -3.15, '02b': -0.9, '03a': -4, '03b': -4, '04a': -15, '05a': -12, '05b': -12 }[
      stage
    ] ?? -22
  const xs = field.rooms.map((r) => r.x),
    zs = field.rooms.map((r) => r.z)
  const l = Math.min(...xs) - 90,
    r = Math.max(...xs) + 90,
    t = Math.min(...zs) - 90,
    b = Math.max(...zs) + 90
  const color = wet
    ? [0.72, 0.78, 0.76]
    : stage.startsWith('03')
      ? [0.64, 0.71, 0.8]
      : stage === '07b'
        ? [0.65, 0.55, 0.5]
        : [0.12, 0.1, 0.12]
  for (const [x, z] of [
    [l, t],
    [l, b],
    [r, t],
    [r, t],
    [l, b],
    [r, b],
  ])
    vertex(key, [x, h, z], [x / 12, z / 12], color)
}
