import { relayDoors } from './relay-doors.js'
import { relayDeck, relayLights } from './relay.js'
import { snowfall } from './field-effects.js'
import { addSprings } from './lake-springs.js'
import { lakeSky } from './lake-horizon.js'
import { followField } from './lake-camera.js'
import { startPad, exitPad, padHeight, padAnimator } from './lake-route.js'
import * as T from './three.module.min.js'
import { levels, recordsFor } from './curated.js'
import { assemble, place, decodeSnapshot } from './assembly.js'
import { materials, build } from './terrain.js'
const el = (id) => document.getElementById(id)
const canvas = el('game'),
  radar = el('radar'),
  keys = new Set()
const qs = new URLSearchParams(location.search)
// Default follow values from the local port scripts/camera/psz_camera.gd.
const defaultPitch = Math.PI / 16,
  defaultDistance = 5,
  aimHeight = 1.15
const stageNames = [
  'Gurhacia Valley',
  'Ozette Wetlands',
  'Rioh Snowfield',
  'Makara Ruins',
  'Oblivion City Paru',
  'Arca Plant',
  'Dark Shrine',
]
const level = !location.hash && levels.find((l) => l.id === qs.get('level'))
const shore = level?.id === 'shore'
let deckHeight, animateRelay, animateSnow, animatePads, follow, animateSprings
const focus = new T.Vector3()
const requested = level?.stage || qs.get('stage') || '01a'
const generatedArca = ['06a', '06b'].includes(requested) && !level
let moveDoors
const relay = generatedArca || level?.id === 'relay'
const stage = /^0[1-7][ab]$/.test(requested) && (!location.hash || generatedArca) ? requested : '01a'
const stageName = stageNames[Number(stage[1]) - 1]
const picker = el('stage')
stageNames.forEach((name, i) => {
  for (const half of ['a', 'b']) {
    const code = '0' + (i + 1) + half
    picker.add(new Option(name + ' · ' + half.toUpperCase(), code))
  }
})
const group = document.createElement('optgroup')
group.label = 'Curated levels'
for (const l of levels) group.append(new Option(l.name + ' · ' + l.stage.toUpperCase(), l.id))
picker.append(group)
picker.value = level?.id || stage
picker.onchange = () => {
  if (levels.some((l) => l.id === picker.value)) return location.assign('?level=' + picker.value)
  location.assign(
    location.pathname + '?stage=' + picker.value + (Number.isInteger(seed) ? '&seed=' + seed : ''),
  )
}
el('area').textContent = stage.toUpperCase() + '　/　FIELD WALK'
document.title = stageName + ' · ' + stage.toUpperCase() + ' · Field walk'
if (level) {
  el('area').textContent = stage.toUpperCase() + '　/　CURATED'
  document.title = level.name + ' · ' + stageName
  el('new').textContent = 'Next level →'
}
let yaw = 0,
  pitch = defaultPitch,
  distance = defaultDistance,
  field,
  ground,
  api,
  scene,
  camera,
  renderer,
  player,
  palette,
  data
let current = -1,
  seed,
  spawn,
  phase = 0,
  backdrop,
  limbs = [],
  arrived = false

