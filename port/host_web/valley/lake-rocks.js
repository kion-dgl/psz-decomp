// The stage cliffs are open scenery shells, designed to be seen from a
// single room. Here both sides of the canyon can be seen. Trace the major
// sandstone shelves with closed contours, using the original rock1 tile.
// [centre XZ, half extents, height above ground, angle in degrees, profile]
const cliffs = [
  // Start bowl. Leave the view straight up the causeway open.
  [-31, 37, 22, 11, 19, -36, 1],
  [-8, 43, 17, 9, 10, 8, 0],
  [38, 22, 12, 10, 7, -14, 2],
  [51, 7, 17, 12, 16, 120, 1],
  [-37, -11, 17, 10, 12, 62, 0],
  [-29, -22, 10, 6, 7, 26, 2],
  [28, -32, 13, 7, 9, -51, 1],
  [29, -27, 9, 5, 4, 28, 2],
  // The wide second pool, with a low gap at the right for the skyline.
  [-65, -58, 25, 12, 16, 85, 1],
  [-54, -47, 10, 7, 6, 60, 2],
  [34, -76, 20, 11, 17, 119, 0],
  [24, -67, 10, 7, 5, -72, 1],
  // The bend. A pair of stepped bluffs frames the turn to the east.
  [-60, -111, 17, 10, 8, 99, 2],
  [-58, -149, 22, 11, 18, 36, 1],
  [-39, -149, 13, 9, 9, 15, 0],
  [-6, -95, 6, 4, 2.7, -19, 2],
  [-4, -96, 3.8, 2.7, 8, 127, 3],
  [1, -94, 4.4, 3, 3.1, 28, 2],
  [4, -168, 22, 12, 16, 159, 1],
  [12, -168, 10, 6, 7, 22, 2],
  // The switchback and the final overlook.
  [48, -199, 25, 14, 20, -8, 0],
  [65, -184, 10, 8, 9, 117, 1],
  [51, -94, 21, 12, 11, -12, 1],
  [42, -103, 9, 6, 5, -34, 2],
  [97, -112, 15, 8, 7, 27, 0],
  [102, -196, 21, 10, 10, -33, 2],
  [147, -178, 18, 12, 15, 35, 0],
  [137, -175, 10, 6, 7, 42, 2],
  [151, -127, 17, 12, 18, 101, 1],
  [144, -121, 12, 9, 8, -63, 0],
]

// Low stones rising through the water. Keep the feet below the lake bed.
const stones = [
  [-24, 5, 4, 3, 0.3, 36],
  [-21, 9, 1.6, 1.4, -0.9, 50],
  [24, -5, 2.7, 2, -0.5, 130],
  [23, -8, 1.4, 1.1, -1.15, 30],
  [-12, -30, 4, 2.5, 0, 55],
  [-9, -27, 1.5, 1, -1.18, 40],
  [13, -37, 2, 2, -0.85, 20],
  [-44, -76, 3, 2.4, -0.65, 44],
  [-13, -88, 3, 3, -0.55, 7],
  [-43, -96, 4, 3, 1, 24],
  [-40, -93, 1.4, 1.1, -1, 42],
  [-22, -147, 3.4, 2.9, -0.25, 73],
  [6, -114, 2.8, 2.1, -0.57, 95],
  [7, -144, 5, 3, 1.4, 54],
  [11, -141, 2, 1.8, -0.6, 7],
  [28, -161, 2, 1.6, -0.75, 40],
  [47, -113, 2.6, 2, -0.8, 30],
  [73, -143, 4, 3.7, 0.35, 116],
  [71, -138, 1.6, 1.2, -1.2, 15],
  [82, -172, 2.1, 1.8, -0.58, 13],
  [90, -177, 4, 2, -0.2, 77],
  [119, -169, 3, 2.6, 0.1, 27],
  [126, -138, 2.1, 1.8, -0.98, 86],
  [146, -157, 3.3, 2.4, -0.65, 55],
]

// Local footprint and crown height. Vary the ridge line within a formation.
const profiles = [
  [
    [-1, -0.31, 0.62],
    [-0.54, -0.89, 0.73],
    [0.11, -0.98, 1],
    [0.68, -0.69, 0.97],
    [1, -0.32, 0.66],
    [0.88, 0.54, 0.6],
    [0.29, 0.94, 0.81],
    [-0.66, 0.73, 0.73],
  ],
  [
    [-0.98, -0.12, 0.98],
    [-0.68, -0.82, 1],
    [-0.17, -0.99, 0.93],
    [0.58, -0.85, 0.63],
    [1, 0.16, 0.36],
    [0.46, 0.96, 0.51],
    [-0.28, 0.77, 0.74],
    [-0.95, 0.58, 0.94],
  ],
  [
    [-0.98, -0.35, 0.56],
    [-0.29, -0.93, 0.87],
    [0.72, -0.7, 1],
    [1, 0.26, 0.88],
    [0.42, 0.97, 0.64],
    [-0.69, 0.7, 0.47],
  ],
  [
    [-0.99, -0.3, 0.88],
    [-0.73, -0.84, 0.93],
    [0.36, -0.95, 1],
    [0.9, -0.38, 0.95],
    [0.83, 0.72, 0.74],
    [0.18, 0.99, 0.76],
    [-0.7, 0.74, 0.87],
  ],
]

