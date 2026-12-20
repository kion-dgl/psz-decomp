// Reduce the single-mesh Dairon GLB for the desktop pack. The office camera
// looks across the desk, so keep his entire upper body and gloves unchanged.
import { readFileSync, writeFileSync } from 'node:fs';
import { createRequire } from 'node:module';
import { resolve } from 'node:path';

const [, , godot, source, target] = process.argv;
if (!target || resolve(source) === resolve(target))
  throw Error('Usage: node rig_game.mjs PSZ_GODOT DAIRON_RIGGED.glb DAIRON_GAME.glb');
const { MeshoptSimplifier: meshopt } = createRequire(resolve(godot, 'package.json'))('meshoptimizer');
await meshopt.ready;
const data = readFileSync(source);
const end = 20 + data.readUInt32LE(12);
const doc = JSON.parse(data.subarray(20, end));
const bin = data.subarray(end + 8);
const views = doc.bufferViews.map(v => bin.subarray(v.byteOffset || 0, (v.byteOffset || 0) + v.byteLength));
const [primitive] = doc.meshes[0].primitives;
const attr = primitive.attributes;
const pos = doc.accessors[attr.POSITION], idx = doc.accessors[primitive.indices];
if (doc.meshes.length !== 1 || doc.meshes[0].primitives.length !== 1 ||
    idx.componentType !== 5125 || pos.componentType !== 5126 || idx.byteOffset ||
    Object.values(attr).some(i => doc.accessors[i].byteOffset || doc.bufferViews[doc.accessors[i].bufferView].byteStride))
  throw Error('Expected Meshy single mesh with tightly packed positions and uint32 indices');
const xyz = views[pos.bufferView], indices = views[idx.bufferView];
const p = new Float32Array(xyz.buffer, xyz.byteOffset, pos.count * 3);
const src = new Uint32Array(indices.buffer, indices.byteOffset, idx.count);
const fixed = [], lower = [];
const span = pos.max[1] - pos.min[1];
function keep(i) {
  const y = (p[i*3+1] - pos.min[1]) / span;
  return y > .60 || y < .005 || (y > .35 && Math.abs(p[i*3]) > .165 * span);
}
for (let i = 0; i < src.length; i += 3) {
  const tri = src.subarray(i, i + 3);
  (tri.some(keep) ? fixed : lower).push(...tri);
}
const budget = 1500 * 3;
if (budget <= fixed.length || src.length <= budget) throw Error('Expected the original 1,628-triangle Dairon mesh');
const [reduced] = meshopt.simplify(new Uint32Array(lower), p, 3, budget - fixed.length, .01, ['LockBorder']);
const result = new Uint32Array([...fixed, ...reduced]);
if (result.length > budget) throw Error('Unable to meet the budget without changing the upper body');
const [remap, count] = meshopt.compactMesh(result);
views[idx.bufferView] = Buffer.from(result.buffer);
Object.assign(idx, { count: result.length, min: [0], max: [count-1] });

// Use one remap across all attributes, including the rig and UV seams.
for (const i of Object.values(attr)) {
  const a = doc.accessors[i], v = views[a.bufferView], stride = v.length / a.count;
  const destination = Buffer.alloc(stride * count);
  for (let j = 0; j < remap.length; j++) {
    if (remap[j] < count) v.copy(destination, remap[j] * stride, j * stride, (j+1) * stride);
  }
  views[a.bufferView] = destination;
  a.count = count;
  if (a.componentType === 5126 && a.min && a.max) {
    a.min.fill(Infinity);
    a.max.fill(-Infinity);
    for (let j = 0; j < destination.length; j += 4) {
      const axis = (j % stride) / 4, value = destination.readFloatLE(j);
      a.min[axis] = Math.min(a.min[axis], value);
      a.max[axis] = Math.max(a.max[axis], value);
    }
  }
}
const chunks = [];
let length = 0;
for (const [i, view] of views.entries()) {
  Object.assign(doc.bufferViews[i], { byteOffset: length, byteLength: view.length });
  chunks.push(view, Buffer.alloc((-view.length) & 3));
  length += (view.length + 3) & ~3;
}
doc.buffers[0].byteLength = length;
const json = Buffer.from(JSON.stringify(doc));
const n = (json.length + 3) & ~3;
const words = (...values) => Buffer.from(new Uint32Array(values).buffer);
writeFileSync(target, Buffer.concat([words(0x46546c67, 2, 28 + n + length, n, 0x4e4f534a),
  json, Buffer.alloc(n - json.length, 32), words(length, 0x004e4942), ...chunks]));
console.log(target, count, 'vertices,', result.length / 3, 'triangles,', fixed.length / 3, 'held fixed');
