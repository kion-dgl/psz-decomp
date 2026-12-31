// Preserve the Arca B meshes at their native elevation. The navigation cut
// ends at 28, but the painted walks continue to the shell at 37.5.
// Preserve each room's vertex-light pattern. Keep the conduits bright
// against darker panels and separate the green displays from the rose rails.
function light(tile, c) {
  const [r, g, b] = c.map((v) => v ** 2.2)
  if (tile === 'byuk03') return [0.32, 0.24, 0.43]
  if (tile === 'bwat00') return [0.036, 0.29, 0.18]
  if (tile === 'bwal05') return [0.12, 1.36, 0.71]
  if (tile === 'bwal07' || tile === 'bwal04') return [r * 0.38, g * 0.15, b * 0.31]
  if (tile === 'blin01') return [1.5, 0.08, 0.42]
  if (tile === 'byuk00' || tile === 'byuk02' || tile === 'byuk01' || tile === 'eyuk01')
    return [r * 0.61, g * 0.46, b * 0.79]
  if (tile === 'bsak01' || tile === 'bsak02') return [r * 1.24, g * 0.41, b * 0.94]
  if (tile.startsWith('bdoo')) return [0.52, 1.17, 0.82]
  return [r, g, b]
}
export function relayHall(field, data, vertex, transform, clip, carve) {
  const keys = Object.fromEntries(Object.keys(data.textures).map((k) => [k.split('__')[0].slice(6), k]))
  const orange = data.stage === '06a'
  if (orange)
    Object.assign(keys, {
      byuk00: keys.yuka00,
      byuk01: keys.yuka01,
      byuk05: keys.pilr01,
      blin01: keys.lamp01,
      bsak01: keys.kaid1,
      bwal07: keys.wall02,
      bwal06: keys.wall03,
      bdoo02: keys.pict1,
    })
  for (const room of data.hallOnly ? [] : field.rooms) {
    const openings = [],
      bounds = []
    // Keep unlinked exterior scenery inside its own 84-unit grid cell.
    if (data.trimShells)
      bounds.push([1, 0, 41 - room.x], [-1, 0, 41 + room.x], [0, 1, 41 - room.z], [0, -1, 41 + room.z])
    room.links.forEach((neighbor, d) => {
      if (neighbor < 0) return
      const dx = [0, 1, 0, -1][d],
        dz = [-1, 0, 1, 0][d]
      const along = dx * room.x + dz * room.z,
        across = dz * room.x - dx * room.z
      bounds.push([-dx, -dz, 37.5 + along])
      openings.push([
        [dx, dz, -28 - along],
        [dz, -dx, 3.6 - across],
        [-dz, dx, 3.6 + across],
        [0, 0, orange ? 0.56 : -0.001, 1],
        [0, 0, 7.8, -1],
      ])
    })
    if (!room.m.chamber) throw Error('Re-export 06B to load original Relay Station chambers.')
    for (const [key, vs] of Object.entries(room.m.chamber)) {
      const tile = key.split('__')[0].slice(6)
      for (let i = 0; i < vs.length; i += 24) {
        let face = []
        for (let j = i; j < i + 24; j += 8) {
          const [x, z] = transform(room, vs[j], vs[j + 2])
          const tint = orange
            ? vs.slice(j + 5, j + 8).map((c) => c ** 1.8)
            : light(tile, vs.slice(j + 5, j + 8))
          // The recessed diamond inserts carry sub-tile UVs in the GLB.
          // Fit their riveted trim to the two diagonal axes of each insert.
          let u = vs[j + 3],
            v = vs[j + 4]
          if (tile === 'byuk03') {
            const lx = vs[j],
              lz = vs[j + 2] - (room.code === 'ib2' ? Math.sign(vs[j + 2]) * 7 : 0)
            u = 0.5 + (lx + lz) / 12
            v = 0.5 + (lx - lz) / 12
          }
          face.push([x, vs[j + 1], z, u, v, ...tint])
        }
        if (face.every((p) => p[1] < -8)) continue
        for (const bound of bounds) {
          face = clip(face, bound)
          if (face.length < 3) break
        }
        if (face.length < 3) continue
        let pieces = [face]
        for (const cut of openings) pieces = pieces.flatMap((poly) => carve(poly, cut))
        for (const poly of pieces)
          for (let j = 2; j < poly.length; j++) {
            // Clipping through an existing corner can repeat that vertex.
            const a = poly[0],
              b = poly[j - 1],
              c = poly[j]
            const x = b[0] - a[0],
              y = b[1] - a[1],
              z = b[2] - a[2]
            const u = c[0] - a[0],
              v = c[1] - a[1],
              w = c[2] - a[2]
            if (Math.hypot(y * w - z * v, z * u - x * w, x * v - y * u) < 1e-7) continue
            for (const p of [a, b, c]) vertex(key, p.slice(0, 3), p.slice(3, 5), p.slice(5))
          }
      }
    }
  }
  for (const [x, z, u, v, i, j] of field.spans) {
    const len = Math.hypot(u - x, v - z),
      dx = (u - x) / len,
      dz = (v - z) / len
    const at = (t, w, y) => [x + dx * t - dz * w, y, z + dz * t + dx * w]
    const a = data.hallOnly || orange || field.rooms[i].code === 'sa1' ? 0 : 9.5,
      b = data.hallOnly || orange || field.rooms[j].code === 'sa1' ? len : len - 9.5
    const plum = orange ? [0.22, 0.16, 0.1] : [0.09, 0.012, 0.047],
      mint = orange ? [1.3, 0.75, 0.24] : [0.08, 1.25, 0.56],
      pink = orange ? [1.7, 0.32, 0.025] : [1.65, 0.06, 0.41]
    function band(key, left, right, h, k, shade, n = 1, start = a, end = b) {
      for (const [t, w, y, s, r] of [
        [start, left, h, 0, 0],
        [end, left, h, 0, n],
        [end, right, k, 1, n],
        [start, left, h, 0, 0],
        [end, right, k, 1, n],
        [start, right, k, 1, 0],
      ])
        vertex(keys[key], at(t, w, y), [s, r], shade)
    }
    // The starting pad has an exposed bridge instead of the recessed
    // doorway used by the standard rooms. Cap the cut ends of the walls.
    if (!orange && (field.rooms[i].code === 'sa1' || field.rooms[j].code === 'sa1')) {
      const t = field.rooms[i].code === 'sa1' ? 0 : len
      function panel(key, left, right, low, high, shade, offset = 0) {
        for (const [u, v] of [
          [0, 0],
          [1, 0],
          [1, 1],
          [0, 0],
          [1, 1],
          [0, 1],
        ])
          vertex(
            keys[key],
            at(t + offset, left + (right - left) * u, low + (high - low) * v),
            [u, v],
            shade,
          )
      }
      for (const side of [-1, 1]) {
        panel('bwal07', side * 3.6, side * 7.4, -4, 9, plum)
        panel('blin01', side * 3.6, side * 3.76, 0, 7.8, mint, t === 0 ? -0.025 : 0.025)
      }
      panel('bwal06', -3.6, 3.6, 7.8, 9, plum)
    }
    band('byuk00', 3, -3, 0, 0, orange ? [0.46, 0.35, 0.22] : [0.25, 0.04, 0.095], (b - a) / 6)
    for (const s of [-1, 1]) {
      // Recessed monitor banks use the console portion of the original
      // door atlas. The cap slopes back toward the conduit above the screen.
      function screen(start, end, w, y, q, h, low, high) {
        for (const [t, r, k, u, v] of [
          [start, w, y, -0.25, low],
          [end, w, y, 0.25, low],
          [end, q, h, 0.25, high],
          [start, w, y, -0.25, low],
          [end, q, h, 0.25, high],
          [start, q, h, -0.25, high],
        ])
          vertex(keys.bdoo02, at(t, s * r, k), [u, v], mint)
      }
      const mid = (a + b) / 2
      screen(mid - 2, mid + 2, 3.26, 1.14, 3.26, 3.75, 0, 0.75)
      screen(mid - 2, mid + 2, 3.26, 3.75, 3.6, 4.55, 0.75, 1)
      for (const t of [mid - 2.18, mid + 2.18]) {
        band('byuk05', s * 3.2, s * 3.2, 1, 5.35, plum, 1, t - 0.14, t + 0.14)
        band('blin01', s * 3.17, s * 3.17, 1.25, 4.8, mint, 1, t - 0.05, t + 0.05)
      }
      band('bsak01', s * 3, s * 3.65, 0, 1.2, pink)
      band('bwal07', s * 3.65, s * 3.65, 1.2, 6, plum)
      band('blin01', s * 3.61, s * 3.61, 5.4, 5.6, pink)
      band('blin01', s * 3.01, s * 3.12, 0.08, 0.29, pink)
      band('bwal06', s * 3.65, s * 2.4, 6, 7.8, [0.19, 0.08, 0.14])
      band('blin01', s * 2.4, s * 2.15, 7.8, 7.8, mint)
    }
    band('byuk01', -2.15, 2.15, 7.8, 7.8, [0.1, 0.06, 0.15])
  }
}

