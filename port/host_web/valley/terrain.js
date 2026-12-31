import { lightWater } from './lake-light.js'
import { fittedFloor } from './fitted-floor.js'
import { landscape, transform, clip } from './landscape.js'
import { lakeFloor } from './lake-crossings.js'
import * as T from './three.module.min.js'

export function materials(data) {
  const palette = {}
  for (const [key, [w, h, bytes]] of Object.entries(data.textures)) {
    const tex = new T.DataTexture(
      Uint8Array.from(atob(bytes), (c) => c.charCodeAt(0)),
      w,
      h,
    )
    tex.colorSpace = T.SRGBColorSpace
    tex.wrapS = tex.wrapT = T.RepeatWrapping
    // The upper row of the bank is sand and the lower one is water.
    // Do not sample the opposite edge when filtering a distant shore.
    if (data.level === 'shore' && key.includes('_step2__')) tex.wrapT = T.ClampToEdgeWrapping
    tex.magFilter = T.NearestFilter
    tex.minFilter = T.LinearMipMapLinearFilter
    tex.generateMipmaps = tex.needsUpdate = true
    palette[key] = new T.MeshBasicMaterial({
      alphaTest: 0.4,
      map: tex,
      side: T.DoubleSide,
      vertexColors: true,
    })
  }
  if (data.water) {
    palette.lake = palette[data.water].clone()
    palette.lake.map = palette[data.water].map.clone()
  }
  palette.fade = palette[data.path].clone()
  palette.fade.transparent = true
  palette.fade.depthWrite = false
  palette.solid = new T.MeshLambertMaterial({ vertexColors: true, side: T.DoubleSide })
  return palette
}

export function build(field, data, palette, api) {
  const batches = new Map()
  const ground = new T.Group()
  function vertex(key, p, uv, col) {
    if (!batches.has(key)) batches.set(key, { position: [], uv: [], color: [] })
    const b = batches.get(key)
    b.position.push(...p)
    b.uv.push(...uv)
    b.color.push(...col)
  }
  const color = (x) => new T.Color(x).toArray()
  function quad(
    points,
    tints,
    key = 'solid',
    uv = [
      [0, 0],
      [1, 0],
      [1, 1],
      [0, 1],
    ],
  ) {
    for (const k of [0, 1, 2, 0, 2, 3]) vertex(key, points[k], uv[k], color(tints[k]))
  }
  landscape(field, data, vertex, api)
  const lake = data.level === 'shore'
  if (data.level === 'pass') fittedFloor(field, data, vertex, transform, clip)
  else if (lake) lakeFloor(field, data, vertex)
  else if (data.level !== 'relay') {
    for (const room of field.rooms) {
      const { m } = room
      for (const [key, b] of Object.entries(m.mesh)) {
        for (let i = 0; i < b.length; i += 7) {
          const [x, z] = transform(room, b[i], b[i + 1])
          vertex(key, [x, 0, z], b.slice(i + 2, i + 4), b.slice(i + 4, i + 7))
        }
      }
      // A continuous underlay fills holes between render triangles and collision.
      for (let i = 0; i < m.tri.length; i += 2) {
        const [x, z] = transform(room, m.tri[i], m.tri[i + 1])
        vertex('solid', [x, -0.025, z], [0, 0], color(0xb9995f))
      }
    }
    for (const [x, z, u, v, from, to] of field.spans) {
      const length = Math.hypot(u - x, v - z),
        nx = (v - z) / length,
        nz = (x - u) / length
      function p(t, w, h) {
        return [x + t * (u - x) + w * nx, h, z + t * (v - z) + w * nz]
      }
      // These six-unit surfaces use the same endpoints and width as locate().
      // Blend the path texture over the baked room lip on both sides.
      for (const end of [0, 1]) {
        const start = end === 0 ? -3 / length : 1 + 3 / length
        for (const [t, w] of [
          [end, -3],
          [end, 3],
          [start, 3],
          [end, -3],
          [start, 3],
          [start, -3],
        ]) {
          vertex(
            'fade',
            p(t, w, 0.012),
            [w / 6 + 0.5, (t * length) / 6],
            [0.74, 0.65, 0.44, t === end ? 1 : 0],
          )
        }
      }
      quad([p(0, -3, 0), p(0, 3, 0), p(1, 3, 0), p(1, -3, 0)], Array(4).fill(0xdfd3b1), data.path, [
        [0, 0],
        [1, 0],
        [1, length / 6],
        [0, length / 6],
      ])
      if (data.stage !== '01a') {
        const depth = data.stage.startsWith('02') ? 0.4 : 1.2
        for (const sign of [-1, 1]) {
          const r = sign * 3
          quad(
            [p(0, r, 0), p(1, r, 0), p(1, r, -depth), p(0, r, -depth)],
            [0xbdb3ac, 0xbdb3ac, 0x74685e, 0x74685e],
            data.path,
          )
        }
        continue
      }
      const wet = field.rooms[from].m.wet,
        other = field.rooms[to].m.wet
      const bank = Object.keys(data.textures).find((k) => k.includes(wet && other ? 'step2' : 'step1'))
      for (const s of [-1, 1]) {
        const a = -3 / length,
          b = 1 + 3 / length
        quad(
          [p(a, s * 3, 0), p(b, s * 3, 0), p(b, s * 3.9, -2.12), p(a, s * 3.9, -2.12)],
          [0xe4cf96, 0xe4cf96, other ? 0xbceef5 : 0x997643, wet ? 0xbceef5 : 0x997643],
          bank,
          [
            [0, 0.5],
            [(length + 6) / 6, 0.5],
            [(length + 6) / 6, 0.008],
            [0, 0.008],
          ],
        )
      }
    }
  }
  for (const [key, b] of batches) {
    const g = new T.BufferGeometry()
    for (const [attr, values] of Object.entries(b))
      g.setAttribute(
        attr,
        new T.Float32BufferAttribute(
          values,
          attr === 'uv' ? 2 : attr === 'color' && key === 'fade' ? 4 : 3,
        ),
      )
    g.computeVertexNormals()
    // Lake Bend has outward-facing rock shells and fitted, upward-facing
    // banks. Keep two-sided rendering for foliage cards and warp effects.
    if (lake && !key.includes('_reaf') && !key.includes('warp')) palette[key].side = T.FrontSide
    ground.add(new T.Mesh(g, palette[key]))
  }
  if (lake) lightWater(ground, palette)
  return ground
}
