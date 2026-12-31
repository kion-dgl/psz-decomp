// After a web build: CC=clang node port/host_web/tests/arca.cjs path/to/psz-us.nds
// This checks game state and input. Inspect the WebGL output separately.
const fs = require('node:fs'), path = require('node:path'), os = require('node:os')
const assert = require('node:assert/strict')
const { execFileSync } = require('node:child_process')
const rom = fs.readFileSync(process.argv[2])
const port = path.resolve(__dirname, '../..')
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'arca-test-'))
function compile() {
  const run = (name, args) => execFileSync(name, args, { cwd: port, stdio: 'inherit' })
  const obj = 'build/web_obj/'
  const units = fs.readdirSync(path.join(port, obj))
    .filter(x => /^(psz_game.*|wasm_rt_web)\.o$/.test(x)).map(x => obj + x)
  try {
    run(process.env.CC || 'clang', ['--target=wasm32-unknown-unknown', '-nostdlib', '-nostdinc',
      '-c', '-O2', '-Ihost_web/sysinc', '-Ibuild/w2c_web', '-Ihost_mac', '-Ihost_web',
      '-Wno-incompatible-pointer-types', 'host_web/tests/arca.c', '-o', tmp + '/test.o'])
    run(process.env.WASM_LD || 'wasm-ld', ['--no-entry', '--export-memory',
      '--initial-memory=268435456', '--max-memory=268435456', '-z', 'stack-size=2097152',
      ...units, tmp + '/test.o', '-o', tmp + '/test.wasm'])
    return new WebAssembly.Module(fs.readFileSync(tmp + '/test.wasm'))
  } finally {
    fs.rmSync(tmp, { recursive: true, force: true })
  }
}
const mod = compile()
function run(seed, sideB, start, end, input, expected, area=6) {
  let frame = 0, mem
  const save = Buffer.alloc(512 * 1024, 255)
  const env = Object.fromEntries(WebAssembly.Module.imports(mod).map(i => [i.name, () => 0]))
  Object.assign(env, {
    js_gpu_init: () => 1, js_gpu_render: () => 1, js_gpu_composite: () => 1,
    js_now_ms: () => frame * 33 + seed,
    js_trap: v => { throw Error('trap ' + v + ' at ' + frame) },
    js_rom_read: (o,p,n) => rom.copy(mem,p,o,o+n),
    js_save_read: (o,p,n) => save.copy(mem,p,o,o+n),
    js_save_write: (o,p,n) => mem.copy(save,o,p,p+n)
  })
  const a = new WebAssembly.Instance(mod, { env }).exports
  mem = Buffer.from(a.memory.buffer)
  assert.equal(a.psz_web_init(rom.length), 1)
  a.psz_web_set_scale(1)
  a.psz_web_set_renderer(1)
  a.psz_web_native_field(1)
  if ((area === 6 && seed === 11) || (area === 4 && !sideB)) a.psz_web_set_camera_opts(0,100)
  const route = []
  let stopped, previous
  for (; frame < end; frame++) {
    assert(a.drive(frame, area, sideB, (frame > 1330 || area !== 6 ? input(frame) : 0) | (frame === start + 5 ? 4 : 0)))
    if (frame < start) continue
    const map = a.psz_web_field_snapshot(), actor = a.psz_web_arca_actor()
    assert(map && actor, 'lost control or started a transition at ' + frame)
    assert.equal(mem[map+2], area)
    assert.equal(mem[map+6], sideB ? 2 : 0)
    const room = mem[map+1]
    if (frame >= start+10) {
      const hud = a.psz_web_field_map_ptr()
      const rec = map + 2 + 52 * room
      const col = mem.readInt8(rec+46), row = mem.readInt8(rec+47)
      assert.equal(mem.readInt32LE(hud), 1, 'overview closed')
      assert.equal(mem.readInt32LE(hud+12), col, 'missing current map column')
      assert.equal(mem.readInt32LE(hud+16), row, 'missing current map row')
      const pin = a.psz_web_arca_map()
      assert(pin)
      let x = mem.readInt32LE(pin)/4096, z = mem.readInt32LE(pin+4)/4096
      for (let i=0; i<mem[rec+36]; i++) [x,z] = [-z,x]
      x += col*84
      z += row*84
      if (previous) assert(Math.hypot(x-previous.x,z-previous.z)<1, 'map pin jumped at '+frame)
      previous = {x,z}
    }
    if (route.at(-1) !== room) route.push(room)
    if (seed === 4 && end === 2100 && frame >= 1822 && frame <= 1850) {
      const x = mem.readInt32LE(actor)
      assert(x < -39 * 4096)
      stopped ??= x
      assert.equal(x, stopped)
    }
  }
  assert.deepEqual(route, expected)
  console.log('PASS', area, sideB ? 'B' : 'A', seed, route)
}
run(4, false, 1510, 2100, f => f <= 1820 ? 64 : f <= 1850 ? 0 : 128, [1])
run(11, false, 1510, 2460, f => f > 2047 ? 16 : 64, [1,2,3])
run(2, true, 1940, 2490, () => 64, [1,3])
run(4, false, 1510, 2330, f => f <= 1960 ? 64 : f <= 1990 ? 0 : 128, [1,3,1])

run(11, false, 1550, 2160, f => f>1903?128:64, [1,2,1], 7)
run(9, true, 2300, 2800, f => f>2585?128:64, [1,3,1], 7)
run(4, false, 1480, 2110, f => f>1875 ? 128 : f > 1550 && f < 1582 ? 96 : 64, [1,3,1], 4)
run(3, true, 2040, 2600, f => f>2359?128:64, [1,2,1], 4)