function explorer() {
  const body = new T.Group()
  function part(parent, geo, color, x, y, z) {
    const m = new T.Mesh(geo, new T.MeshLambertMaterial({ color, flatShading: true }))
    m.position.set(x, y, z)
    parent.add(m)
    return m
  }
  const box = (a, b, c) => new T.BoxGeometry(a, b, c)
  const ball = (r) => new T.DodecahedronGeometry(r)
  for (const side of [-1, 1]) {
    const leg = new T.Group(),
      arm = new T.Group()
    leg.position.set(side * 0.15, 0.82, 0)
    arm.position.set(side * 0.39, 1.4, 0)
    body.add(leg, arm)
    limbs.push([leg, arm, side])
    part(leg, box(0.24, 0.62, 0.25), 0x283645, 0, -0.3, 0)
    part(leg, box(0.27, 0.31, 0.4), 0x432f27, 0, -0.66, -0.05)
    part(arm, box(0.19, 0.53, 0.24), 0x166568, 0, -0.2, 0)
    part(arm, ball(0.14), 0x392d28, 0, -0.51, 0)
  }
  part(body, new T.CylinderGeometry(0.35, 0.42, 0.75, 8), 0x157071, 0, 1.14, 0)
  part(body, box(0.53, 0.57, 0.28), 0x683921, 0, 1.18, 0.33)
  part(body, box(0.56, 0.16, 0.31), 0xe5af60, 0, 1.38, 0.34)
  part(body, ball(0.39), 0xe37a2d, 0, 1.86, 0.02)
  part(body, box(0.51, 0.27, 0.2), 0x1a3540, 0, 1.85, -0.23)
  part(body, new T.CylinderGeometry(0.4, 0.42, 0.15, 10), 0xffba47, 0, 1.57, 0)
  const shadow = new T.Mesh(
    new T.CircleGeometry(0.6, 20),
    new T.MeshBasicMaterial({ color: 0x221a12, transparent: true, opacity: 0.38 }),
  )
  shadow.rotation.x = -Math.PI / 2
  shadow.position.y = 0.04
  body.add(shadow)
  return body
}

function environment() {
  scene = new T.Scene()
  renderer.autoClear = false
  scene.add(new T.HemisphereLight(0xfff3dd, 0x9b9589, 1.7))
  const sun = new T.DirectionalLight(0xffe0ae, 2.25)
  sun.position.set(35, 70, -40)
  scene.add(sun)
  backdrop = new T.Scene()
  const sky = new T.Mesh(
    new T.SphereGeometry(350, 40, 24),
    new T.ShaderMaterial({
      side: T.BackSide,
      depthWrite: false,
      vertexShader:
        'varying vec3 ray;void main(){ray=position;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}',
      fragmentShader:
        'varying vec3 ray;void main(){vec3 d=normalize(ray);float sun=pow(max(dot(normalize(vec3(.4,.23,-1.)),d),0.),320.);gl_FragColor=vec4(mix(vec3(1.,.86,.68),vec3(.20,.56,.8),smoothstep(0.,.65,d.y))+sun*vec3(1.,.72,.35),1.);}',
    }),
  )
  sky.renderOrder = -2
  backdrop.add(sky)
  if (data.sky.length) {
    const g = new T.BufferGeometry()
    const buf = new T.InterleavedBuffer(new Float32Array(shore ? lakeSky() : data.sky), 8)
    for (const [key, n, offset] of [
      ['position', 3, 0],
      ['uv', 2, 3],
      ['color', 3, 5],
    ])
      g.setAttribute(key, new T.InterleavedBufferAttribute(buf, n, offset))
    const horizon = palette[data.horizon]
    horizon.fog = false
    const rim = new T.Mesh(g, horizon)
    if (!shore) {
      rim.scale.set(1.22, 1.04, 1.22)
      rim.position.y = stage === '01a' ? -25 : -9
    }
    backdrop.add(rim)
  } else {
    backdrop.remove(sky)
    backdrop.background = new T.Color(
      { '04b': 0x25182d, '06a': 0x363650, '06b': 0x142a38, '07a': 0x090a1a, '07b': 0xe9dfd5 }[stage] ||
        0x21343d,
    )
  }
  player = explorer()
  player.scale.setScalar(0.83)
  scene.add(player)
}

