import * as T from './three.module.min.js'

function obstacles(ground, palette, level) {
  const faces = []
  const names = new Map(Object.entries(palette).map(([name, mat]) => [mat, name]))
  for (const m of ground.children) {
    const name = names.get(m.material)
    if (m.userData.slidingDoor || !name || name === 'beacon') continue
    if (level === 'shore' && !/_rock1__|_reaf1__/.test(name)) continue
    if (level === 'pass' && !/_tree[34]__|_lamp1__/.test(name)) continue
    const p = m.geometry.attributes.position
    for (let i = 0; i < p.count; i += 3) {
      const tri = [0, 1, 2].map((k) => new T.Vector3().fromBufferAttribute(p, i + k))
      const bounds = new T.Box3().setFromPoints(tri)
      // Short tufts on the path can be walked through.
      if (bounds.max.y > (name.includes('_reaf1__') ? 1.4 : 0))
        faces.push({ tri, bounds, surface: new T.Triangle(...tri) })
    }
  }
  return faces
}

// A single ray through the player misses narrow rock tips that can hide
// the feet or head. Sweep a rectangle covering both avatar and near plane.
export function followField(ground, palette, level = 'shore') {
  const faces = obstacles(ground, palette, level)
  const direction = new T.Vector3(),
    side = new T.Vector3(),
    up = new T.Vector3(),
    p = new T.Vector3()
  const closest = new T.Vector3()
  let length = Infinity
  return (camera, focus, dt) => {
    direction.subVectors(camera.position, focus)
    const wanted = direction.length()
    direction.normalize()
    side.crossVectors(camera.up, direction).normalize()
    up.crossVectors(direction, side)
    const width = Math.max(0.54, camera.near * Math.tan((camera.fov * Math.PI) / 360) * camera.aspect)
    // Ease into an obstruction before it crosses the centreline. Bound
    // each triangle by its distance to the focus and projections onto
    // the camera axes. The lateral margin increases with distance so
    // a one-degree turn has a similar effect at different zoom levels.
    const radius = Math.hypot(width, 1.24)
    let limit = wanted
    for (const { tri, bounds, surface } of faces) {
      if (bounds.distanceToPoint(focus) > limit + radius + 0.5) continue
      let near = Infinity,
        back = Infinity,
        left = Infinity,
        right = Infinity,
        top = Infinity,
        bottom = Infinity
      for (const v of tri) {
        p.subVectors(v, focus)
        const z = p.dot(direction),
          x = p.dot(side),
          y = p.dot(up)
        near = Math.min(near, z)
        back = Math.min(back, -z)
        left = Math.min(left, -x - width)
        right = Math.min(right, x - width)
        top = Math.min(top, y - 0.88)
        bottom = Math.min(bottom, -y - 1.24)
      }
      const radial = surface.closestPointToPoint(focus, closest).distanceTo(focus) - radius
      const gap = Math.max(0, back, left, right, top, bottom)
      const contact = Math.max(radial, near) + Math.min(3, 18 / Math.max(1, radial)) * gap
      limit = Math.min(limit, Math.max(level === 'relay' ? 0.85 : 2.4, contact - 0.5))
    }
    // Contract immediately. Ease back to the requested zoom after a turn.
    length = limit < length || !dt ? limit : T.MathUtils.damp(length, limit, 6, dt)
    camera.position.copy(focus).addScaledVector(direction, length)
  }
}
