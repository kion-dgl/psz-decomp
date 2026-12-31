// [room, clockwise turns, parent index, direction from parent]
export const levels = [
  {
    id: 'shore',
    name: 'Lake Bend',
    stage: '01a',
    gap: 6,
    rooms: [
      ['sa1', 2],
      ['ib1', 0, 0, 'N'],
      ['lb3', 1, 1, 'N'],
      ['ib2', 1, 2, 'E'],
      ['ga1', 1, 3, 'E'],
    ],
  },
  {
    id: 'pass',
    name: 'Frost Pass',
    stage: '03a',
    path: 's03_0_tile1__s03_0_tile1_pl',
    gap: 6,
    rooms: [
      ['sa1', 2],
      ['tc3', 0, 0, 'N'],
      ['na1', 3, 1, 'W'],
      ['lc1', 3, 1, 'E'],
      ['ic3', 0, 3, 'N'],
      ['ga1', 0, 4, 'N'],
    ],
  },
  {
    id: 'relay',
    path: 's06_0_byuk04__s06_0_byuk04_pl',
    name: 'Relay Station',
    stage: '06b',
    gap: 28,
    rooms: [
      ['sa1', 1],
      ['ib2', 1, 0, 'W'],
      ['xb2', 0, 1, 'W'],
      ['nb2', 0, 2, 'N'],
      ['nc2', 2, 2, 'S'],
      ['ic1', 1, 2, 'W'],
      ['ga1', 3, 5, 'W'],
    ],
  },
  {
    id: 'vault',
    name: 'Silent Vault',
    stage: '07a',
    gap: 6,
    rooms: [
      ['sa1', 0],
      ['ic1', 0, 0, 'S'],
      ['lc2', 0, 1, 'S'],
      ['td1', 0, 2, 'E'],
      ['na1', 2, 3, 'S'],
      ['lb1', 3, 3, 'E'],
      ['ga1', 0, 5, 'N'],
    ],
  },
]

export function recordsFor(level) {
  const records = level.rooms.map(([code, turn]) => [code, turn, [-1, -1, -1, -1]])
  level.rooms.forEach(([, , parent, dir], i) => {
    if (!i) return
    const d = 'NESW'.indexOf(dir)
    if (!(parent >= 0 && parent < i) || d < 0 || records[parent][2][d] !== -1)
      throw Error('Invalid link in ' + level.id)
    records[parent][2][d] = i
    records[i][2][d ^ 2] = parent
  })
  return records
}
