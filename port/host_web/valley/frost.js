// A single snowfield around the route. Sample distance to the actual
// platforms and spans so the forest follows bends and surrounds side rooms.
export function frostForest(field, data, vertex, api, transform) {
  const keys = Object.fromEntries(Object.keys(data.textures).map((k) => [k.split('__')[0].slice(6), k]))
  const edges = []
  function bank(x, z, u, v) {
    const l = Math.hypot(u - x, v - z)
    if (!l) return
    edges.push([x, z, u - x, v - z, l * l])
    const a = [x, z, 0],
      b = [u, v, l / 7]
    for (const [[i, j, s], h] of [
      [a, 0],
      [a, -1.6],
      [b, 0],
      [b, 0],
      [a, -1.6],
      [b, -1.6],
    ]) {
      vertex(keys.yuka4, [i, h, j], [s, 0.98 + h * 0.34], h ? [0.32, 0.31, 0.44] : [0.84, 0.78, 0.81])
    }
  }
  for (const r of field.rooms)
    for (const ring of r.m.rings) {
      for (let i = 1; i < ring.length; i++)
        bank(...transform(r, ...ring[i - 1]), ...transform(r, ...ring[i]))
    }
  for (const [x, z, u, v] of field.spans) {
    const len = Math.hypot(u - x, v - z)
    for (const s of [-3, 3]) {
      const a = (s * (v - z)) / len,
        b = (s * (x - u)) / len
      bank(x + a, z + b, u + a, v + b)
    }
  }
  function distance(x, z) {
    if (api.locate(x, z) >= 0) return 0
    let best = Infinity
    for (const [u, v, a, b, n] of edges) {
      const t = Math.min(1, Math.max(0, ((x - u) * a + (z - v) * b) / n))
      best = Math.min(best, (x - u - t * a) ** 2 + (z - v - t * b) ** 2)
    }
    return Math.sqrt(best)
  }
  const originX = -162,
    originZ = -312,
    step = 3
  const rows = []
  for (let j = 0; j <= 135; j++) {
    const z = originZ + j * step,
      row = []
    rows.push(row)
    for (let i = 0; i <= 115; i++) {
      const x = originX + i * step,
        d = distance(x, z)
      const wave = Math.sin(x * 0.13 + z * 0.07) + Math.cos(z * 0.19 - x * 0.04)
      const h =
        -1.25 + Math.min(1, Math.max(0, (d - 5) / 26)) * (6 + 2.6 * wave) + Math.max(0, d - 30) * 0.21
      const light = 0.65 - 0.27 * Math.min(1, d / 26) + 0.06 * wave
      row.push([x, h, z, light])
      if (!i || !j) continue
      const a = rows[j - 1][i - 1],
        b = rows[j - 1][i],
        c = row[i - 1]
      for (const [u, y, v, s] of [a, c, b, b, c, row[i]])
        vertex(keys.yuka1, [u, y, v], [u / 13, v / 13], [s * 0.88, s * 0.91, s * 1.24])
    }
  }
  // Extract one complete trunk and both crossed boughs from TC3.
  const source = field.rooms.find((r) => r.code === 'tc3').m.scenery
  const tree = []
  for (const key of [keys.tree3, keys.tree4]) {
    const vs = source[key]
    for (let i = 0; i < vs.length; i += 24) {
      const x = (vs[i] + vs[i + 8] + vs[i + 16]) / 3,
        z = (vs[i + 2] + vs[i + 10] + vs[i + 18]) / 3
      if (Math.hypot(x + 33, z + 9.2) > 5) continue
      for (let k = i; k < i + 24; k += 8)
        tree.push([
          key,
          vs[k] + 33,
          vs[k + 1] + 1.5,
          vs[k + 2] + 9.2,
          vs.slice(k + 3, k + 5),
          vs.slice(k + 5, k + 8),
        ])
    }
  }
  let seed = 713
  function random() {
    seed = (Math.imul(1664525, seed) + 1013904223) >>> 0
    return seed / 4294967296
  }
  for (let j = 2; j < 134; j += 2)
    for (let i = 2; i < 114; i += 2) {
      const [x, y, z] = rows[j][i],
        a = x + random() * 3 - 1.5,
        b = z + random() * 3 - 1.5
      const d = distance(a, b)
      if (d < 9 || d > 64 || random() < 0.15) continue
      const angle = random() * 6.28,
        c = Math.cos(angle),
        s = Math.sin(angle)
      const scale = Math.min(0.69 + random() * 0.56, d / 14),
        tint = 0.8 + random() * 0.4
      for (const [key, u, h, v, uv, rgb] of tree)
        vertex(
          key,
          [a + scale * (u * c - v * s), y - 1.35 + scale * h, b + scale * (v * c + u * s)],
          uv,
          rgb.map((t, k) => t * tint * (k === 2 ? 1.3 : 1)),
        )
    }
}
