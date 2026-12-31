// The last GA1 path has no neighboring room. Place the exit warp on the
// landing at the end of that path, leaving the whole clearing explorable.
export const startPad = { x: 2, z: 5, yaw: 0 }
export const exitPad = { x: 131.6, z: -151 }

export function addPads(data, vertex) {
  for (const [role, parts] of Object.entries(data.pads ?? {})) {
    const entry = role === 'start',
      origin = entry ? startPad : exitPad
    const scale = entry ? 1 : 0.7
    for (const [key, v] of Object.entries(parts)) {
      for (let i = 0; i < v.length; i += 8) {
        const [x, y, z] = v.slice(i, i + 3)
        const high = !entry && key.includes('_swarp3__') && y > 0.9
        const p = [origin.x + x * scale, high ? 3.55 : y - (entry ? 0.032 : 0.012), origin.z + z * scale]
        vertex(key, p, [v[i + 3], v[i + 4] - (high ? 1.85 : 0)], v.slice(i + 5, i + 8))
      }
    }
  }
}

export function padAnimator(palette) {
  // Both of the local warp meshes use the same scrolling energy tile.
  const beam = Object.entries(palette).find(([key]) => key.includes('_swarp3__'))?.[1]
  if (!beam) return () => {}
  beam.transparent = true
  beam.opacity = 0.62
  beam.alphaTest = 0.01
  beam.depthWrite = false
  return (dt) => {
    beam.map.offset.y = (beam.map.offset.y - dt * 0.9032) % 1
  }
}

export function padHeight(x, z) {
  const a = Math.abs(x - startPad.x),
    b = Math.abs(z - startPad.z)
  // Hexagonal warp plate, including the sloped metal rim.
  const r = Math.max(b, 0.8660254 * a + 0.5 * b)
  const end = Math.hypot(x - exitPad.x, z - exitPad.z)
  if (end < 2.82) return Math.min(0.2, 0.11 + 0.09 * Math.max(0, (end - 2) * 4), 0.37 * (2.82 - end))
  return 0.218 * Math.max(0, Math.min(1, (1.73 - r) / 0.39))
}