function mount() {
  if (ground) {
    scene.remove(ground)
    ground.traverse((m) => {
      m.geometry?.dispose()
      if (m.isInstancedMesh) m.dispose()
    })
  }
  ground = build(field, data, palette, api)
  if (shore) animateSprings = addSprings(T, ground)
  if (level?.id === 'pass') animateSnow = snowfall(ground)
  if (relay) deckHeight = relayDeck(ground)
  scene.add(ground)
  if (relay) moveDoors = relayDoors(field, ground, palette)

  if (generatedArca) follow = followField(ground, palette, 'relay')
}
function start(entry, index = 0, destination = -1) {
  const [id, preferred, records] = entry
  field = generatedArca
    ? assemble(api, data.models, records, 28)
    : level
      ? assemble(api, data.models, records, preferred)
      : place(api, data.models, records, preferred)
  if (generatedArca && api.overlaps()) throw Error('Overlapping Arca chambers')
  if (level && api.overlaps()) throw Error('Overlapping rooms in ' + level.name)

  mount()
  seed = id
  const goal = field.rooms.find((r) => r.code === 'ga1')
  if (goal && !shore && !relay) {
    const pole = new T.Mesh(new T.CylinderGeometry(0.18, 0.45, 16, 8), palette.beacon)
    pole.position.set(goal.x, 8, goal.z)
    ground.add(pole)
  }
  const edge =
    field.spans.find(
      (s) => (s[4] === index && s[5] === destination) || (s[5] === index && s[4] === destination),
    ) || field.spans.find((s) => s[4] === index || s[5] === index)
  const [x, z, u, v] = edge[4] === index ? edge : [edge[2], edge[3], edge[0], edge[1]]
  const gap = Math.hypot(u - x, v - z)
  const dx = (u - x) / gap,
    dz = (v - z) / gap
  const back = generatedArca && field.rooms[index].code === 'sa1' ? 13 : 5
  spawn = { x: x - dx * back, z: z - dz * back, yaw: Math.atan2(dx, -dz) }
  if (api.locate(spawn.x, spawn.z) !== index) {
    spawn.x = x - dx
    spawn.z = z - dz
  }
  if (shore && index === 0 && destination < 0) spawn = { ...startPad }
  reset()
  if (id !== 'Live')
    history.replaceState(
      null,
      '',
      (level ? '?level=' + level.id : '?stage=' + stage + '&seed=' + id) +
        (index || destination >= 0 ? '&room=' + index + '&to=' + destination : ''),
    )
}
function reset() {
  player.position.set(spawn.x, 0, spawn.z)
  yaw = spawn.yaw
  player.rotation.y = -yaw
  current = -1
  arrived = false
  const portrait = shore && camera.aspect < 0.9
  pitch = portrait ? 0.265 : defaultPitch
  distance = portrait ? 7.8 : defaultDistance
  if (['shore', 'relay', 'pass'].includes(level?.id)) follow = followField(ground, palette, level.id)
}
function radarDraw() {
  const ctx = radar.getContext('2d')
  ctx.clearRect(0, 0, 360, 360)
  const xs = field.rooms.map((r) => r.x),
    zs = field.rooms.map((r) => r.z)
  const scale = 316 / (56 + Math.max(Math.max(...xs) - Math.min(...xs), Math.max(...zs) - Math.min(...zs)))
  ctx.save()
  ctx.translate(180, 180)
  ctx.scale(scale, scale)
  ctx.translate(-(Math.min(...xs) + Math.max(...xs)) / 2, -(Math.min(...zs) + Math.max(...zs)) / 2)
  ctx.lineWidth = 6
  ctx.strokeStyle = '#9cae93'
  for (const [x, z, u, v] of field.spans) {
    if (relay) ctx.strokeStyle = '#59ffd1'
    ctx.beginPath()
    ctx.moveTo(x, z)
    ctx.lineTo(u, v)
    ctx.stroke()
  }
  field.rooms.forEach(({ m, x, z, turn, code }, i) => {
    ctx.save()
    ctx.translate(x, z)
    ctx.rotate((turn * Math.PI) / 2)
    ctx.fillStyle = i === current ? '#7be4c3' : code === 'ga1' ? '#ffd26e' : '#859c9c'
    ctx.beginPath()
    for (const ring of m.rings) {
      ctx.moveTo(...ring[0])
      for (const p of ring) ctx.lineTo(...p)
      ctx.closePath()
    }
    ctx.fill('evenodd')
    ctx.restore()
  })
  if (shore) {
    ctx.beginPath()
    ctx.arc(exitPad.x, exitPad.z, 9 / scale, 0, Math.PI * 2)
    ctx.fillStyle = arrived ? '#7be4c3' : '#ffd26e'
    ctx.fill()
    ctx.lineWidth = 3 / scale
    ctx.strokeStyle = '#173337'
    ctx.stroke()
  }
  ctx.translate(player.position.x, player.position.z)
  ctx.rotate(yaw)
  ctx.scale(1 / scale, 1 / scale)
  ctx.fillStyle = 'white'
  ctx.strokeStyle = '#173337'
  ctx.lineWidth = 3
  ctx.beginPath()
  ctx.moveTo(0, -14)
  ctx.lineTo(10, 10)
  ctx.lineTo(0, 6)
  ctx.lineTo(-10, 10)
  ctx.closePath()
  ctx.stroke()
  ctx.fill()
  ctx.restore()
}

