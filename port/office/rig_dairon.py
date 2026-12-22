# /// script
# requires-python = ">=3.10"
# dependencies = ["numpy", "scipy"]
# ///
"""Bind a static Dairon A-pose GLB and add looping office animations.

    uv run port/office/rig_dairon.py input.glb port/build/dairon/dairon-rigged.glb

Expects a self-contained, uncompressed glTF 2 model facing +Z, with +Y up.
Use --reverse for a character facing -Z. Pivots and weights are specific to
the broad coat, separated gloves and tall boots in the Dairon reference. The
default height fits the seated clips to a 0.925 m desk and a 0.45 m chair.
"""
import argparse
import json
import struct
from pathlib import Path

import numpy as np
from scipy.spatial.transform import Rotation


def read_glb(path):
    data = path.read_bytes()
    magic, version, length, size, kind = struct.unpack_from("<4sIII4s", data)
    if (magic, version, length, kind) != (b"glTF", 2, len(data), b"JSON"):
        raise ValueError("Expected glTF 2.0 binary")
    doc = json.loads(data[20:20 + size])
    count, kind = struct.unpack_from("<I4s", data, 20 + size)
    if (kind != b"BIN\0" or count + size + 28 != length or len(doc["buffers"]) != 1
            or any("uri" in item for item in doc["buffers"] + doc.get("images", []))):
        raise ValueError("Embed all buffers and images in the input GLB")
    if doc.get("skins") or doc.get("animations"):
        raise ValueError("Use the static A-pose export before rigging")
    if any(e in doc.get("extensionsUsed", []) for e in
           ("KHR_draco_mesh_compression", "EXT_meshopt_compression", "KHR_mesh_quantization")):
        raise ValueError("Export uncompressed mesh attributes")
    return doc, bytearray(data[28 + size:])


def write_glb(path, doc, blob):
    doc["buffers"][0]["byteLength"] = len(blob)
    blob.extend(b"\0" * (-len(blob) % 4))
    meta = json.dumps(doc, separators=(",", ":"), allow_nan=False).encode()
    meta += b" " * (-len(meta) % 4)
    header = struct.pack("<4sIII4s", b"glTF", 2, 28 + len(meta) + len(blob), len(meta), b"JSON")
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(header + meta + struct.pack("<I4s", len(blob), b"BIN\0") + blob)


def append(doc, blob, values, kind, *, joints=False, vertex=False):
    data = np.asarray(values, dtype="u1" if joints else "<f4")
    if not np.isfinite(data).all():
        raise ValueError("Non-finite rig data")
    blob.extend(b"\0" * (-len(blob) % 4))
    view = dict(buffer=0, byteOffset=len(blob), byteLength=data.nbytes)
    if vertex:
        view["target"] = 34962
    accessor = dict(bufferView=len(doc["bufferViews"]), type=kind, count=len(data),
                    componentType=5121 if joints else 5126)
    if kind == "SCALAR":
        accessor.update(min=[float(data.min())], max=[float(data.max())])
    doc["bufferViews"].append(view)
    doc["accessors"].append(accessor)
    blob.extend(data.tobytes())
    return len(doc["accessors"]) - 1


def mesh_instances(doc):
    def walk(index, parent):
        node = doc["nodes"][index]
        if "matrix" in node:
            local = np.array(node["matrix"]).reshape(4, 4).T
        else:
            local = np.eye(4)
            rotation = Rotation.from_quat(node.get("rotation", [0, 0, 0, 1]))
            local[:3, :3] = rotation.as_matrix() * node.get("scale", [1, 1, 1])
            local[:3, 3] = node.get("translation", [0, 0, 0])
        world = parent @ local
        if "mesh" in node:
            yield node["mesh"], world
        for child in node.get("children", []):
            yield from walk(child, world)

    for root in doc["scenes"][doc.get("scene", 0)]["nodes"]:
        yield from walk(root, np.eye(4))


def positions(doc, blob, index):
    a = doc["accessors"][index]
    if a["componentType"] != 5126 or a["type"] != "VEC3" or "sparse" in a:
        raise ValueError("Expected dense float positions")
    view = doc["bufferViews"][a["bufferView"]]
    offset = view.get("byteOffset", 0) + a.get("byteOffset", 0)
    return np.ndarray((a["count"], 3), dtype="<f4", buffer=blob,
                      offset=offset, strides=(view.get("byteStride", 12), 4)).copy()


