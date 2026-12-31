import * as T from './three.module.min.js'

// The original wall is a 10 x 12 (or 12.5) quad sampling the middle
// half of its atlas. Move only the portion inside relayHall's cutout.
export function relayDoors(field, ground, palette) {
  const doors = []
  function panel(index, x, z, dx, dz) {
    const room = field.rooms[index],
      entry = field.hallOnly || room.code === 'sa1'
    const orange = Object.keys(room.m.chamber).some((k) => k.includes('_door'))
    const key = orange
      ? Object.keys(palette).find((k) => k.includes('_door03__'))
      : Object.keys(room.m.chamber).find((k) => k.includes('_bdoo'))
    const bottom = room.code[1] === 'c' || room.code === 'ga1' ? 0 : -0.5
    const geometry = new T.PlaneGeometry(7.2, 7.8)
    const { position, uv } = geometry.attributes
    geometry.setAttribute(
      'color',
      new T.Float32BufferAttribute(
        Array(4)
          .fill(orange ? [1.4, 0.6, 0.14] : [0.52, 1.17, 0.82])
          .flat(),
        3,
      ),
    )
    const mesh = new T.Mesh(geometry, palette[key])
    mesh.position.set(x + dx * (entry ? 0 : 8.5), 3.9, z + dz * (entry ? 0 : 8.5))
    mesh.rotation.y = Math.atan2(dx, dz)
    geometry.computeBoundingSphere()
    mesh.userData.slidingDoor = true
    ground.add(mesh)
    function lift(t) {
      const y = 7.8 * t * t * (3 - 2 * t)
      mesh.visible = t < 1
      for (let k = 0; k < 4; k++) {
        if (k >= 2) position.setY(k, y - 3.9)
        if (orange) uv.setXY(k, 0.5 + position.getX(k) / 19, 0.26 + ((k < 2 ? 7.8 - y : 0) * 0.48) / 7.8)
        else uv.setXY(k, 0.5 + position.getX(k) / 20, ((k < 2 ? 7.8 - y : 0) - bottom) / (12 - bottom))
      }
      position.needsUpdate = uv.needsUpdate = true
    }
    lift(0)
    doors.push({
      index,
      dir: dx === 1 ? 1 : dx === -1 ? 3 : dz === 1 ? 2 : 0,
      mesh,
      lift,
      t: 0,
      open: false,
    })
  }
  for (const [x, z, u, v, i, j] of field.spans) {
    const dx = Math.sign(u - x),
      dz = Math.sign(v - z)
    panel(i, x, z, dx, dz)
    panel(j, u, v, -dx, -dz)
  }
  return (pos, dt, actor, waitingFor) => {
    for (const door of doors) {
      const p = door.mesh.position
      const distance = Math.hypot(pos.x - p.x, pos.z - p.z)
      door.open =
        door.index !== waitingFor &&
        (actor?.current !== door.index || actor.mask & (1 << door.dir)) &&
        distance < (door.open ? 13 : 9)
      const t = Math.min(1, Math.max(0, door.t + dt * (door.open ? 2.5 : -1.6)))
      if (t !== door.t) door.lift(t)
      door.t = t
    }
  }
}
