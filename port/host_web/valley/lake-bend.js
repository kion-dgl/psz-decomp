// Lake Bend is one island. Join its five clockwise footprints into one
// perimeter before fitting any shoreline. The doorway planes are internal
// edges and must not emit any wall, above or below the water.
export function shoreline(field, transform) {
  const edges = new Map()
  const doors = new Map()
  for (const [x, z, u, v] of field.spans) {
    const d = Math.hypot(u - x, v - z),
      nx = (3 * (z - v)) / d,
      nz = (3 * (u - x)) / d
    const a = [x + nx, z + nz],
      b = [x - nx, z - nz],
      c = [u + nx, v + nz],
      e = [u - nx, v - nz]
    doors.set(String(a), c)
    doors.set(String(e), b)
  }
  for (const r of field.rooms) {
    const ring = r.m.rings[0].map(([x, z]) => transform(r, x, z))
    for (let i = 1; i < ring.length; i++) {
      const a = ring[i - 1],
        b = ring[i]
      edges.set(String(a), doors.get(String(a)) ?? b)
    }
  }
  const start = [...edges.values()][0],
    loop = []
  let p = start
  while (edges.size) {
    if (!edges.has(String(p))) throw Error('Open Lake Bend shoreline')
    loop.push(p)
    const next = edges.get(String(p))
    edges.delete(String(p))
    p = next
  }
  if (String(p) !== String(start)) throw Error('Disconnected Lake Bend shoreline')
  return loop
}

export function banks(field, transform, vertex, ring, cuts) {
  const key = Object.keys(field.rooms[0].m.scenery).find((k) => k.includes('_step2_'))
  const shades = new Map()
  for (const room of field.rooms) {
    const vs = room.m.scenery[key]
    for (let i = 0; i < vs.length; i += 8) {
      if (vs[i + 1] || vs[i + 4] !== 0.5) continue
      const [x, z] = transform(room, vs[i], vs[i + 2])
      shades.set([x.toFixed(1), z.toFixed(1)].join(), vs.slice(i + 5, i + 8))
    }
  }
  // Lift the original gate shadows where the path continues into a crossing.
  for (const [x, z, u, v] of field.spans) {
    const gap = Math.hypot(u - x, v - z)
    for (const [a, b] of [
      [x, z],
      [u, v],
    ])
      for (const side of [-3, 3]) {
        const sx = a + (side * (z - v)) / gap,
          sz = b + (side * (u - x)) / gap
        shades.set([sx.toFixed(1), sz.toFixed(1)].join(), [0.84, 0.68, 0.42])
      }
  }
  // Offset intersecting edge lines together so bends share a bottom vertex.
  // Repeat a whole number of texture tiles all the way around the island.
  const sides = ring.map(([x, z], i) => {
    const [u, v] = ring[(i + 1) % ring.length],
      len = Math.hypot(u - x, v - z)
    return { nx: (z - v) / len, nz: (u - x) / len, len }
  })
  const length = sides.reduce((n, s) => n + s.len, 0)
  const rate = Math.round(length / 11) / length
  const rim = ring.map(([x, z], i) => {
    const a = sides[(i + sides.length - 1) % sides.length],
      b = sides[i]
    const scale = 0.96 / Math.max(0.6, 1 + a.nx * b.nx + a.nz * b.nz)
    const top = [x, 0, z],
      bottom = [x + (a.nx + b.nx) * scale, -2.12, z + (a.nz + b.nz) * scale]
    const light = shades.get([x.toFixed(1), z.toFixed(1)].join()) ?? [0.84, 0.68, 0.42]
    return { top, bottom, light }
  })
  let u = 0
  for (let i = 0; i < ring.length; i++) {
    const end = u + rate * sides[i].len
    const a = rim[i],
      b = rim[(i + 1) % ring.length]
    const upper = (p, t) => vertex(key, p.top, [t, 0.5], p.light)
    const lower = (p, t) => vertex(key, p.bottom, [t, 0.00732], [0.49, 0.83, 0.84])
    let prev = a,
      start = u
    function segment(next, at) {
      upper(prev, start)
      lower(prev, start)
      upper(next, at)
      upper(next, at)
      lower(prev, start)
      lower(next, at)
      prev = next
      start = at
    }
    for (const [t, [x, z]] of [...cuts[i]].sort(([a], [b]) => a - b)) {
      const lerp = (a, b) => a.map((v, j) => v + t * (b[j] - v))
      segment(
        { top: [x, 0, z], bottom: lerp(a.bottom, b.bottom), light: lerp(a.light, b.light) },
        u + t * (end - u),
      )
    }
    segment(b, end)
    u = end
  }
}

