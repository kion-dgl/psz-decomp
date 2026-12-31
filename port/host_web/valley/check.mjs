import { readFileSync } from 'node:fs'
import { place, decodeSnapshot } from './assembly.js'
const read = (name) => readFileSync(new URL('../../web/valley/' + name, import.meta.url))
const { models, fields } = JSON.parse(read('terrain.json'))
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(read('field.wasm'))
let total = 0,
  fail = 0,
  overlap = 0
for (const [seed, preferred, records] of fields) {
  const { rooms, spans } = place(api, models, records, preferred)
  if (api.overlaps()) overlap++
  for (const [x, z, u, v, i, j] of spans) {
    total++
    const gap = Math.hypot(u - x, v - z)
    const dx = (u - x) / gap,
      dz = (v - z) / gap
    for (const w of [-2, -1, 0, 1, 2])
      for (let t = -1; t <= gap + 1; t += 0.125) {
        const k = api.locate(x + dx * t + w * dz, z + dz * t - w * dx)
        if (k !== (t < gap / 2 ? i : j)) {
          if (fail++ < 5) console.log(seed, rooms[i].code, rooms[j].code, t, k, i, j)
          break
        }
      }
  }
}
console.log(fields.length, total, fail, overlap)
if (fail || overlap) process.exitCode = 1

if (process.argv[2]) {
  const captures = JSON.parse(readFileSync(process.argv[2])).fixtures.filter(
    (f) => f.area_num === 1 && f.half_mode === 0,
  )
  for (const f of captures) {
    const records = f.rooms.map(({ code, rot, links }) => {
      const [k, v, id] = code.slice(-3)
      return [[1, 0, 'iltxnsg'.indexOf(k), 'abcdr'.indexOf(v), +id], rot, links]
    })
    const decoded = decodeSnapshot({ current: 0, records }, models)
    const { gap } = place(api, models, decoded)
    console.log(f.id, 'placed at gap', gap)
  }
}