def skeleton(points):
    # Distances are fractions of total height. Scale horizontal arm reach to
    # the actual A-pose so the wrist joint sits at the glove/cuff seam.
    bones = {}

    def pivot(name, parent, x, y, z):
        bones[name] = (parent, np.array([x, y, z]))

    pivot("hips", None, 0, .476, 0)
    pivot("spine", "hips", 0, .544, 0)
    pivot("chest", "spine", 0, .654, -.006)
    pivot("neck", "chest", 0, .786, -.016)
    pivot("head", "neck", 0, .821, -.009)
    for side, sign in (("left", 1), ("right", -1)):
        x = sign * points[:, 0]
        reach = x.max()
        tip = points[x > reach - .025]
        wrist_x = .117 + .75 * (reach - .117)
        wrist_y = .762 + .72 * (np.median(tip[:, 1]) - .762)
        wrist_z = np.median(tip[:, 2]) - .036
        pivot(side+"UpperArm", "chest", sign*.117, .762, -.022)
        pivot(side+"LowerArm", side+"UpperArm", sign*(.117+wrist_x)*.5,
              (.762+wrist_y)*.5, -.008)
        pivot(side+"Hand", side+"LowerArm", sign*wrist_x, wrist_y, wrist_z)
        pivot(side+"UpperLeg", "hips", sign*.072, .455, 0)
        pivot(side+"LowerLeg", side+"UpperLeg", sign*.095, .317, .004)
        pivot(side+"Foot", side+"LowerLeg", sign*.108, .102, -.004)
    return bones


def smooth(value, center, radius):
    t = np.clip((value - center) / (2 * radius) + .5, 0, 1)
    return t*t*(3 - 2*t)


def bind(points, bones):
    """Blend at the pivots, keeping the face, hands and boots rigid."""
    x, y, z = points.T
    # Place the sleeve boundary inside the triangular gap beside the
    # double-breasted coat. Broaden the transition across the shoulder.
    seam = .105 + (.76-y)*.24 + np.maximum(.635-y, 0)*.32
    soft = np.clip((y-.614)*.40, .003, .071)
    arm = smooth(abs(x), seam, soft) * (1-smooth(y, .808, .034))
    # The back of the coat flexes over the seat. Keep the front transition
    # narrow so the buckle stays on the belt while the thighs rotate.
    leg = 1-smooth(y, .463, .051 + .055 * smooth(-z, .03, .06))
    knee = smooth(y, .317, .081)
    boot = smooth(y, .102, .032)
    head = smooth(y, .818, .026)
    neck = smooth(y, .79, .03)
    chest = smooth(y, .659, .079)
    spine = smooth(y, .567, .049)
    body = 1-arm
    weights = {
        "hips": body*(1-spine)*(1-leg),
        "spine": body*(1-chest)*spine,
        "chest": body*(1-neck)*chest,
        "neck": body*(1-head)*neck,
        "head": body*head,
    }
    for side, sign in (("left", 1), ("right", -1)):
        shoulder, elbow, wrist = (bones[side+joint][1] for joint in ("UpperArm", "LowerArm", "Hand"))
        axis = (wrist-shoulder) / np.linalg.norm(wrist-shoulder)
        bend = smooth((points-elbow) @ axis, 0, .064)
        glove = smooth((points-wrist) @ axis, 0, .026)
        same_side = x >= 0 if sign == 1 else x < 0
        a, b = arm * same_side, body * leg * same_side
        weights[side+"UpperArm"] = a*(1-bend)
        weights[side+"LowerArm"] = a*bend*(1-glove)
        weights[side+"Hand"] = a*glove
        weights[side+"UpperLeg"] = b*knee
        weights[side+"LowerLeg"] = b*(1-knee)*boot
        weights[side+"Foot"] = b*(1-boot)
    all_weights = np.stack([weights[name] for name in bones], axis=1)
    indices = np.argsort(-all_weights, axis=1)[:, :4]
    values = np.take_along_axis(all_weights, indices, axis=1)
    indices[values == 0] = 0
    return indices, values / values.sum(axis=1, keepdims=True)