// Pulse the illuminated rails and sweep a narrow refresh line through
// the original console textures without scrolling their frames.
export function relayLights(palette) {
  const time = { value: 0 }
  for (const [key, material] of Object.entries(palette)) {
    if (!/_bdoo02__|_bsak0[12]__|_bdis00__/.test(key)) continue
    material.onBeforeCompile = (shader) => {
      shader.uniforms.relayTime = time
      shader.fragmentShader =
        'uniform float relayTime;\n' +
        shader.fragmentShader.replace(
          '#include <map_fragment>',
          `#include <map_fragment>
        float line = fract(vMapUv.y - relayTime*.42);
        float glow = smoothstep(.94,1.,line) * step(.06,diffuseColor.g);
        diffuseColor.rgb += vec3(.035,.36,.16)*glow;
      `,
        )
    }
  }
  const rails = Object.entries(palette).find(([key]) => key.includes('_blin01__'))[1]
  const pool = Object.entries(palette).find(([key]) => key.includes('_bwat00__'))[1]
  return (dt) => {
    time.value += dt
    rails.color.setScalar(0.88 + 0.12 * Math.sin(time.value * 2.6))
    pool.map.offset.x += dt * 0.026
  }
}

// Use the rendered triangles underfoot, including the inset floor plates.
// Spatial bins keep the walking query independent of the rest of the stage.
export function relayDeck(ground) {
  const bins = new Map()
  const cell = (x, z) => Math.floor(x / 4) * 4096 + Math.floor(z / 4)
  for (const mesh of ground.children) {
    const v = mesh.geometry.attributes.position.array
    for (let i = 0; i < v.length; i += 9) {
      const [a, b, c, d, e, f, g, h, j] = v.subarray(i, i + 9)
      if (Math.max(Math.abs(b), Math.abs(e), Math.abs(h)) > 0.55) continue
      const det = (d - a) * (j - c) - (g - a) * (f - c)
      if (Math.abs(det) < 1e-8) continue
      const height = (x, z) => {
        const u = ((x - a) * (j - c) - (z - c) * (g - a)) / det
        const w = ((z - c) * (d - a) - (x - a) * (f - c)) / det
        if (u < -0.00001 || w < -0.00001 || u + w > 1.00001) return -Infinity
        return b + u * (e - b) + w * (h - b)
      }
      for (let x = Math.floor(Math.min(a, d, g) / 4); x <= Math.floor(Math.max(a, d, g) / 4); x++)
        for (let z = Math.floor(Math.min(c, f, j) / 4); z <= Math.floor(Math.max(c, f, j) / 4); z++) {
          const key = cell(4 * x, 4 * z)
          if (!bins.has(key)) bins.set(key, [])
          bins.get(key).push(height)
        }
    }
  }
  return (x, z) => {
    let y = -Infinity
    for (const fn of bins.get(cell(x, z)) ?? []) y = Math.max(y, fn(x, z))
    return y
  }
}
