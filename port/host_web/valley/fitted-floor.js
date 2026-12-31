// Partition each collision triangle into the doorway strip and remaining
// floor. Both sides share the cut; neither a decal nor an underlay is needed.
export function fittedFloor(field, data, vertex, transform, clip) {
  const keys = Object.fromEntries(Object.keys(data.textures).map((k) => [k.split('__')[0].slice(6), k]))
  const strips = field.spans.map(([x, z, u, v, i, j]) => {
    const len = Math.hypot(u - x, v - z),
      dx = (u - x) / len,
      dz = (v - z) / len
    const depth = 13
    const planes = [
      [dx, dz, depth - x * dx - z * dz],
      [-dx, -dz, depth + u * dx + v * dz],
      [dz, -dx, 3 - x * dz + z * dx],
      [-dz, dx, 3 + x * dz - z * dx],
    ]
    const uv = (a, b) => [0.5 + ((a - x) * dz - (b - z) * dx) / 6, ((a - x) * dx + (b - z) * dz) / 6]
    const p = (a, b, w) => [a + w * dz, 0, b - w * dx]
    return { i, j, planes, uv, bridge: [p(x, z, -3), p(x, z, 3), p(u, v, 3), p(u, v, -3)] }
  })
  function emit(poly, strip) {
    for (let i = 2; i < poly.length; i++) {
      const a = poly[0],
        b = poly[i - 1],
        c = poly[i]
      const cross = (b[2] - a[2]) * (c[0] - a[0]) - (b[0] - a[0]) * (c[2] - a[2])
      if (Math.abs(cross) < 1e-8) continue
      for (const [x, , z] of cross > 0 ? [a, b, c] : [a, c, b]) {
        const p = [x, 0, z]
        if (strip) vertex(data.path, p, strip.uv(x, z), [0.76, 0.65, 0.51])
        else {
          const s = 0.81 + 0.07 * Math.cos(x * 0.37) + 0.06 * Math.sin(z * 0.4 + x * 0.11)
          vertex(keys.yuka1, p, [x / 11, z / 11], [s, s * 0.91, s * 0.95])
        }
      }
    }
  }
  field.rooms.forEach((room, index) => {
    const cuts = strips.filter((s) => s.i === index || s.j === index)
    const tri = room.m.tri
    for (let k = 0; k < tri.length; k += 6) {
      let parts = [
        [0, 2, 4].map((n) => {
          const [x, z] = transform(room, tri[k + n], tri[k + n + 1])
          return [x, 0, z]
        }),
      ]
      for (const strip of cuts) {
        const remaining = []
        for (let poly of parts) {
          for (const plane of strip.planes) {
            const outside = clip(poly, plane, -1)
            if (outside.length >= 3) remaining.push(outside)
            poly = clip(poly, plane)
            if (poly.length < 3) break
          }
          emit(poly, strip)
        }
        parts = remaining
      }
      for (const poly of parts) emit(poly, null)
    }
  })
  for (const s of strips) emit(s.bridge, s)
}