def seated_arm(bones, side, sign):
    # Aim the bent elbow toward the desk, turn the forearm inward and lay
    # the glove palm-down. Keep the sleeve roll aligned with the bend.
    shoulder, elbow, wrist = (bones[side+joint][1] for joint in ("UpperArm", "LowerArm", "Hand"))

    def basis(axis, front):
        axis = axis / np.linalg.norm(axis)
        tangent = np.cross(axis, front)
        tangent /= np.linalg.norm(tangent)
        return np.column_stack((axis, tangent, np.cross(axis, tangent)))

    def aim(axis, target, roll):
        local = basis(axis, [0, 0, 1])
        world = basis(np.array(target), roll)
        return Rotation.from_matrix(world @ local.T)

    forearm = [-sign*.418, -.006, .908]
    upper = aim(elbow-shoulder, [sign*.505, -.586, .636], forearm)
    lower = aim(wrist-elbow, forearm, [-sign*.69, .39, -.69])
    hand = aim(np.array([sign*.056, -.077, .034]), [-sign*.89, -.162, .44],
               [-sign*.38, .42, -.81])
    return upper, upper.inv()*lower, lower.inv()*hand


def animate(doc, blob, ids, bones, talking, seated, height):
    # Each clip pair begins and ends in the same listening posture. Upper-body
    # movement stays above the belt so the feet remain planted at the desk.
    times = np.linspace(0, 2.8 if talking else 4.8, 33)
    phase = 2*np.pi*times/times[-1]
    breath = (1-np.cos(phase))*.5
    look = np.sin(phase)
    gesture = np.sin(phase*.5)**4 if talking else np.zeros_like(phase)
    nod = (4*np.sin(phase*2)-1)*breath if talking else -.65*breath
    clip = dict(name=("seated_" if seated else "") + ("speak" if talking else "idle"),
                channels=[], samplers=[])
    doc["animations"].append(clip)
    time_id = append(doc, blob, times, "SCALAR")

    def track(name, path, values):
        values[-1] = values[0]
        output = append(doc, blob, values, "VEC4" if path == "rotation" else "VEC3")
        clip["channels"].append(dict(sampler=len(clip["samplers"]),
                                     target=dict(node=ids[name], path=path)))
        clip["samplers"].append(dict(input=time_id, output=output, interpolation="LINEAR"))

    def rotate(name, x, y, z, base=None):
        angles = np.column_stack(np.broadcast_arrays(x, y, z, times)[:3])
        rotation = Rotation.from_euler("xyz", angles, degrees=True)
        if base is not None:
            rotation = base * rotation
        track(name, "rotation", rotation.as_quat())

    if seated:
        # The thigh flexes enough to place the knee over the boot while the
        # upper/lower leg rotations cancel below it. The soles stay on y=0.
        knee = Rotation.from_euler("x", -88, degrees=True)
        thigh = bones["leftLowerLeg"][1] - bones["leftUpperLeg"][1]
        drop = (knee.apply(thigh)-thigh)[1]
        hips = (bones["hips"][1] - [0, drop, 0])*height
        track("hips", "translation", np.tile(hips, (len(times), 1)))
        rotate("chest", -.55*breath, .3*look, -.25*look)
    else:
        rotate("spine", 1.5*gesture-.75*breath, 2*gesture, .45*look)
        rotate("chest", -.65*breath, .65*look, -.3*look)
    rotate("head", nod, 2.3*look-2*gesture, -.8*look)
    for side, sign in (("left", 1), ("right", -1)):
        if seated:
            upper, lower, hand = seated_arm(bones, side, sign)
            rotate(side+"UpperLeg", -88, 0, 0)
            rotate(side+"LowerLeg", 88, 0, 0)
            rotate(side+"UpperArm", 0, 0, 0, upper)
            rotate(side+"LowerArm", 0, 0, 0, lower)
            rotate(side+"Hand", -12*gesture if sign > 0 else 0, 0, 0, hand)
            continue
        arm = bones[side+"Hand"][1] - bones[side+"UpperArm"][1]
        inward = max(0, np.degrees(np.arctan2(abs(arm[0]), -arm[1]))-19)
        cue = gesture if side == "right" else np.zeros_like(gesture)
        rotate(side+"UpperArm", -8-9*cue+breath, -sign*5, -sign*(inward-3*cue))
        rotate(side+"LowerArm", -22-35*cue-breath, -sign*(6+12*cue), -sign*3)
        rotate(side+"Hand", 4-8*cue, sign*13*cue, sign*2)


