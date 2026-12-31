// Inputs are [room suffix, clockwise quarter turns, world N/E/S/W links].
export function assemble(api, models, records, gap, edge = -1, extra = 0) {
  if (!api.begin_field(records.length)) throw Error('Invalid room count')
  const rooms = records.map(([code, turn, links], i) => {
    const m = models[code]
    if (!m || !Number.isInteger(turn) || turn < 0 || turn > 3 || links.length !== 4)
      throw Error('Unsupported room ' + code)
    links.forEach((j, d) => {
      if (j < 0) return
      const anchor = m.doors[(d - turn + 4) % 4]
      if (!anchor || !api.set_door(i, d, j, turn, ...anchor)) throw Error('Invalid doorway in ' + code)
    })
    for (let k = 0; k < m.tri.length; k += 2)
      if (!api.add_vertex(i, turn, m.tri[k], m.tri[k + 1])) throw Error('Floor exceeds vertex budget')
    return { code, turn, links, m }
  })
  if (!api.assemble(gap, edge, extra)) throw Error('Room links do not form a connected field')
  rooms.forEach((r, i) => {
    r.x = api.origin_x(i)
    r.z = api.origin_z(i)
  })
  const spans = rooms.slice(1).map((_, i) => Array.from({ length: 6 }, (_, k) => api.connector(i, k)))
  return { rooms, spans }
}

// Corresponds to AreaKey_Init (0206d1ec) and DungeonGen_BuildRooms (02082364).
export function decodeSnapshot({ records, current }, models, stage = '01a') {
  if (!Array.isArray(records) || records.length > 20 || !Number.isInteger(current) || !records[current])
    throw Error('Invalid field snapshot')
  return records.map(([[area, half, kind, variant, number], turn, links]) => {
    const code = 'iltxnsg'[kind] + 'abcdr'[variant] + number
    if (
      area !== (stage === '06b' || stage === '06a' ? 6 : 1) ||
      half !== (stage === '06b' ? 2 : 0) ||
      !Object.hasOwn(models, code) ||
      !links.every(Number.isInteger)
    )
      throw Error('This snapshot needs a room outside this stage. Use New field for a sample.')
    return [code, turn, links]
  })
}

// Offline tests ignore tiny slivers. At runtime retry even those intersections.
export function place(api, models, records, preferred = 8) {
  for (const gap of new Set([preferred, 8, 5, 12, 16, 3])) {
    const field = assemble(api, models, records, gap)
    if (!api.overlaps()) return { ...field, gap }
  }
  const edges = []
  records.forEach(([, , links], i) =>
    links.forEach((j) => {
      if (j > i) edges.push(i * 20 + j)
    }),
  )
  for (const extra of [6, 12, 18, 24, 30, 40]) {
    for (const edge of edges) {
      const field = assemble(api, models, records, 8, edge, extra)
      if (!api.overlaps()) return { ...field, gap: 8 }
    }
  }
  for (const gap of [20, 24, 28, 32, 40, 48]) {
    const field = assemble(api, models, records, gap)
    if (!api.overlaps()) return { ...field, gap }
  }
  throw Error('The room floors overlap at every tested spacing.')
}
