import { readFileSync } from 'node:fs'
import { landscape } from './landscape.js'
import { place } from './assembly.js'
const read = (name) => readFileSync(new URL('../../web/valley/' + name, import.meta.url))
const data = JSON.parse(read('terrain.json'))
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(read('field.wasm'))
let tested = 0
const categories = [0, 0, 0]
const wetKeys = Object.values(data.models).filter((m) => m.wet).length
if (wetKeys !== 9 || Object.keys(data.models).length !== 18)
  throw Error('Re-export the Valley A terrain cache')

for (const [seed, gap, records] of data.fields) {
  const field = place(api, data.models, records, gap)
  for (const [, , , , i, j] of field.spans)
    categories[Number(field.rooms[i].m.wet) + Number(field.rooms[j].m.wet)]++
  let tri = []
  landscape(field, data, (key, p, uv, col) => {
    if (![...p, ...uv, ...col].every(Number.isFinite)) throw Error('Invalid vertex at seed ' + seed)
    if (key === 'lake') {
      if (p[1] !== -2) throw Error('Water level changed')
      return
    }
    if (key.includes('reaf')) return
    tri.push(p)
    if (tri.length !== 3) return
    const [a, b, c] = tri
    tri = []
    const y = (a[1] + b[1] + c[1]) / 3
    if (y <= 0.25 || y >= 3) return
    tested++
    const id = api.locate((a[0] + b[0] + c[0]) / 3, (a[2] + b[2] + c[2]) / 3)
    if (id >= 0) throw Error('Check ' + key + ' in room ' + id + ' at seed ' + seed)
  })
}
console.log(data.fields.length, 'layouts,', tested, 'scenery triangle centers checked')
// With the same layout, a completely dry field must emit no lake geometry.
const [seed, gap, records] = data.fields[0]
const field = place(api, data.models, records, gap)
for (const wet of [false, true]) {
  let vertices = 0
  for (const room of field.rooms) room.m = { ...room.m, wet }
  landscape(field, data, (key) => {
    if (key === 'lake') vertices++
  })
  if (Boolean(vertices) !== wet) throw Error('Unexpected water coverage for seed ' + seed)
}
console.log('dry, mixed, wet connectors', categories)
