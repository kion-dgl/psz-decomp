import { captureStride } from './arca-stride.js'
import * as T from './three.module.min.js'
import { GLTFLoader } from './GLTFLoader.js'
import { assemble, decodeSnapshot } from './assembly.js'
import { build, materials } from './terrain.js'
import { relayDoors } from './relay-doors.js'
import { followField } from './lake-camera.js'
import { relayDeck, relayLights } from './relay.js'
import { transform } from './landscape.js'

const asset = (name) => new URL(name, import.meta.url).href
async function load(name) {
  const r = await fetch(asset(name))
  if (!r.ok) throw Error('Missing corridor asset ' + name)
  return r
}

async function runner(id) {
  const group = id === 4 ? 'sm' : id === 5 ? 'sw' : id % 2 ? 'w' : 'm'

  const [{ scene }, clips] = await Promise.all([
    new GLTFLoader().loadAsync(asset('runner-' + id + '.glb')),
    load('runner-' + group + '.json').then((r) => r.json()),
  ])
  scene.traverse((m) => {
    if (m.isMesh) {
      const map = m.material.map
      if (map) map.magFilter = T.NearestFilter
      m.material = new T.MeshBasicMaterial({ map, side: T.DoubleSide })
    }
  })
  const mixer = new T.AnimationMixer(scene)
  function action(name) {
    const tracks = clips[name].map(([node, kind, time, values]) =>
      kind === 'rotation_3d'
        ? new T.QuaternionKeyframeTrack(node + '.quaternion', time, values)
        : new T.VectorKeyframeTrack(node + '.position', time, values),
    )
    return mixer.clipAction(new T.AnimationClip(name, -1, tracks)).play()
  }
  const idle = action('wait'),
    run = action('run')
  return {
    scene,
    update(dt, speed) {
      run.weight = speed
      idle.weight = 1 - speed
      mixer.update(dt)
    },
  }
}

function stick([keys, , x, y]) {
  if (x || y) return [x / 127, -y / 127]
  return [Number(!(keys & 16)) - Number(!(keys & 32)), Number(!(keys & 64)) - Number(!(keys & 128))]
}

export function movementOnly([keys, xy, , , , extra]) {
  // Active-low A, B, Select, Start, X and Y plus direct action bindings.
  return (keys & 15) === 15 && (xy & 0xc00) === 0xc00 && !extra
}

export function isEntrance(rooms, index) {
  return index === 0 || rooms[index]?.areaKey[2] === 5
}

// Only enter from a live, moving actor in the narrow approach to an open
// exit. Loading a map, warping and arriving in a room never start a walk.
export function approach(room, actor, last) {
  if (!last) return
  for (let dir = 0; dir < 4; dir++) {
    const to = room.links[dir]
    if (to < 0 || !(actor.mask & (1 << dir))) continue
    const dx = [0, 1, 0, -1][dir],
      dz = [-1, 0, 1, 0][dir]
    const along = actor.x * dx + actor.z * dz,
      side = actor.z * dx - actor.x * dz
    const advance = along - last.x * dx - last.z * dz
    if (along >= 17 && along < 25 && Math.abs(side) < 2.8 && advance > 0.025 && advance < 0.55)
      return { dx, dz, to, along, side }
  }
}

