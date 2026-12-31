import { readFileSync, writeFileSync } from 'node:fs'
import { place } from './assembly.js'
const web = new URL('../../web/valley/', import.meta.url)
const {
  instance: { exports: api },
} = await WebAssembly.instantiate(readFileSync(new URL('field.wasm', web)))
for (const code of process.argv.slice(2)) {
  const path = new URL(code + '.json', web)
  const data = JSON.parse(readFileSync(path))
  let overlaps = 0,
    gaps = 0,
    links = 0
  data.fields = data.fields.filter(([seed, gap, records]) => {
    let field
    try {
      field = place(api, data.models, records, gap)
    } catch (e) {
      if (!e.message.includes('overlap')) throw e
      overlaps++
      return false
    }
    for (const [x, z, u, v, i, j] of field.spans) {
      const len = Math.hypot(u - x, v - z),
        dx = (u - x) / len,
        dz = (v - z) / len
      for (const w of [-2, -1, 0, 1, 2])
        for (let t = -1; t <= len + 1; t += 0.125) {
          if (api.locate(x + t * dx + w * dz, z + t * dz - w * dx) !== (t < len / 2 ? i : j)) {
            gaps++
            return false
          }
        }
    }
    links += field.spans.length
    return true
  })
  console.log(code, data.fields.length, links, overlaps, gaps)
  if (!data.fields.length) throw Error('No playable layouts in ' + code)
  writeFileSync(path, JSON.stringify(data))
}
