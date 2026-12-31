// Replay the native character's most recent running cycle while the DS
// simulation is parked at an open door. Never alter the game's vertex data.
export function captureStride(background, gl, gpu, w, h, bytes, batches, count) {
  const full = !!background
  const v = new Float32Array(bytes.buffer, bytes.byteOffset, bytes.byteLength / 4)
  const parts = []
  let body = false
  for (let i = 0; i < count; i++) {
    const offset = i * 12
    const first = batches.getUint32(offset + 4, true)
    const n = batches.getUint32(offset + 8, true)
    // Split the near character from the native room for the hallway.
    let near = true
    let left = Infinity,
      right = -Infinity,
      low = Infinity,
      high = -Infinity
    for (let j = first; j < first + n; j++) {
      const depth = v[j * 7 + 3]
      const x = v[j * 7] / depth,
        y = v[j * 7 + 1] / depth
      if (depth < 3.4 || depth > 8.4 || Math.abs(x) > 0.48 || Math.abs(y) > 0.98) {
        near = false
        break
      }
      left = Math.min(left, x)
      right = Math.max(right, x)
      low = Math.min(low, y)
      high = Math.max(high, y)
    }
    if (!Number.isFinite(left)) near = false
    if (near === full) continue
    if (n >= 90 && left < 0 && right > 0 && high - low > 0.25) body = true
    parts.push([
      first,
      n,
      batches.getInt16(offset, true),
      batches.getUint8(offset + 2),
      batches.getUint8(offset + 3),
    ])
  }
  if (full ? !parts.length : !body) return
  // Draw into the offscreen presentation canvas. The native color and depth
  // targets remain untouched. presentTo() repaints the canvas before display.
  if (gl.drawingBufferWidth < w || gl.drawingBufferHeight < h) return
  const height = full ? h : Math.min(256, h),
    width = Math.round((w * height) / h)
  const start = full ? 0 : Math.floor(width / 4),
    size = width - 2 * start
  const frame = background || document.createElement('canvas')
  if (frame.width !== size) frame.width = size
  if (frame.height !== height) frame.height = height
  const ctx = frame.getContext('2d')
  ctx.setTransform(1, 0, 0, 1, 0, 0)
  ctx.clearRect(0, 0, size, height)
  try {
    gl.bindFramebuffer(gl.FRAMEBUFFER, null)
    gl.viewport(0, 0, width, height)
    gl.clearColor(0, 0, 0, 0)
    gl.clear(gl.COLOR_BUFFER_BIT | gl.DEPTH_BUFFER_BIT)
    for (const [first, n, slot, pass, write] of parts) {
      if (pass) gl.enable(gl.BLEND)
      else gl.disable(gl.BLEND)
      gl.depthMask(!!write)
      gl.bindTexture(gl.TEXTURE_2D, gpu.texSlots[slot] || gpu.whiteTex)
      gl.drawArrays(gl.TRIANGLES, first, n)
    }
    ctx.translate(0, height)
    ctx.scale(1, -1)
    ctx.drawImage(gpu.canvas, start, gpu.canvas.height - height, size, height, 0, 0, size, height)
  } finally {
    gl.viewport(0, 0, w, h)
    gl.depthMask(true)
    gl.disable(gl.BLEND)
    gl.bindFramebuffer(gl.FRAMEBUFFER, gpu.fbo)
  }
  return frame
}