export async function arcaCrossing(ctx, game) {
  const [avatars, wasm, ...stages] = await Promise.all([
    Promise.all(Array.from({ length: 14 }, (_, i) => runner(i))),
    load('field.wasm')
      .then((r) => r.arrayBuffer())
      .then((b) => WebAssembly.instantiate(b)),
    ...['06a', '06b'].map((stage) => load(stage + '.json').then((r) => r.json())),
  ])
  const api = wasm.instance.exports,
    scene = new T.Scene(),
    camera = new T.PerspectiveCamera(41, 1, 0.08, 165)
  const banks = stages.map((data) => {
    Object.assign(data, { level: 'relay', hallOnly: true, curated: true })
    const palette = materials(data)
    return { data, palette, lights: data.stage === '06b' ? relayLights(palette) : () => {} }
  })
  let avatar
  const shadow = new T.Mesh(
    new T.CircleGeometry(0.67, 24),
    new T.MeshBasicMaterial({ transparent: true, opacity: 0.45, color: 0x170f20 }),
  )
  shadow.rotation.x = -Math.PI / 2
  scene.add(shadow)
  const focus = new T.Vector3(),
    target = new T.Vector3()
  let renderer,
    layout,
    ground,
    doors,
    lights,
    deck,
    follow,
    field,
    last,
    bridge,
    visible = false
  let pendingLayout,
    heading = 0,
    yaw = 0,
    stale = 0

  // Let the spawn turn into a running pose before handing off. The first
  // native movement tick still renders the previous standing pose.
  const runIn = 0.85
  const arrival = 64 + runIn
  const cycleLength = 16
  const frames = []
  let preview,
    playback = 0,
    backdrop,
    hallKey
  const overlay = new T.Scene(),
    ortho = new T.OrthographicCamera(-1, 1, 1, -1, 0, 2)
  const sprite = new T.Mesh(
    new T.PlaneGeometry(1, 2),
    new T.MeshBasicMaterial({ transparent: true, depthTest: false, depthWrite: false }),
  )
  sprite.position.z = -1
  overlay.add(sprite)
  function record(...args) {
    // The native room is visible through the end of the hall. Use the
    // pre-compositor pass so the game's loading fade never reaches it.
    const image = captureStride(backdrop?.image || document.createElement('canvas'), ...args)
    if (image) {
      if (!backdrop) {
        backdrop = new T.CanvasTexture(image)
        backdrop.colorSpace = T.SRGBColorSpace
        backdrop.generateMipmaps = false
        backdrop.minFilter = backdrop.magFilter = T.NearestFilter
      }
      backdrop.needsUpdate = true
      scene.background = backdrop
    }
    if (bridge) return
    const frame = captureStride(false, ...args)
    if (!frame) return
    const tex = new T.CanvasTexture(frame)
    tex.colorSpace = T.SRGBColorSpace
    tex.generateMipmaps = false
    tex.minFilter = tex.magFilter = T.NearestFilter
    tex.needsUpdate = true
    frames.push(tex)
    if (frames.length > cycleLength) frames.shift().dispose()
  }
  function clearStride() {
    for (const tex of frames) tex.dispose()
    frames.length = 0
    preview = null
    playback = 0
  }
  function reset() {
    clearStride()
    backdrop?.dispose()
    backdrop = null
    scene.background = null
    if (renderer) renderer.domElement.hidden = true
    visible = false
    last = bridge = null
    stale = 0
  }
  function mount(data, animate, records, current, id, classId) {
    field = assemble(api, data.models, decodeSnapshot({ records, current }, data.models, data.stage), 28)
    if (api.overlaps()) throw Error('Overlapping Arca field')
    hallKey = null
    lights = animate
    layout = id

    if (avatar) scene.remove(avatar.scene)
    avatar = avatars[classId] || avatars[0]
    scene.add(avatar.scene)
    avatar.scene.scale.setScalar(1.3)
    if (!renderer) {
      renderer = new T.WebGLRenderer({ antialias: false })
      const surface = renderer.domElement
      surface.id = 'arcaField'
      surface.style.cssText = 'position:absolute;z-index:1;pointer-events:none;image-rendering:pixelated'
      ctx.canvas.after(surface)
    }
    reset()
  }
  function selectHall(from, to, { data, palette }) {
    const key = from + '-' + to
    if (key === hallKey) return
    const spans = field.spans.filter(
      ([, , , , a, b]) => (a === from && b === to) || (a === to && b === from),
    )
    if (spans.length !== 1) throw Error('Missing room connector')
    const hall = { ...field, spans, hallOnly: true }
    if (ground) {
      scene.remove(ground)
      ground.traverse((m) => m.geometry?.dispose())
    }
    ground = build(hall, data, palette, api)
    deck = relayDeck(ground)
    follow = followField(ground, palette, 'relay')
    doors = relayDoors(hall, ground, palette)
    scene.add(ground)
    hallKey = key
  }
  function observe(snap, input, classId) {
    const r = snap?.rooms[snap.current],
      half = r?.areaKey[1]
    if (!r) {
      if (++stale > 75) reset()
      return
    }
    if (r.areaKey[0] !== 6 || ![0, 2].includes(half)) return reset()
    if (isEntrance(snap.rooms, snap.current)) return reset()
    const p = game.psz_web_arca_actor()
    if (!p) {
      if (++stale > 75) reset()
      return
    }
    stale = 0
    const raw = new Int32Array(game.memory.buffer, p, 6)
    const records = snap.rooms.map((r) => [r.areaKey, r.rotation, r.links])
    const id = JSON.stringify(records)
    // The new room table can be installed one tick before the old actor
    // is replaced. Never use that stale position or heading for the camera.
    if (pendingLayout !== id) {
      pendingLayout = id
      return
    }
    if (Math.max(Math.abs(raw[0]), Math.abs(raw[1])) > 30 * 4096) return
    if (id !== layout) {
      const { data, lights: animate } = banks[half / 2]
      mount(data, animate, records, snap.current, id, classId)
    }
    const room = field.rooms[snap.current]
    const [x, z] = transform(room, raw[0] / 4096, raw[1] / 4096)
    const actor = {
      x: x - room.x,
      z: z - room.z,
      mask: raw[2],
      current: snap.current,
      worldX: x,
      worldZ: z,
    }
    if (bridge) {
      if (snap.current === bridge.to) {
        bridge.arrived++
        // The destination table precedes the end of the spawn animation.
        // Keep stepping under the walk until the native actor can move.
        bridge.spawn ??= { x, z }
        const moved = Math.hypot(x - bridge.spawn.x, z - bridge.spawn.z) >= runIn
        if (!moved && bridge.arrived < 26) return
        bridge.ready = true
        if (bridge.t < arrival) return
        return reset()
      } else {
        if (snap.current !== bridge.from || ++bridge.frames > 65) reset()
        return
      }
    }
    // Native Up is expressed in local room coordinates. Rotate it into
    // the assembled field. Controls are never remapped inside a room.
    yaw = Math.PI + (room.turn * Math.PI) / 2 - (raw[3] * Math.PI) / 32768
    const exit =
      !raw[5] && movementOnly(input) && approach(r, actor, last?.current === actor.current ? last : null)
    last = actor
    const [h, v] = stick(input)
    if (!exit || isEntrance(snap.rooms, exit.to) || Math.hypot(h, v) < 0.2) {
      if (preview) reset()
      return
    }
    selectHall(snap.current, exit.to, banks[half / 2])
    preview = exit
    avatar.scene.position.set(x, 0, z)
    if (!backdrop || !frames.length) return
    if (exit.along > 19) {
      visible = true
      renderer.domElement.hidden = false
    }
    if (exit.along < 22.8) return
    heading = Math.atan2(exit.dx, exit.dz)
    playback = Math.max(0, frames.length - 1)
    bridge = {
      ...exit,
      yaw,
      heading,
      from: snap.current,
      arrived: 0,
      frames: 0,
      x: room.x,
      z: room.z,
      t: exit.along,
      input,
    }
    visible = true
    renderer.domElement.hidden = false
  }

  function travel(dt, input) {
    const c = bridge
    const [h, v] = stick(input),
      sin = Math.sin(yaw),
      cos = Math.cos(yaw)
    const dx = h * cos + v * sin,
      dz = h * sin - v * cos
    const forward = dx * c.dx + dz * c.dz,
      right = dz * c.dx - dx * c.dz
    const step = (7 * dt) / Math.max(1, Math.hypot(h, v))
    c.t += step * (c.commit ? Math.max(0, forward) : forward)
    c.side = T.MathUtils.clamp(c.side + step * right, -2.45, 2.45)
    if (c.t < c.along) {
      reset()
      return
    }
    // Start the actual room load under the far door. Leave enough walking
    // distance to cover the game's unload, spawn and fade frames.
    if (c.t >= 36) c.commit = true
    if (c.commit) {
      const blend = T.MathUtils.smoothstep(c.t, 36, arrival)
      c.side = T.MathUtils.lerp(c.side, 0, blend)
      c.t = Math.min(c.t, c.ready ? arrival : 50)
    }
  }
  function draw(ms) {
    if (!visible || !last) return
    const surface = renderer.domElement
    surface.style.opacity = bridge ? 1 : T.MathUtils.smoothstep(preview.along, 19, 22.8)
    const dt = Math.min(ms * 0.001, 0.065)
    let x = last.worldX,
      z = last.worldZ
    if (bridge) {
      const c = bridge
      x = c.x + c.dx * c.t - c.dz * c.side
      z = c.z + c.dz * c.t + c.dx * c.side
    }
    const pos = avatar.scene.position
    const floorY = deck(x, z)
    target.set(x, Number.isFinite(floorY) ? floorY : 0, z)
    const dx = x - pos.x,
      dz = z - pos.z
    const d = Math.hypot(dx, dz)
    if (d > 0.035) heading = Math.atan2(dx, dz)
    pos.lerp(target, 1 - Math.exp(-dt * 21))
    const speed = Math.min(1, d * 3.3)
    avatar.update(dt, speed)
    avatar.scene.rotation.y = heading
    shadow.position.set(pos.x, pos.y + 0.04, pos.z)
    focus.copy(pos)
    focus.y += 1.5
    camera.position.set(pos.x - 5.25 * Math.sin(yaw), pos.y + 2.51, pos.z + 5.25 * Math.cos(yaw))
    // Keep the same framing through doorway trim, low railings and wall
    // backs. Use the clearance sweep to clip foreground obstructions
    // instead of letting it push the camera inside the player.
    camera.near = 0.08
    const reach = camera.position.distanceTo(focus)
    follow(camera, focus, dt)
    const clearance = camera.position.distanceTo(focus)
    camera.position.sub(focus).setLength(reach).add(focus)
    // Preserve the floor intersection of the bottom ray at minimum clearance.
    const floorDepth = (2.51 * reach) / (1.01 + 5.25 * Math.tan(T.MathUtils.degToRad(camera.fov / 2)))
    camera.near = T.MathUtils.clamp(reach - clearance + 0.1, 0.08, floorDepth - 0.35)
    camera.updateProjectionMatrix()
    camera.lookAt(focus)
    doors(pos, dt, bridge ? null : last, bridge?.ready ? undefined : preview.to)
    // The hall fills the frame when the background switches. Gradually
    // restore the destination camera framing as we approach its spawn.
    const zoom = bridge
      ? bridge.arrived
        ? 0.76 + 0.24 * T.MathUtils.smoothstep(bridge.t, 49, arrival)
        : 1 + 0.18 * T.MathUtils.smoothstep(bridge.t, 23, 34)
      : 1
    backdrop.repeat.setScalar(1 / zoom)
    backdrop.offset.set(0.5 * (1 - 1 / zoom), 0.75 * (1 - 1 / zoom))
    backdrop.updateMatrix()
    lights(dt)
    const canvas = ctx.canvas
    const bounds = canvas.getBoundingClientRect(),
      parent = canvas.offsetParent?.getBoundingClientRect()
    if (parent) {
      surface.style.left = bounds.left - parent.left + 'px'
      surface.style.top = bounds.top - parent.top + 'px'
      surface.style.width = bounds.width + 'px'
      surface.style.height = bounds.height + 'px'
    }
    const width = Math.min(960, canvas.width),
      height = Math.round((width * canvas.height) / canvas.width)
    if (renderer.domElement.width !== width || renderer.domElement.height !== height) {
      renderer.setSize(width, height, false)
      camera.aspect = width / height
      camera.updateProjectionMatrix()
    }
    const native = bridge
      ? frames.length && Math.cos(yaw - bridge.yaw) > 0.85 && Math.cos(heading - bridge.heading) > 0.6
      : !!frames.length
    avatar.scene.visible = !native
    shadow.visible = !native
    renderer.render(scene, camera)
    if (native) {
      if (bridge && speed > 0.1) playback = (playback + dt * 30) % frames.length
      sprite.scale.x = 1
      sprite.material.map = bridge ? frames[Math.floor(playback)] : frames[frames.length - 1]
      renderer.autoClear = false
      renderer.render(overlay, ortho)
      renderer.autoClear = true
    }
  }
  function control(input, dt) {
    const [keys, , , , rx] = input
    if (Math.abs(rx) > 20) yaw += (rx / 127) * dt * 0.0026
    if (!(keys & 512)) yaw -= dt * 0.002
    if (!(keys & 256)) yaw += dt * 0.002
    if (bridge && !bridge.commit && !movementOnly(input)) {
      reset()
      return input
    }
    if (bridge) travel(Math.min(dt, 65) / 1000, input)
    if (bridge) {
      if (!bridge.commit) return null
      if (bridge.ready && bridge.t < arrival) return null
      if (bridge.arrived)
        return movementOnly(input) || bridge.t >= arrival ? input : [1023, 0x2c00, 0, 0, 0, 0]
      const [k, , lx, ly] = bridge.input
      return [k | 0x30f, 0x2c00, lx, ly, 0, 0]
    }
    return input
  }
  return {
    record,
    get recording() {
      return !!preview && (!bridge || bridge.arrived > 0)
    },
    observe,
    draw,
    reset,
    control,
    get visible() {
      return visible
    },
    get active() {
      return !!bridge
    },
    get committing() {
      return !!bridge?.commit
    },
  }
}