function controls() {
  el('reset').onclick = reset
  el('new').onclick = () => {
    if (level) return location.assign('?level=' + levels[(levels.indexOf(level) + 1) % levels.length].id)
    const list = data.fields.filter((e) => e[0] !== seed)
    start(list[Math.floor(Math.random() * list.length)])
  }
  addEventListener('keydown', (e) => {
    if (e.target === picker) return
    keys.add(e.code)
    if (e.code.startsWith('Arrow')) e.preventDefault()
  })
  addEventListener('keyup', (e) => keys.delete(e.code))
  addEventListener('blur', () => keys.clear())
  for (const b of document.querySelectorAll('[data-key]')) {
    b.onpointerdown = (e) => {
      b.setPointerCapture(e.pointerId)
      keys.add(b.dataset.key)
    }
    b.onlostpointercapture = () => keys.delete(b.dataset.key)
  }
  let drag
  canvas.onpointerdown = (e) => {
    canvas.setPointerCapture(e.pointerId)
    drag = e
  }
  canvas.onlostpointercapture = () => (drag = null)
  canvas.onpointermove = (e) => {
    if (!drag) return
    yaw += (e.clientX - drag.clientX) * 0.007
    pitch = T.MathUtils.clamp(pitch + (e.clientY - drag.clientY) * 0.006, 0.12, 1.3)
    drag = e
  }
  canvas.onwheel = (e) => (distance = T.MathUtils.clamp(distance + e.deltaY * 0.012, 4, 26))
}

function canStep(x, z) {
  return (shore ? api.footprint_room(x, z, 0.53) : api.locate(x, z)) >= 0
}

function tick(dt) {
  const has = (...k) => (k.some((s) => keys.has(s)) ? 1 : 0)
  yaw += dt * 2 * (has('ArrowRight') - has('ArrowLeft'))
  const a = has('KeyW', 'ArrowUp') - has('KeyS', 'ArrowDown'),
    b = has('KeyD') - has('KeyA')
  const fx = Math.sin(yaw),
    fz = -Math.cos(yaw)
  const pos = player.position
  const oldX = pos.x,
    oldZ = pos.z
  const speed = has('ShiftLeft', 'ShiftRight') ? 18 : 10
  if (a || b) {
    const angle = yaw + Math.atan2(b, a),
      steps = Math.ceil((dt * speed) / 0.15)
    const dx = (Math.sin(angle) * dt * speed) / steps,
      dz = (-Math.cos(angle) * dt * speed) / steps
    for (let i = 0; i < steps; i++) {
      if (canStep(pos.x + dx, pos.z + dz)) {
        pos.x += dx
        pos.z += dz
      } else if (canStep(pos.x + dx, pos.z)) pos.x += dx
      else if (canStep(pos.x, pos.z + dz)) pos.z += dz
    }
    player.rotation.y = -angle
  }
  const moved = Math.hypot(pos.x - oldX, pos.z - oldZ)
  phase += moved * 1.5
  for (const [leg, arm, side] of limbs) {
    leg.rotation.x = moved > 0.0001 ? side * 0.65 * Math.sin(phase) : 0
    arm.rotation.x = -leg.rotation.x
  }
  if (shore) {
    animatePads(dt)
    animateSprings(dt)
    if (data.pads?.start) pos.y = padHeight(pos.x, pos.z)
  }
  if (deckHeight) {
    const y = deckHeight(pos.x, pos.z)
    pos.y = Number.isFinite(y) ? y : 0
  }
  const id = api.locate(pos.x, pos.z)
  const reached = shore && !arrived && Math.hypot(pos.x - exitPad.x, pos.z - exitPad.z) < 2.1
  if ((id !== current || reached) && id >= 0) {
    current = id
    const code = field.rooms[id].code
    if (shore ? reached : code === 'ga1') arrived = true
    el('status').textContent = shore
      ? arrived && code === 'ga1'
        ? 'Exit reached'
        : 'Room ' +
          (current + 1) +
          ' of ' +
          field.rooms.length +
          ' · ' +
          (code === 'ga1' ? 'Find the warp' : code.toUpperCase())
      : (level ? 'Curated' : seed === 'Live' ? 'Snapshot' : 'Seed ' + seed) +
        '  ·  ' +
        code.toUpperCase() +
        '  ·  ' +
        (arrived ? 'Goal reached' : field.rooms.length + ' rooms')
    if (generatedArca)
      el('status').textContent += ' · ' + field.spans.length + ' corridors · Automatic doors'
  }
  const reach = (distance * Math.cos(pitch)) / Math.cos(defaultPitch)
  focus.set(pos.x, aimHeight + pos.y, pos.z)
  camera.position.set(pos.x - fx * reach, focus.y + reach * Math.tan(pitch), pos.z - fz * reach)
  if (follow) follow(camera, focus, dt)
  camera.lookAt(focus)
  backdrop.position.copy(camera.position)
  animateSnow?.(dt)
  moveDoors?.(pos, dt)
  animateRelay?.(dt)
  if (palette.lake) palette.lake.map.offset.x += dt * 0.012
  radarDraw()
  // Sky is a color pass only. No shell depth may occlude the field.
  renderer.clear()
  renderer.render(backdrop, camera)
  renderer.clearDepth()
  renderer.render(scene, camera)
}