def rig(doc, blob, height, reverse):
    instances = list(mesh_instances(doc))
    if not instances or len({m for m, _ in instances}) != len(instances):
        raise ValueError("Expected at least one mesh and no shared mesh instances")
    world = {}
    for mesh, matrix in instances:
        for primitive in doc["meshes"][mesh]["primitives"]:
            pos = primitive["attributes"]["POSITION"]
            points = positions(doc, blob, pos)
            world[mesh, pos] = points @ matrix[:3, :3].T + matrix[:3, 3]

    points = np.vstack(list(world.values()))
    lo, hi = points.min(axis=0), points.max(axis=0)
    span = hi[1]-lo[1]
    if span <= 0 or not np.isfinite(span):
        raise ValueError("Invalid height")
    center = np.array([(lo[0]+hi[0])/2, lo[1], (lo[2]+hi[2])/2])
    norm = np.eye(4)
    norm[:3, :3] *= np.array([-1, 1, -1] if reverse else [1, 1, 1])/span
    norm[:3, 3] = -norm[:3, :3] @ center
    norm[2, 3] += .010  # place the spine slightly behind the bounding-box center

    def normalized(p):
        return p @ norm[:3, :3].T + norm[:3, 3]

    bones = skeleton(normalized(points))
    ids = {name: i for i, name in enumerate(bones)}
    doc.update(nodes=[], skins=[], animations=[], scenes=[dict(nodes=[0])], scene=0)
    for name, (parent, pivot) in bones.items():
        offset = pivot.copy()
        if parent:
            doc["nodes"][ids[parent]].setdefault("children", []).append(ids[name])
            offset -= bones[parent][1]
        doc["nodes"].append(dict(name=name, translation=(offset*height).tolist()))

    # Put the original model transform in each inverse bind matrix. This keeps
    # vertex data, indices, UVs, embedded textures and materials byte intact.
    for mesh, matrix in instances:
        inverse = np.repeat(np.eye(4)[None], len(bones), axis=0)
        inverse[:, :3, 3] = -np.stack([pivot for _, pivot in bones.values()])*height
        transform = np.diag([height, height, height, 1]) @ norm @ matrix
        matrices = (inverse @ transform).transpose(0, 2, 1)
        bind_id = append(doc, blob, matrices, "MAT4")
        doc["scenes"][0]["nodes"].append(len(doc["nodes"]))
        doc["nodes"].append(dict(mesh=mesh, skin=len(doc["skins"]), name=f"Dairon_{mesh}"))
        doc["skins"].append(dict(joints=list(ids.values()), skeleton=0, inverseBindMatrices=bind_id))
        bound = {}
        for primitive in doc["meshes"][mesh]["primitives"]:
            attr = primitive["attributes"]
            pos = attr["POSITION"]
            if pos not in bound:
                joints, weights = bind(normalized(world[mesh, pos]), bones)
                bound[pos] = (append(doc, blob, joints, "VEC4", joints=True, vertex=True),
                              append(doc, blob, weights, "VEC4", vertex=True))
            attr["JOINTS_0"], attr["WEIGHTS_0"] = bound[pos]
    for seated in (False, True):
        for talking in (False, True):
            animate(doc, blob, ids, bones, talking, seated, height)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("--height", type=float, default=1.85, help="Standing height in metres")
    parser.add_argument("--reverse", action="store_true")
    args = parser.parse_args()
    if args.output.resolve() == args.source.resolve():
        parser.error("Choose a separate output path")
    if not np.isfinite(args.height) or args.height <= 0:
        parser.error("Height must be positive")
    doc, blob = read_glb(args.source)
    rig(doc, blob, args.height, args.reverse)
    write_glb(args.output, doc, blob)
    print(f"Saved {args.output} with {len(doc['skins'][0]['joints'])} joints and standing/seated idle/speak loops")


if __name__ == "__main__":
    main()
