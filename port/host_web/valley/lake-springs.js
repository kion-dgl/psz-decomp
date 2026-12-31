// Rock face XZ, height, direction, throw and width. The basin and spray
// share the same landing coordinates. Start each sheet inside its cliff.
const springs = [
  [19.81, -30, 6, -1, 0, 3.9, 1.65],
  [-28.4, -10, 8, 1, 0, 3.7, 0.72],
  [-52.7, -114, 5, 1, 0, 4.3, 1.2],
  [9, -158.58, 5, 0, 1, 4.4, 0.85],
  [95, -119.75, 6, 0, -1, 3.4, 1.9],
]

export function poolBed(x, z, height) {
  for (const [a, b, , dx, dz, reach] of springs) {
    const d = Math.hypot(x - a - dx * reach, z - b - dz * reach)
    if (d < 7) height = Math.min(height, -3.8 + Math.max(0, d - 2) * 1.1)
  }
  return height
}

export function addSprings(T, ground) {
  const positions = [],
    uv = [],
    indices = []
  const count = springs.length
  const drops = new T.InstancedMesh(
    new T.OctahedronGeometry(1),
    new T.MeshBasicMaterial({ color: 0xd6fafa }),
    count * 32,
  )
  const rings = new T.InstancedMesh(
    new T.RingGeometry(0.95, 1, 24),
    new T.ShaderMaterial({
      transparent: true,
      depthWrite: false,
      vertexShader: `attribute float strength;
      varying float alpha;
      void main(){
        alpha=strength;
        gl_Position=projectionMatrix*modelViewMatrix*instanceMatrix*vec4(position,1.);
      }`,
      fragmentShader: `varying float alpha;
      void main(){
        gl_FragColor=vec4(.72,1.,1.,alpha);
        #include <colorspace_fragment>
      }`,
    }),
    count * 3,
  )
  const strength = new T.InstancedBufferAttribute(new Float32Array(count * 3), 1)
  rings.geometry.setAttribute('strength', strength)
  rings.geometry.rotateX(-Math.PI / 2)
  for (const mesh of [drops, rings]) {
    mesh.frustumCulled = false
    mesh.instanceMatrix.setUsage(T.DynamicDrawUsage)
  }
  for (const [i, [x, z, h, dx, dz, reach, width]] of springs.entries()) {
    // Time is linear along the horizontal axis. Vertical speed increases
    // throughout the fall. Two crossed ribbons keep thin streams legible
    // when looking across the lake along a cliff.
    for (const direction of [-1, 1]) {
      for (let row = 0; row <= 24; row++) {
        const t = row / 24
        const j = positions.length / 3
        for (const side of [-1, 1]) {
          const s = width * side * (0.55 - 0.16 * t)
          const r = (reach + 1) * t - 1 + direction * s * 0.25
          positions.push(x + dx * r - dz * s, h - (h + 2) * t * t, z + dz * r + dx * s)
          uv.push((side + 1) / 2, t + i * 3)
        }
        if (row) indices.push(j - 2, j - 1, j, j, j - 1, j + 1)
      }
    }
  }
  const geo = new T.BufferGeometry()
  geo.setAttribute('position', new T.Float32BufferAttribute(positions, 3))
  geo.setAttribute('uv', new T.Float32BufferAttribute(uv, 2))
  geo.setIndex(indices)
  const clock = { value: 0 }
  const flow = new T.ShaderMaterial({
    uniforms: { clock },
    transparent: true,
    depthWrite: false,
    side: T.DoubleSide,
    vertexShader: `varying vec2 v;
      void main(){v=uv;gl_Position=projectionMatrix*modelViewMatrix*vec4(position,1.);}`,
    fragmentShader: `varying vec2 v;
      uniform float clock;
      void main(){
        float t=mod(v.y,3.);
        float u=v.x+.022*sin(v.y*24.-clock*5.);
        float edge=smoothstep(0.,.12,min(u,1.-u));
        float striation=sin(u*32.+1.4*sin(u*19.)+v.y);
        float glint=sin(21.*v.y-clock*13.+floor(u*13.)*7.);
        float foam=smoothstep(.9,1.,t);
        float light=clamp(.42+.32*striation+.25*glint+foam,0.,1.);
        vec3 rgb=mix(vec3(.18,.54,.55),vec3(.88,1.,.95),light);
        gl_FragColor=vec4(rgb,edge*(.22+.52*light)*smoothstep(-.85,.02,striation+.34*glint+foam));
        #include <colorspace_fragment>
      }`,
  })
  flow.forceSinglePass = true
  const sheet = new T.Mesh(geo, flow)
  ground.add(sheet, drops, rings)
  const pose = new T.Object3D()
  return (dt) => {
    clock.value += dt
    const now = clock.value
    for (const [i, [x, z, , dx, dz, reach, width]] of springs.entries()) {
      const a = x + dx * reach,
        b = z + dz * reach
      for (let k = 0; k < 32; k++) {
        const angle = k * 2.4 + i
        const t = (now * (1.7 + 0.6 * Math.sin(angle)) + k * 0.317) % 1
        const r = t * (0.58 + 0.23 * Math.sin(4 * angle))
        const size = 0.024 + 0.038 * (1 - t)
        pose.position.set(
          a + r * Math.cos(angle) - dz * width * 0.38 * Math.sin(k),
          -1.96 + 1.95 * t * (1 - t),
          b + r * Math.sin(angle) + dx * width * 0.38 * Math.sin(k),
        )
        pose.scale.set(size, size * (1 + Math.abs(2 * t - 1)), size)
        pose.updateMatrix()
        drops.setMatrixAt(i * 32 + k, pose.matrix)
      }
      for (let k = 0; k < 3; k++) {
        const t = (now * 0.63 + k / 3 + i * 0.23) % 1
        pose.position.set(a, -1.96, b)
        pose.scale.setScalar(0.2 + 1.2 * t)
        pose.updateMatrix()
        strength.setX(i * 3 + k, 0.72 * (1 - t))
        rings.setMatrixAt(i * 3 + k, pose.matrix)
      }
    }
    strength.needsUpdate = true
    rings.instanceMatrix.needsUpdate = drops.instanceMatrix.needsUpdate = true
  }
}