// Retain the planted grass tufts and scrub on the room floors. Larger
// cards belonged to separate backdrop shells and need new anchor points.
export function shorelinePlants(field, transform, vertex, api) {
  for (const r of field.rooms) {
    for (const [key, v] of Object.entries(r.m.scenery)) {
      if (!key.includes('reaf')) continue
      for (let i = 0; i < v.length; i += 48) {
        const card = []
        for (let j = i; j < i + 48; j += 8) {
          const [x, z] = transform(r, v[j], v[j + 2])
          card.push([x, v[j + 1], z, ...v.slice(j + 3, j + 8)])
        }
        if (card.some(([x, y, z]) => y > 1.4 || api.locate(x, z) < 0)) continue
        for (const p of card) vertex(key, p.slice(0, 3), p.slice(3, 5), p.slice(5))
      }
    }
  }
}

// Keep groves on the far side of the water, with clear sight lines
// between them. Each entry is a rooted group [x, z, height, bearing].
const groves = [
  [-35, 23, 6, 20],
  [-37, 9, 4, 8],
  [15, 37, 6, 130],
  [39, -1, 5, 5],
  [-47, -29, 7, 42],
  [31, -45, 6, 144],
  [35, -59, 4, 67],
  [-53, -93, 6, 80],
  [-61, -133, 5, 53],
  [-21, -161, 7, 5],
  [15, -107, 6, 44],
  [29, -97, 4, 55],
  [23, -187, 5, 84],
  [69, -105, 7, 107],
  [79, -183, 5, 23],
  [81, -119, 4, 72],
  [117, -187, 6, 15],
  [129, -119, 4, 61],
  [157, -167, 6, 130],
]
export function grovesAtLake(data, vertex, bed) {
  const find = (part) => Object.keys(data.textures).find((k) => k.includes('_' + part + '__'))
  const cactus = find('reaf1'),
    bush = find('reaf2'),
    tuft = find('reaf3')
  function plant(key, x, z, size, angle, ground = bed(x, z)[1]) {
    if (ground < -0.1 || ground > 3) return
    const base = ground - 0.48
    for (const turn of [0, Math.PI / 2]) {
      const dx = Math.cos(angle + turn) * size * 0.54,
        dz = Math.sin(angle + turn) * size * 0.54
      for (const [side, t] of [
        [-1, 0],
        [1, 0],
        [1, 1],
        [-1, 0],
        [1, 1],
        [-1, 1],
      ]) {
        const tint = t ? [0.84, 0.86, 0.58] : [0.36, 0.28, 0.12]
        vertex(key, [x + dx * side, base + t * (size + 0.48), z + dz * side], [(side + 1) / 2, t], tint)
      }
    }
  }
  // The fourth room folds back around a narrow inlet. A band of gold
  // grass marks the inside of the bend without blocking the sand track.
  for (const [x, z, h] of [
    [58.8, -137.7, 0.72],
    [59.4, -138.6, 1.04],
    [58.4, -138.9, 0.64],
    [57.6, -141.6, 0.74],
    [54.5, -146.1, 0.88],
    [53.5, -146.8, 0.7],
  ]) {
    plant(tuft, x, z, h, x * 0.8, 0)
  }
  for (const [x, z, h, a] of groves) {
    const angle = (a * Math.PI) / 180
    plant(cactus, x, z, h, angle)
    const along = Math.cos(angle),
      across = Math.sin(angle)
    plant(cactus, x + along * 4, z + across * 4, h * 0.62, angle + 0.37)
    plant(bush, x - along * 2.7, z - across * 2.7, h * 0.39, angle)
    plant(bush, x - across * 2.1, z + along * 2.1, h * 0.26, angle + 0.83)
    plant(tuft, x + along * 2, z - across * 3, 1.2, angle + 0.1)
  }
}
