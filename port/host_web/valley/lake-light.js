import * as T from './three.module.min.js'

// Bake once at field assembly. World-space texels stay under the rocks and
// banks when the small repeating water texture scrolls over the surface.
export function lightWater(ground, palette) {
  const water = ground.children.find((m) => m.material === palette.lake)
  const points = water.geometry.attributes.position
  water.geometry.computeBoundingBox()
  const { min, max } = water.geometry.boundingBox
  const density = 5
  const width = Math.ceil((max.x - min.x) * density) + 4,
    height = Math.ceil((max.z - min.z) * density) + 4
  const projectX = (x) => (x - min.x) * density + 2
  const projectZ = (z) => (z - min.z) * density + 2
  const heights = new Float32Array(width * height)

  // Orthographic height field of the land above the water plane.
  function raster(p, i) {
    const x = projectX(p[i]),
      z = projectZ(p[i + 2]),
      y = p[i + 1] + 2
    const u = projectX(p[i + 3]),
      v = projectZ(p[i + 5]),
      h = p[i + 4] + 2
    const a = projectX(p[i + 6]),
      b = projectZ(p[i + 8]),
      c = p[i + 7] + 2
    if (Math.max(y, h, c) <= 0) return
    const det = (u - x) * (b - z) - (a - x) * (v - z)
    if (Math.abs(det) < 1e-6) return
    const left = Math.max(0, Math.ceil(Math.min(x, u, a))),
      right = Math.min(width - 1, Math.max(x, u, a))
    const top = Math.max(0, Math.ceil(Math.min(z, v, b))),
      bottom = Math.min(height - 1, Math.max(z, v, b))
    for (let row = top; row <= bottom; row++)
      for (let col = left; col <= right; col++) {
        const s = ((col - x) * (b - z) - (row - z) * (a - x)) / det
        const t = ((row - z) * (u - x) - (col - x) * (v - z)) / det
        if (s < 0 || t < 0 || s + t > 1) continue
        const idx = row * width + col
        heights[idx] = Math.max(heights[idx], y + s * (h - y) + t * (c - y))
      }
  }

  for (const mesh of ground.children) {
    if (mesh === water) continue
    const key = Object.keys(palette).find((k) => palette[k] === mesh.material)
    if (key.includes('reaf') || key.includes('warp')) continue
    const pos = mesh.geometry.attributes.position.array
    for (let i = 0; i < pos.length; i += 9) raster(pos, i)
  }

  // Look toward the scene sun. Use a short contact shadow on all sides,
  // including under overhangs, and a longer, cooler shadow down-sun.
  const pixels = new Uint8Array(4 * heights.length)
  const clamp = (x, z) =>
    heights[Math.min(height - 1, Math.max(0, z)) * width + Math.min(width - 1, Math.max(0, x))]
  for (let z = 0; z < height; z++)
    for (let x = 0; x < width; x++) {
      const i = z * width + x
      let contact = 0,
        shadow = 0
      for (const r of [2, 5, 10]) {
        for (const sign of [-1, 1]) {
          if (clamp(x + sign * r, z) > 0.05) contact++
          if (clamp(x, z + sign * r) > 0.05) contact++
        }
      }
      for (let j = 1; j <= 48; j += j < 8 ? 1 : 3) {
        const h = clamp(x + j, z - Math.round(j * 1.14))
        shadow = Math.max(shadow, Math.min(1, (h - (j * 2) / density) * 1.8))
      }
      const shade = Math.max(0.42, 1 - 0.37 * shadow - 0.06 * contact)
      pixels[i * 4] = 255 * shade
      pixels[i * 4 + 1] = 255 * (0.14 + 0.86 * shade)
      pixels[i * 4 + 2] = 255 * (0.33 + 0.67 * shade)
      pixels[i * 4 + 3] = 255
    }
  const tex = new T.DataTexture(pixels, width, height)
  tex.magFilter = T.LinearFilter
  tex.minFilter = T.LinearMipmapLinearFilter
  tex.generateMipmaps = tex.needsUpdate = true
  tex.channel = 1
  const uv = new Float32Array(points.count * 2)
  for (let i = 0; i < points.count; i++) {
    uv[i * 2] = (projectX(points.getX(i)) + 0.5) / width
    uv[i * 2 + 1] = (projectZ(points.getZ(i)) + 0.5) / height
  }
  water.geometry.setAttribute('uv1', new T.BufferAttribute(uv, 2))
  water.material.lightMap = tex
  water.material.lightMapIntensity = Math.PI
}