export function outcrops(field, vertex) {
  const key = Object.keys(field.rooms[0].m.scenery).find((k) => k.includes('_rock1_'))
  for (const [x, z, w, d, originalHeight, degrees, shape] of [...cliffs, ...stones]) {
    const height = shape === undefined ? originalHeight : originalHeight * (shape === 2 ? 1.42 : 1.85)
    const a = (degrees * Math.PI) / 180,
      c = Math.cos(a),
      s = Math.sin(a)
    const profile = profiles[shape ?? 2],
      wet = shape === undefined
    const rim = profile.map(([u, v, t], i) => {
      const dx = c * u * w - s * v * d,
        dz = s * u * w + c * v * d
      const jitter = Math.sin(i * 4.7 + x) * 0.075
      const sun = 0.72 + 0.23 * (c * u - s * v - s * u - c * v)
      const at = (scale, y, exposure, offset = 0) => {
        const b = exposure * Math.max(0.35, sun)
        return [
          [x + dx * scale + c * w * offset, y, z + dz * scale + s * w * offset],
          [b, b * 0.85, b * 0.66],
        ]
      }
      const lean = shape === 1 ? -0.19 : 0.08
      const shoulder = shape === 0 ? 0.78 : 0.67
      if (wet)
        return [
          at(1, -4.5, 0.23),
          at(0.99, -2, 0.53),
          at(0.59 + jitter, -2 + (height + 2) * t * 0.87, 0.98),
        ]
      return [
        at(1, -4.5, 0.23),
        at(0.92 + jitter, 0.1 * height * t, 0.69),
        at(shoulder + jitter, height * (0.55 + jitter) * t, 0.92, lean * 0.6),
        at((shape === 2 ? 0.2 : 0.51) + jitter, height * t, 1.08, lean),
      ]
    })
    const widths = rim.map((edge, i) => {
      const p = edge[0][0],
        q = rim[(i + 1) % rim.length][0][0]
      return Math.hypot(p[0] - q[0], p[2] - q[2])
    })
    const length = widths.reduce((a, b) => a + b)
    const rate = Math.max(1, Math.round(length / (wet ? 12 : 22))) / length
    const cap = [
      [
        x + c * w * (shape === 1 ? -0.19 : 0.08),
        wet ? height : height * 0.92,
        z + s * w * (shape === 1 ? -0.19 : 0.08),
      ],
      [0.88, 0.72, 0.49],
    ]
    const base = [
      [x, -4.5, z],
      [0.21, 0.15, 0.11],
    ]
    let u = 0
    for (let i = 0; i < rim.length; i++) {
      const left = rim[i],
        right = rim[(i + 1) % rim.length],
        end = u + widths[i] * rate
      const wall = ([p, col], t) =>
        vertex(
          key,
          p,
          [
            t,
            wet ? 0.12 + (0.48 * (p[1] + 2)) / (height + 2) : Math.max(0.01, (p[1] + 2.3) / (height + 2.4)),
          ],
          col,
        )
      for (let k = 1; k < left.length; k++) {
        wall(left[k - 1], u)
        wall(left[k], u)
        wall(right[k - 1], end)
        wall(right[k - 1], end)
        wall(left[k], u)
        wall(right[k], end)
      }
      for (const [p, col] of [left.at(-1), cap, right.at(-1), left[0], right[0], base])
        vertex(key, p, [(p[0] - x) / 14 + 0.5, (p[2] - z) / 14 + 0.5], col)
      u = end
    }
  }
}

// Talus connects the larger rock faces to the dry outer bank. Retain a
// strip of open water on the walkable side even at the narrowest bend.
const slopes = cliffs.map(([x, z, w, d, , degrees]) => {
  const a = (degrees * Math.PI) / 180
  return { x, z, w, d, c: Math.cos(a), s: Math.sin(a) }
})

export function talus(x, z, distance, height, noise) {
  if (distance < 4 || height >= 1) return height
  for (const face of slopes) {
    const dx = x - face.x,
      dz = z - face.z
    if (Math.abs(dx) + Math.abs(dz) > 2.8 * (face.w + face.d)) continue
    const u = (dx * face.c + dz * face.s) / face.w
    const v = (dz * face.c - dx * face.s) / face.d
    const rise = (1.12 - 0.08 * noise - Math.sqrt(u * u + v * v)) * Math.min(face.w, face.d)
    height = Math.max(height, Math.min(0.66 + 0.16 * noise, rise * 0.72 - 0.14, (distance - 10) * 0.62))
  }
  return height
}
