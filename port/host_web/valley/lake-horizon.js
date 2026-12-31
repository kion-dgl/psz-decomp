// Lake Bend has a continuous basin on a two-unit grid. Preserve the original
// banks, then raise steep sandstone terraces behind the shore. Both
// level off so distant corners can't climb above the painted canyon skyline.
function ramp(t) {
  return Math.min(1, Math.max(0, t))
}

export function horizonHeight(x, z, d, h, noise) {
  // Open a low saddle behind the exit. Keep the outer bank above the
  // lake, including at the end of the basin grid.
  const overlook = ramp((x - 146) / 12) * ramp((24 - Math.abs(z + 151)) / 14)
  h = Math.min(h, 1 - overlook * (1.43 + 0.19 * noise))
  if (d <= 23) return h
  // World-space folds run across room boundaries. Only the distance to the
  // shoreline controls where these features emerge from the basin.
  const fold = Math.sin(x * 0.067 - z * 0.025) + Math.cos(z * 0.103 + x * 0.048)
  const outcrop = Math.sin(x * 0.143 + z * 0.036) + Math.cos(z * 0.124 - x * 0.177)
  const scree = Math.cos(x * 0.32 - z * 0.53) + Math.sin(z * 0.19 + x * 0.38)
  const cliff = ramp(0.27 + 0.56 * fold + 0.26 * outcrop + 0.23 * noise)
  // Stagger the two escarpments so a cross-valley view has depth.
  const foot = ramp((d - 23 + 1.3 * outcrop) / 7)
  const bench = ramp((d - 29 + noise + 1.6 * outcrop) / 4.5)
  const rim = ramp((d - 37 + 2 * fold + noise) / 5)
  return (
    h +
    (1 - 0.94 * overlook) *
      foot *
      (3 +
        0.45 * scree +
        bench * (6 + 6 * cliff + 0.6 * scree) +
        rim * (6 + 6 * cliff + 2 * fold + 0.8 * outcrop))
  )
}

// Blend from the bank tint at y=1 into warm, layered sandstone. These
// multipliers modulate the same soil texture as the adjoining lake bed.
export function horizonTint(x, z, h) {
  const layer = Math.sin(2.3 * h + 0.15 * x + 0.07 * z)
  const sun = Math.cos(0.28 * x + 0.15 * z) + Math.sin(0.33 * z - 0.05 * x)
  const light = 0.4 + 0.2 * sun + 0.23 * layer
  const stone = ramp((h - 1) / 2.4)
  return [
    0.56 + stone * (0.54 * light - 0.16),
    0.51 + stone * (0.42 * light - 0.295),
    0.2 + stone * (0.35 * light - 0.04),
  ]
}

// The original six-sided shell maps the same painted peak almost seven
// times around one room. Give Lake Bend a fixed skyline, with the high
// ridge just west of north and a saddle in the east above the exit.
// Columns are bearing, horizontal texture coordinate and horizon V.
export function lakeSky() {
  const stations = [
    [-42, 0.2, 0.56],
    [-16, 0.75, 0.596],
    [5, 1, 0.555],
    [54, 1.73, 0.69],
    [90, 2.22, 0.54],
    [125, 2.73, 0.6],
    [180, 3.38, 0.56],
    [206, 3.75, 0.55],
    [246, 4.28, 0.6],
    [282, 4.73, 0.64],
    [318, 5.2, 0.56],
  ]
  const vertices = []
  function edge(a, u, v) {
    const angle = (a * Math.PI) / 180,
      x = 92 * Math.sin(angle),
      z = -92 * Math.cos(angle)
    return [
      [x, -36, z, u, v - 0.38, 0.96, 0.64, 0.26],
      [x, 32, z, u, v + 0.3, 0.8, 0.9, 0.91],
    ]
  }
  let last
  for (let i = 1; i < stations.length; i++) {
    const left = stations[i - 1],
      right = stations[i]
    for (let j = last ? 1 : 0; j <= 10; j++) {
      const curr = edge(
        ...left.map(
          (n, k) => n + (right[k] - n) * (k === 2 ? 0.5 - 0.5 * Math.cos((Math.PI * j) / 10) : j / 10),
        ),
      )
      if (last) vertices.push(...last[0], ...last[1], ...curr[0], ...curr[0], ...last[1], ...curr[1])
      last = curr
    }
  }
  return vertices
}
