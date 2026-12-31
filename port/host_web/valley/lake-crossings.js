import { banks, shoreline } from './lake-bend.js'
import { transform } from './landscape.js'

// The four crossings in Lake Bend use the same six-unit-wide pass1
// texture. Each room originally had its own UV orientation and baked
// doorway shadows. Project one strip through each pair in world space.
export function lakeCrossings(field, data, vertex) {
  const sun = [0.84, 0.68, 0.42]
  const bank = Object.keys(data.textures).find((key) => key.includes('_step2__'))
  const meshes = new Map()
  for (const room of field.rooms) {
    const mesh = room.m.mesh
    meshes.set(room, { ...mesh, [data.path]: mesh[data.path].slice() })
  }
  for (const [x, z, u, v, i, j] of field.spans) {
    const length = Math.hypot(u - x, v - z)
    const dx = (u - x) / length,
      dz = (v - z) / length
    function along(a, b) {
      return (a - x) * dx + (b - z) * dz
    }
    function across(a, b) {
      return (a - x) * dz - (b - z) * dx
    }
    function uv(a, b) {
      return [0.5 + across(a, b) / 6, along(a, b) / 6]
    }

    function approach(room, offset) {
      const mesh = meshes.get(room)
      const path = mesh[data.path]
      const ends = new Map()
      for (let k = 0; k < path.length; k += 7) {
        const [a, b] = transform(room, path[k], path[k + 1])
        const w = across(a, b),
          depth = Math.abs(along(a, b) - offset)
        // The longest approach reaches 16.46 units into its room, with
        // slight variance at the flared mouth. Exclude the distant exit.
        if (Math.abs(w) > 3.05 || depth > 17) continue
        const [s, t] = uv(a, b)
        path[k + 2] = s
        path[k + 3] = t
        if (depth < 0.001) {
          path.splice(k + 4, 3, ...sun)
          ends.set(w, [a, b])
        }
      }
      if (!ends.has(-3) || !ends.has(3)) throw Error('Incomplete Lake Bend path in ' + room.code)

      // Flattening the original shore left submerged steps coplanar with
      // five of the eight path ends. Drop only fully covered triangles.
      const steps = mesh[bank]
      const kept = []
      for (let k = 0; k < steps.length; k += 21) {
        const underPath = [0, 7, 14].every((index) => {
          const [a, b] = transform(room, steps[k + index], steps[k + index + 1])
          return Math.abs(across(a, b)) <= 3 && Math.abs(along(a, b) - offset) < 2
        })
        if (!underPath) kept.push(...steps.slice(k, k + 21))
      }
      mesh[bank] = kept
      return [...ends.values()].sort((a, b) => across(...a) - across(...b))
    }
    // The baked triangles split some lips in two. Keep each split vertex
    // to avoid a T-junction between the original path and the infill.
    const ring = [...approach(field.rooms[i], 0), ...approach(field.rooms[j], length).reverse()]
    const center = [(x + u) / 2, (z + v) / 2]
    for (let k = 0; k < ring.length; k++) {
      for (const [a, b] of [center, ring[(k + 1) % ring.length], ring[k]]) {
        vertex(data.path, [a, 0, b], uv(a, b), sun)
      }
    }
  }
  return meshes
}

// Floor cutaways were baked in a different coordinate precision from
// collision. Project only the narrow rounding band onto the exact outline.
// Keep intermediate edge splits so every bank edge has one matching floor edge.
export function lakeFloor(field, data, vertex) {
  const ring = shoreline(field, transform)
  const cuts = ring.map(() => new Map())
  function fit(x, z) {
    for (let i = 0; i < ring.length; i++) {
      const a = ring[i],
        b = ring[(i + 1) % ring.length]
      const dx = b[0] - a[0],
        dz = b[1] - a[1]
      const t = Math.min(1, Math.max(0, ((x - a[0]) * dx + (z - a[1]) * dz) / (dx * dx + dz * dz)))
      const u = a[0] + t * dx,
        v = a[1] + t * dz
      if (Math.hypot(u - x, v - z) > 0.006) continue
      if (Math.hypot(u - a[0], v - a[1]) < 0.02) return { p: a }
      if (Math.hypot(u - b[0], v - b[1]) < 0.02) return { p: b }
      return { p: [u, v], cut: cuts[i], t }
    }
    return { p: [x, z] }
  }
  const meshes = lakeCrossings(field, data, vertex)
  for (const [room, mesh] of meshes) {
    for (const [key, v] of Object.entries(mesh)) {
      for (let k = 0; k < v.length; k += 21) {
        const corners = [k, k + 7, k + 14].map((i) => fit(...transform(room, v[i], v[i + 1])))
        const [a, b, c] = corners.map((q) => q.p)
        const area = (b[1] - a[1]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[1] - a[1])
        if (Math.abs(area) < 2e-7) continue
        for (const j of area > 0 ? [0, 1, 2] : [0, 2, 1]) {
          const { p, cut, t } = corners[j]
          cut?.set(t, p)
          const i = k + j * 7
          vertex(key, [p[0], 0, p[1]], v.slice(i + 2, i + 4), v.slice(i + 4, i + 7))
        }
      }
    }
  }
  banks(field, transform, vertex, ring, cuts)
}