async function boot() {
  renderer = new T.WebGLRenderer({ canvas, antialias: true })
  camera = new T.PerspectiveCamera(44, 1, 0.4, 500)
  function resize() {
    renderer.setPixelRatio(Math.min(devicePixelRatio, 1.6))
    renderer.setSize(canvas.clientWidth, canvas.clientHeight, false)
    camera.aspect = canvas.clientWidth / canvas.clientHeight
    camera.updateProjectionMatrix()
  }
  resize()
  addEventListener('resize', resize)
  const [wasm, terrain] = await Promise.all([
    fetch('field.wasm').then((r) => r.arrayBuffer()),
    fetch(stage === '01a' ? 'terrain.json' : stage + '.json').then((r) => r.json()),
  ])
  api = (await WebAssembly.instantiate(wasm)).instance.exports
  data = terrain
  data.stage = stage
  data.curated = Boolean(level || generatedArca)
  data.trimShells = generatedArca
  data.level = generatedArca ? 'relay' : level?.id
  if (level?.path) data.path = level.path
  palette = materials(data)
  if (relay && stage === '06b') animateRelay = relayLights(palette)
  if (shore) animatePads = padAnimator(palette)
  palette.beacon = new T.MeshBasicMaterial({ color: 0xffdf70, transparent: true, opacity: 0.85 })
  environment()
  controls()
  const entry = level
    ? [level.id, level.gap, recordsFor(level)]
    : data.fields.find((e) => e[0] === Number(qs.get('seed') || 28621)) || data.fields[0]
  if (location.hash.length > 1) {
    try {
      const live = JSON.parse(decodeURIComponent(location.hash.slice(1)))
      if (!live) throw Error('Open a Gurhacia A snapshot from the field preview.')
      const records = decodeSnapshot(live, data.models, stage)
      start(['Live', 8, records], live.current)
    } catch (e) {
      start(entry)
      el('error').hidden = false
      el('error').textContent = e.message + ' · Sample loaded'
      setTimeout(() => (el('error').hidden = true), 6500)
    }
  } else {
    const index = Number(qs.get('room') || 0)
    start(entry, Number.isInteger(index) && entry[2][index] ? index : 0, Number(qs.get('to') || -1))
  }
  let last = performance.now()
  function frame(now) {
    tick(Math.min(0.075, (now - last) / 1000))
    last = now
    requestAnimationFrame(frame)
  }
  requestAnimationFrame(frame)
}
boot().catch((e) => {
  el('error').hidden = false
  el('error').textContent = e.message
  console.error(e)
})
