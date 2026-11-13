"""Export CCS folders to glTF for Blender, and import edited models and object animation tracks."""
import base64
import json
import math
import re
import struct
from pathlib import Path

import animation
import png
from f32 import f32s
from jsonfmt import dumps

UNIT = 0.01  # metres per game unit
NORMAL = 64  # stored normals have this length
COLOUR_TOLERANCE = 2  # Blender stores colours as 8-bit sRGB, which shifts some linear byte values by a step
WEIGHT_TOLERANCE = 2 / 255
POSITION_TOLERANCE = 1e-3  # game units; posed positions pass through float32 metres
MATERIAL = re.compile(r'm(\d+)(?:p(\d+))?_')


def colour_attribute(attributes, gltf, buffers):
    """The vertex colours to use: the last set. Blender 4.2 writes the mesh's colours after a constant white
    COLOR_0; export writes one set."""
    names = sorted((k for k in attributes if k.startswith('COLOR_')), key=lambda k: int(k[6:]))
    return read_accessor(gltf, buffers, attributes[names[-1]]) if names else None


def to_gltf(x, y, z):
    return (x, z, -y)


def from_gltf(x, y, z):
    return (x, -z, y)


def triangles(flags):
    """Vertex index triples from strip flags, in the winding the game draws."""
    out, run = [], 0
    for index, flag in enumerate(flags):
        run = run + 1 if flag == 0 else 0
        if flag == 0 and index >= 2:
            a, b, c = index - 2, index - 1, index
            out.append((a, b, c) if run % 2 else (b, a, c))
    return out


def stripify(tris):
    """Greedy strips from triangles of vertex tuples: [(vertex, flag)] that triangles() reads back exactly."""
    remaining = list(tris)
    by_edge = {}
    for index, (a, b, c) in enumerate(remaining):
        for edge in ((a, b), (b, c), (c, a)):
            by_edge.setdefault(edge, []).append(index)
    used = [False] * len(remaining)
    out = []
    for start in range(len(remaining)):
        if used[start]:
            continue
        used[start] = True
        a, b, c = remaining[start]
        strip = [a, b, c]
        while True:
            # The next triangle shares the last edge; with alternating winding it is (strip[-2], strip[-1], d)
            # when the strip length is even, else (strip[-1], strip[-2], d).
            p, q = (strip[-1], strip[-2]) if len(strip) % 2 else (strip[-2], strip[-1])
            follow = None
            for index in by_edge.get((p, q), []):
                if not used[index]:
                    t = remaining[index]
                    rotated = t[t.index(p):] + t[:t.index(p)]
                    if rotated[1] == q:
                        follow, d = index, rotated[2]
                        break
            if follow is None:
                break
            used[follow] = True
            strip.append(d)
        out += [(strip[0], 1), (strip[1], 1)] + [(v, 0) for v in strip[2:]]
    return out


def matrix_multiply(a, b):
    return [[sum(a[i][k] * b[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def transform(matrix, vector):
    return tuple(matrix[i][0] * vector[0] + matrix[i][1] * vector[1] + matrix[i][2] * vector[2] + matrix[i][3] for i in range(3))


def local_matrix(position, rotation, scale):
    """Translation, Euler rotation in degrees applied Z, then Y, then X, and scale."""
    matrix = [[scale[0], 0, 0, 0], [0, scale[1], 0, 0], [0, 0, scale[2], 0], [0, 0, 0, 1]]
    for axis in (2, 1, 0):
        c, s = math.cos(math.radians(rotation[axis])), math.sin(math.radians(rotation[axis]))
        i, j = ((1, 2), (2, 0), (0, 1))[axis]
        turn = [[1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]
        turn[i][i], turn[i][j], turn[j][i], turn[j][j] = c, -s, s, c
        matrix = matrix_multiply(turn, matrix)
    for axis in range(3):
        matrix[axis][3] = position[axis]
    return matrix


def first_pose(payload):
    """{object id: (position, rotation, scale)} from each object controller's first values; missing tracks are None."""
    size = struct.unpack_from('<I', payload, 8)[0]
    position, stop, pose = 12, 12 + size * 4, {}
    while position < stop:
        kind, _, words = struct.unpack_from('<HHI', payload, position)
        if kind == 0x0102:
            target, modes = struct.unpack_from('<II', payload, position + 8)
            cursor, first = position + 16, []
            for index, width in enumerate((3, 3, 3)):
                mode = (modes >> (index * 3)) & 7
                value = None
                if mode == 1:
                    value = struct.unpack_from(f'<{width}f', payload, cursor)
                    cursor += width * 4
                elif mode == 2:
                    count = struct.unpack_from('<I', payload, cursor)[0]
                    if count:
                        value = struct.unpack_from(f'<{width}f', payload, cursor + 8)
                    cursor += 4 + count * (4 + width * 4)
                first.append(value)
            pose[target] = first
        position += 8 + words * 4
    return pose


def matrix_columns(m):
    return [m[r][c] for c in range(4) for r in range(4)]


def convert_matrix(m):
    """A game-space 4x4 transform as the same transform in glTF space (axes swapped, metres)."""
    c = [[1, 0, 0], [0, 0, 1], [0, -1, 0]]  # to_gltf as a matrix
    rot = [[sum(c[i][k] * m[k][l] * c[j][l] for k in range(3) for l in range(3)) for j in range(3)] for i in range(3)]
    t = to_gltf(*[m[i][3] for i in range(3)])
    return [[*rot[i], t[i] * UNIT] for i in range(3)] + [[0, 0, 0, 1]]


def determinant(m):
    a = [row[:3] for row in m[:3]]
    return (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
            + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))


def invert(m):
    """Inverse of an affine 4x4 matrix. A zero-scale axis (a hidden object) has no inverse; it maps to 0."""
    a = [row[:3] for row in m[:3]]
    det = determinant(m)
    if abs(det) < 1e-12:
        translation, rotation, scale = decompose(m)
        r = quaternion_matrix(rotation)
        inv = [[(1 / scale[i] if abs(scale[i]) > 1e-12 else 0) * r[k][i] for k in range(3)] for i in range(3)]
        t = [-sum(inv[i][k] * translation[k] for k in range(3)) for i in range(3)]
        return [inv[i] + [t[i]] for i in range(3)] + [[0, 0, 0, 1]]
    inv = [[(a[(j + 1) % 3][(i + 1) % 3] * a[(j + 2) % 3][(i + 2) % 3] - a[(j + 1) % 3][(i + 2) % 3] * a[(j + 2) % 3][(i + 1) % 3]) / det
            for j in range(3)] for i in range(3)]
    t = [-sum(inv[i][k] * m[k][3] for k in range(3)) for i in range(3)]
    return [inv[i] + [t[i]] for i in range(3)] + [[0, 0, 0, 1]]


def rotate(matrix, vector):
    """A direction through a matrix's 3x3 part, renormalized."""
    v = [sum(matrix[i][k] * vector[k] for k in range(3)) for i in range(3)]
    length = math.sqrt(sum(c * c for c in v)) or 1
    return [c / length for c in v]


def gltf_normal(normal):
    n = to_gltf(*normal)
    length = math.sqrt(sum(c * c for c in n)) or 1
    return tuple(c / length for c in n)


FPS = 30  # CCS animation frames per second
MIRROR = [[-1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]
AXES = [[1, 0, 0], [0, 0, 1], [0, -1, 0]]  # to_gltf as a matrix


def euler_matrix(rotation):
    """The 3x3 rotation of Euler degrees applied Z, then Y, then X (Rx Ry Rz)."""
    return [row[:3] for row in local_matrix((0, 0, 0), rotation, (1, 1, 1))[:3]]


def matrix_euler(m, reference):
    """Euler degrees for a 3x3 rotation (Rx Ry Rz), on the branch and turn nearest reference."""
    y = math.degrees(math.asin(max(-1.0, min(1.0, m[0][2]))))
    x = math.degrees(math.atan2(-m[1][2], m[2][2]))
    z = math.degrees(math.atan2(-m[0][1], m[0][0]))

    def near(angles):
        return [a + 360 * round((r - a) / 360) for a, r in zip(angles, reference)]
    candidates = [near((x, y, z)), near((x + 180, 180 - y, z + 180))]
    return min(candidates, key=lambda c: sum(abs(a - r) for a, r in zip(c, reference)))


def conjugate(a, m):
    """a m a^T for a 3x3 orthogonal a."""
    return [[sum(a[i][k] * m[k][l] * a[j][l] for k in range(3) for l in range(3)) for j in range(3)] for i in range(3)]


def quaternion(m):
    """The unit quaternion (x, y, z, w) of a 3x3 rotation."""
    trace = m[0][0] + m[1][1] + m[2][2]
    if trace > 0:
        s = math.sqrt(trace + 1) * 2
        q = ((m[2][1] - m[1][2]) / s, (m[0][2] - m[2][0]) / s, (m[1][0] - m[0][1]) / s, s / 4)
    elif m[0][0] > m[1][1] and m[0][0] > m[2][2]:
        s = math.sqrt(1 + m[0][0] - m[1][1] - m[2][2]) * 2
        q = (s / 4, (m[0][1] + m[1][0]) / s, (m[0][2] + m[2][0]) / s, (m[2][1] - m[1][2]) / s)
    elif m[1][1] > m[2][2]:
        s = math.sqrt(1 + m[1][1] - m[0][0] - m[2][2]) * 2
        q = ((m[0][1] + m[1][0]) / s, s / 4, (m[1][2] + m[2][1]) / s, (m[0][2] - m[2][0]) / s)
    else:
        s = math.sqrt(1 + m[2][2] - m[0][0] - m[1][1]) * 2
        q = ((m[0][2] + m[2][0]) / s, (m[1][2] + m[2][1]) / s, s / 4, (m[1][0] - m[0][1]) / s)
    length = math.sqrt(sum(c * c for c in q))
    return tuple(c / length for c in q)


def quaternion_matrix(q):
    x, y, z, w = q
    return [[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
            [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
            [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]]


def decompose(m):
    """A glTF node's translation, rotation, and scale for an affine 4x4 matrix without shear; a mirroring matrix
    gets a negative X scale."""
    columns = [[m[r][c] for r in range(3)] for c in range(3)]
    scale = [math.sqrt(sum(v * v for v in column)) for column in columns]
    if determinant(m) < 0:
        scale[0] = -scale[0]
    axes = [[v / scale[c] for v in columns[c]] if abs(scale[c]) > 1e-12 else None for c in range(3)]
    # A zero scale (a hidden object) leaves its axis free: complete the rotation from the surviving axes.
    if sum(axis is None for axis in axes) == 3:
        axes = [[1, 0, 0], [0, 1, 0], [0, 0, 1]]
    elif sum(axis is None for axis in axes) == 2:
        k = next(c for c in range(3) if axes[c] is not None)
        a = axes[k]
        helper = [1, 0, 0] if abs(a[0]) < 0.9 else [0, 1, 0]
        dot = sum(x * y for x, y in zip(helper, a))
        b = [h - dot * x for h, x in zip(helper, a)]
        length = math.sqrt(sum(x * x for x in b))
        b = [x / length for x in b]
        axes[(k + 1) % 3] = b
        axes[(k + 2) % 3] = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    elif None in axes:
        c = axes.index(None)
        a, b = axes[(c + 1) % 3], axes[(c + 2) % 3]
        axes[c] = [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]
    rotation = [[axes[c][r] for c in range(3)] for r in range(3)]
    return [m[0][3], m[1][3], m[2][3]], list(quaternion(rotation)), scale


def slerp(a, b, t):
    dot = sum(x * y for x, y in zip(a, b))
    if dot < 0:
        b, dot = [-c for c in b], -dot
    if dot > 0.9995:
        out = [x + (y - x) * t for x, y in zip(a, b)]
    else:
        theta = math.acos(dot)
        out = [(math.sin((1 - t) * theta) * x + math.sin(t * theta) * y) / math.sin(theta) for x, y in zip(a, b)]
    length = math.sqrt(sum(c * c for c in out)) or 1
    return [c / length for c in out]


def sample(times, values, interpolation, time, nlerp=False):
    """A glTF channel's value at time: held before the first and after the last key. CUBICSPLINE values are
    (in-tangent, value, out-tangent) triples. nlerp interpolates LINEAR rotations component-wise."""
    cubic = interpolation == 'CUBICSPLINE'
    points = values[1::3] if cubic else values
    if time <= times[0] or len(times) == 1:
        return list(points[0])
    if time >= times[-1]:
        return list(points[-1])
    k = next(i for i in range(1, len(times)) if times[i] >= time)
    if interpolation == 'STEP':
        return list(points[k - 1] if time < times[k] else points[k])
    span = times[k] - times[k - 1]
    t = (time - times[k - 1]) / span
    if cubic:
        t2, t3 = t * t, t * t * t
        out_tangent, in_tangent = values[3 * (k - 1) + 2], values[3 * k]
        value = [(2 * t3 - 3 * t2 + 1) * p0 + (t3 - 2 * t2 + t) * span * m0 + (-2 * t3 + 3 * t2) * p1 + (t3 - t2) * span * m1
                 for p0, m0, p1, m1 in zip(points[k - 1], out_tangent, points[k], in_tangent)]
        if len(value) == 4:
            length = math.sqrt(sum(c * c for c in value)) or 1
            value = [c / length for c in value]
        return value
    if len(points[0]) == 4 and not nlerp:
        return slerp(points[k - 1], points[k], t)
    value = [a + (b - a) * t for a, b in zip(points[k - 1], points[k])]
    if len(value) == 4:
        length = math.sqrt(sum(c * c for c in value)) or 1
        value = [c / length for c in value]
    return value


class Folder:
    """A CCS folder's models with what export and import need from ccs.json and the scene."""

    def __init__(self, directory):
        self.directory = Path(directory)
        manifest = json.loads((self.directory / 'ccs.json').read_text())
        self.names, self.materials, self.textures, self.owners, self.shadow_owners = [], {}, {}, {}, {}
        self.material_alpha, self.texture_aref = {}, {}
        self.parents, self.clumps = {}, []
        for entry in manifest['chunks']:
            kind = entry.get('type')
            if kind == 'Index':
                self.names = [o if isinstance(o, str) else o['name'] for o in entry['objects']]
            elif kind == 'Material':
                self.materials[entry['material']] = entry['texture']
                self.material_alpha[entry['material']] = entry.get('alpha', 1.0)
            elif kind == 'Texture':
                self.textures[entry['texture']] = entry['images'][0]['image']
                self.texture_aref[entry['texture']] = entry.get('aref', 0)
            elif kind == 'Obj':
                self.owners[entry['model']] = entry['object']
                self.parents[entry['object']] = entry['parent']
                if entry.get('shadow'):
                    self.shadow_owners[entry['shadow']] = entry['object']
            elif kind == 'Clump':
                self.clumps.append(entry['nodes'])
        self.models, self.animations = {}, []
        for entry in manifest['chunks']:
            if entry.get('type') == 'Model' and entry.get('data', '').endswith('.json'):
                self.models[entry['data']] = json.loads((self.directory / entry['data']).read_text())
            elif entry.get('type') == 'Anime' and 'data' in entry:
                self.animations.append(self.directory / entry['data'])
        self._pose, self._world, self._node_names = None, {}, None

    def pose(self):
        """{object name: first values} over all animations in file order; the first to drive an object wins."""
        if self._pose is None:
            self._pose = {}
            for path in self.animations:
                payload = animation.encode(json.loads(path.read_text())) if path.suffix == '.json' else path.read_bytes()
                for target, values in first_pose(payload).items():
                    self._pose.setdefault(self.name(target), values)
        return self._pose

    def use_basis(self, path):
        """Take each object's rest transform from an export's basis file instead of the animations, so geometry and
        animation convert as they were exported even after an import rewrote the animations they came from."""
        worlds = json.loads(path.read_text())['worlds']
        self._world = {int(obj): [m[r * 4:r * 4 + 4] for r in range(4)] for obj, m in worlds.items()}

    def basis(self):
        return {'worlds': {str(obj): [c for row in self.world(obj) for c in row] for obj in self.objects()}}

    def world(self, obj):
        """An object's rest transform: its first animated pose, applied under its parent's."""
        if obj not in self._world:
            values = self.pose().get(self.name(obj), (None, None, None))
            matrix = local_matrix(*[v if v is not None else d for v, d in zip(values, ((0, 0, 0), (0, 0, 0), (1, 1, 1)))])
            if self.parents.get(obj):
                matrix = matrix_multiply(self.world(self.parents[obj]), matrix)
            self._world[obj] = matrix
        return self._world[obj]

    def name(self, identifier):
        return self.names[identifier] if identifier < len(self.names) else ''

    def clump(self, model):
        owner = self.owners.get(model['model'])
        return next((nodes for nodes in self.clumps if owner in nodes), self.clumps[0] if self.clumps else [])

    def joint_names(self, nodes):
        """A clump's bone names: its nodes' glTF node names."""
        names = self.node_names()
        return [names[node] for node in nodes]

    def objects(self):
        """One node per scene object at its rest pose; mirrored nodes are flipped along X (see Folder.mirrored)."""
        found = set(self.parents) | {p for p in self.parents.values() if p} | {n for nodes in self.clumps for n in nodes}
        return sorted(found)

    def parent(self, obj):
        return self.parents.get(obj) or None

    def mirrored(self, obj):
        """Whether an object's bone is exported with its X axis flipped: Blender bones cannot mirror."""
        return any(obj in nodes for nodes in self.clumps) and determinant(self.world(obj)) < 0

    def bone(self, obj):
        """An object's exported world transform, game space."""
        return matrix_multiply(self.world(obj), MIRROR) if self.mirrored(obj) else self.world(obj)

    def node_names(self):
        """{object: glTF node name}, unique across the file: clumps often repeat bone names (OBJ_t0 head)."""
        if self._node_names is None:
            names, taken = {}, set()
            for obj in self.objects():
                label = self.name(obj) or f'#{obj}'
                names[obj] = label if label not in taken else f'{label}#{obj}'
                taken.add(names[obj])
            self._node_names = names
        return self._node_names

    def tracks(self, path):
        """[(object, {path: [(frame, glTF value)]})] for an animation's object controllers, defaults filled in."""
        anim = json.loads(path.read_text())
        by_name = {}
        for obj in self.objects():
            by_name.setdefault(self.name(obj), []).append(obj)
        out = []
        for entry in anim['chunks']:
            if entry.get('type') != 'Controller':
                continue
            for obj in by_name.get(self.name(entry['object']), []):
                out.append((obj, self.channels(obj, entry['tracks'])))
        return anim, out

    def channels(self, obj, tracks):
        parent = self.parent(obj)
        flip_parent = parent is not None and self.mirrored(parent)
        flip_scale = flip_parent != self.mirrored(obj)

        def keys(name, default):
            track = tracks.get(name)
            if isinstance(track, list):
                return [(0, track)]
            if track is None:
                return [(0, default)]
            # The runtime steps between keys by unsigned frame differences: a key before the previous one is never
            # reached, nor is anything after it, and of two keys on one frame the later wins.
            out = []
            for key in track['keys']:
                if out and key[0] < out[-1][0]:
                    break
                if out and key[0] == out[-1][0]:
                    out.pop()
                out.append((key[0], key[1:]))
            return out
        translation = []
        for frame, (x, y, z) in keys('position', (0, 0, 0)):
            translation.append((frame, [c * UNIT for c in to_gltf(-x if flip_parent else x, y, z)]))
        rotation, previous = [], None
        for frame, angles in keys('rotation', (0, 0, 0)):
            matrix = euler_matrix(angles)
            if flip_parent:
                matrix = conjugate([row[:3] for row in MIRROR[:3]], matrix)
            q = list(quaternion(conjugate(AXES, matrix)))
            if previous and sum(a * b for a, b in zip(q, previous)) < 0:
                q = [-c for c in q]  # the runtime turns the short way between keys, as slerp does
            rotation.append((frame, q))
            previous = q
        scale = [(frame, [-x if flip_scale else x, z, y]) for frame, (x, y, z) in keys('scale', (1, 1, 1))]
        return {'translation': translation, 'rotation': rotation, 'scale': scale}

    def game_value(self, obj, path, value, reference):
        """A glTF channel value back in game terms (position, Euler rotation, or scale) for the object."""
        parent = self.parent(obj)
        flip_parent = parent is not None and self.mirrored(parent)
        if path == 'translation':
            x, y, z = (c / UNIT for c in from_gltf(*value))
            return [-x if flip_parent else x, y, z]
        if path == 'scale':
            x, y, z = value[0], value[2], value[1]
            return [-x if flip_parent != self.mirrored(obj) else x, y, z]
        transposed = [list(column) for column in zip(*AXES)]
        matrix = conjugate(transposed, quaternion_matrix(value))
        if flip_parent:
            matrix = conjugate([row[:3] for row in MIRROR[:3]], matrix)
        return matrix_euler(matrix, reference)

    def base_of(self, target):
        """The rigid model a morph target deforms: same parts, materials, vertex counts, and strip flags."""
        def shape(m):
            return [(p['material'], [row[6] for row in p['vertices']]) for p in m['parts']]
        want = shape(self.models[target])
        candidates = [path for path, m in self.models.items() if not m['kind'] & 0xFFFE and m['parts'] and shape(m) == want]

        def common(path):
            a, b = Path(path).stem, Path(target).stem
            return next((i for i, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
        return max(candidates, key=common, default=None)


def skinned_vertices(folder, model):
    """A skinned model as [(part index or None, [(world position, world normal, {node index: weight}, uv, flag)])],
    one entry per part; positions are in game units."""
    nodes, unit = folder.clump(model), model['scale'] / 4096
    out = []
    for index, part in enumerate(model['parts']):
        if 'weights' in part:
            vertices, group, uvs = [], [], iter(part['uvs'])
            for row in part['weights']:
                group.append(row)
                if row[3] & 0x200:
                    weights = {}
                    for x, y, z, word, nx, ny, nz, _ in group:
                        weights[word >> 10] = weights.get(word >> 10, 0) + (1.0 if word & 0x100 else (word & 0xFF) / 255)
                    total = sum(weights.values()) or 1
                    position = [0, 0, 0]
                    normal = [0, 0, 0]
                    for x, y, z, word, nx, ny, nz, _ in group:
                        w = (1.0 if word & 0x100 else (word & 0xFF) / 255) / total
                        matrix = folder.world(nodes[word >> 10])
                        p = transform(matrix, (x * unit, y * unit, z * unit))
                        n = rotate(matrix, (nx, ny, nz))
                        position = [a + w * b for a, b in zip(position, p)]
                        normal = [a + w * b for a, b in zip(normal, n)]
                    vertices.append((tuple(position), tuple(normal), {k: v / total for k, v in weights.items()},
                                     tuple(next(uvs)), group[-1][7]))
                    group = []
            out.append((None, vertices))
        else:
            matrix = folder.world(nodes[part['parent']])
            out.append((index, [(transform(matrix, tuple(c * unit for c in row[0:3])), tuple(rotate(matrix, row[3:6])),
                                 {part['parent']: 1.0}, tuple(row[7:9]), row[6]) for row in part['vertices']]))
    return out


class Writer:
    """A glTF document and its binary buffer, built up model by model."""

    def __init__(self, folder):
        self.folder = folder
        self.gltf = {'asset': {'version': '2.0', 'generator': 'IMOQ tools/assets/gltf.py'}, 'scene': 0,
                     'scenes': [{'nodes': []}], 'nodes': [], 'meshes': [], 'materials': [], 'textures': [], 'images': [],
                     'samplers': [{}], 'accessors': [], 'bufferViews': [], 'buffers': [], 'skins': []}
        self.blob = bytearray()
        self.material_index, self.image_index, self.skins = {}, {}, {}
        self.object_nodes, self.alpha_cache = {}, {}

    def objects(self):
        """One node per scene object, in the scene hierarchy, holding its rest pose as translation, rotation, and
        scale. Mirrored bones are flipped along X (see Folder.mirrored); each node's local transform undoes its
        parent's flip."""
        folder, gltf = self.folder, self.gltf
        names = folder.node_names()
        for obj in folder.objects():
            self.object_nodes[obj] = len(gltf['nodes'])
            gltf['nodes'].append({'name': names[obj]})
        for obj in folder.objects():
            parent = folder.parent(obj)
            matrix = folder.bone(obj)
            if parent is not None:
                matrix = matrix_multiply(invert(folder.bone(parent)), matrix)
                gltf['nodes'][self.object_nodes[parent]].setdefault('children', []).append(self.object_nodes[obj])
            else:
                gltf['scenes'][0]['nodes'].append(self.object_nodes[obj])
            translation, rotation, scale = decompose(convert_matrix(matrix))
            node = gltf['nodes'][self.object_nodes[obj]]
            node['translation'], node['rotation'], node['scale'] = translation, rotation, scale

    def animations(self):
        """A glTF animation per Anime chunk, with object controller keys as stored."""
        for path in self.folder.animations:
            if path.suffix != '.json':
                continue
            anim, controllers = self.folder.tracks(path)
            channels, samplers, seen = [], [], set()
            for obj, tracks in controllers:
                for target, keys in tracks.items():
                    if (obj, target) in seen:
                        continue
                    seen.add((obj, target))
                    times = [frame / FPS for frame, _ in keys]
                    width = len(keys[0][1])
                    data = b''.join(struct.pack('<f', t) for t in times)
                    times_index = self.accessor(data, len(times), 'SCALAR', 5126, ([min(times)], [max(times)]))
                    values = b''.join(struct.pack(f'<{width}f', *v) for _, v in keys)
                    values_index = self.accessor(values, len(keys), 'VEC4' if width == 4 else 'VEC3', 5126)
                    samplers.append({'input': times_index, 'output': values_index, 'interpolation': 'LINEAR'})
                    channels.append({'sampler': len(samplers) - 1, 'target': {'node': self.object_nodes[obj], 'path': target}})
            if channels:
                self.gltf.setdefault('animations', []).append(
                    {'name': path.stem, 'channels': channels, 'samplers': samplers, 'extras': {'frames': anim['frames']}})

    def accessor(self, data, count, kind, component, minmax=None):
        while len(self.blob) % 4:
            self.blob.append(0)
        self.gltf['bufferViews'].append({'buffer': 0, 'byteOffset': len(self.blob), 'byteLength': len(data)})
        self.blob.extend(data)
        entry = {'bufferView': len(self.gltf['bufferViews']) - 1, 'componentType': component, 'count': count, 'type': kind}
        if minmax:
            entry['min'], entry['max'] = minmax
        self.gltf['accessors'].append(entry)
        return len(self.gltf['accessors']) - 1

    def floats(self, values, kind):
        values = list(values)
        width = {'VEC2': 2, 'VEC3': 3, 'VEC4': 4}[kind]
        minmax = None
        if kind == 'VEC3':
            minmax = ([min(v[i] for v in values) for i in range(3)], [max(v[i] for v in values) for i in range(3)])
        return self.accessor(b''.join(struct.pack(f'<{width}f', *v) for v in values), len(values), kind, 5126, minmax)

    def indices(self, tris):
        return self.accessor(b''.join(struct.pack('<3I', *t) for t in tris), len(tris) * 3, 'SCALAR', 5125)

    def material(self, identifier, part=None):
        """The glTF material for a CCS material (None for shadows), one per skinned-model part when part is given."""
        key = (identifier, part)
        if key not in self.material_index:
            folder = self.folder
            label = 'shadow' if identifier is None else f'm{identifier}{"" if part is None else f"p{part}"}_{folder.name(identifier)}'
            # Strips wind both ways; the game draws both faces.
            entry = {'name': label, 'pbrMetallicRoughness': {'metallicFactor': 0, 'roughnessFactor': 1}, 'doubleSided': True}
            image = folder.textures.get(folder.materials.get(identifier))
            # The GS alpha-tests against aref (0x80 opaque); unreferenced, translucent, and shadow materials blend.
            alphas = self.texture_alphas(image) if image else {255}
            aref = folder.texture_aref.get(folder.materials.get(identifier), 0)
            if identifier is None or folder.material_alpha.get(identifier, 1.0) < 1:
                entry['alphaMode'] = 'BLEND'
            elif alphas != {255}:
                if aref:
                    entry['alphaMode'], entry['alphaCutoff'] = 'MASK', aref / 128
                else:
                    entry['alphaMode'] = 'BLEND'
            if image:
                if image not in self.image_index:
                    # Embedded, so the glTF opens anywhere; texture edits still go to the folder's PNGs.
                    data = (folder.directory / image).read_bytes()
                    while len(self.blob) % 4:
                        self.blob.append(0)
                    self.gltf['bufferViews'].append({'buffer': 0, 'byteOffset': len(self.blob), 'byteLength': len(data)})
                    self.blob.extend(data)
                    self.image_index[image] = len(self.gltf['images'])
                    self.gltf['images'].append({'name': Path(image).stem, 'mimeType': 'image/png',
                                                'bufferView': len(self.gltf['bufferViews']) - 1})
                    self.gltf['textures'].append({'source': self.image_index[image], 'sampler': 0})
                entry['pbrMetallicRoughness']['baseColorTexture'] = {'index': self.image_index[image]}
            self.material_index[key] = len(self.gltf['materials'])
            self.gltf['materials'].append(entry)
        return self.material_index[key]

    def texture_alphas(self, image):
        """The PNG alpha values a texture's pixels use."""
        if image not in self.alpha_cache:
            _, _, pixels, palette = png.read(self.folder.directory / image)
            self.alpha_cache[image] = {palette[i][3] for i in set(pixels)} if palette else set(pixels[3::4])
        return self.alpha_cache[image]

    def place(self, node, owner):
        """Attach a mesh node to its owner's object node; under a flipped bone it flips back."""
        node['parent'] = owner if owner in self.object_nodes else None
        if owner in self.object_nodes and self.folder.mirrored(owner):
            node['scale'] = [-1, 1, 1]

    def skin(self, nodes):
        """The glTF skin for a clump, made once, over the clump's object nodes in clump order."""
        key = tuple(nodes)
        if key not in self.skins:
            folder = self.folder
            inverse = b''.join(struct.pack('<16f', *matrix_columns(invert(convert_matrix(folder.bone(node))))) for node in nodes)
            self.gltf['skins'].append({'joints': [self.object_nodes[node] for node in nodes],
                                       'inverseBindMatrices': self.accessor(inverse, len(nodes), 'MAT4', 5126)})
            self.skins[key] = len(self.gltf['skins']) - 1
        return self.skins[key]

    def add(self, mesh, node):
        self.gltf['meshes'].append(mesh)
        node['mesh'] = len(self.gltf['meshes']) - 1
        owner = node.pop('parent', None)
        self.gltf['nodes'].append(node)
        if owner is None:
            self.gltf['scenes'][0]['nodes'].append(len(self.gltf['nodes']) - 1)
        else:
            self.gltf['nodes'][self.object_nodes[owner]].setdefault('children', []).append(len(self.gltf['nodes']) - 1)

    def save(self, out, name):
        gltf = self.gltf
        gltf['buffers'].append({'uri': f'{name}.bin', 'byteLength': len(self.blob)})
        for key in ('images', 'textures', 'samplers', 'skins'):
            if not gltf[key]:
                del gltf[key]
        if 'images' not in gltf:
            gltf.pop('samplers', None)
        out.mkdir(exist_ok=True)
        (out / f'{name}.bin').write_bytes(self.blob)
        (out / f'{name}.gltf').write_text(json.dumps(gltf, indent=1) + '\n')
        # The rest transforms this export used; importing converts back with them (see Folder.use_basis).
        (out / f'{name}.basis.json').write_text(json.dumps(self.folder.basis()) + '\n')


def rigid_primitives(writer, model, morphs):
    """One primitive per part, with a morph target per shape key in morphs."""
    unit = model['scale'] / 4096 * UNIT
    primitives = []
    for index, part in enumerate(model['parts']):
        rows = part['vertices']
        tris = triangles([row[6] for row in rows])
        if not tris:
            continue
        points = [to_gltf(*(c * unit for c in row[0:3])) for row in rows]
        normals = [gltf_normal(row[3:6]) for row in rows]
        primitive = {'attributes': {
            'POSITION': writer.floats(points, 'VEC3'), 'NORMAL': writer.floats(normals, 'VEC3'),
            'COLOR_0': writer.floats(((c / 255 for c in row[7:11]) for row in rows), 'VEC4'),
            'TEXCOORD_0': writer.floats(((row[11] / 256, 1 - row[12] / 256) for row in rows), 'VEC2')},
            'indices': writer.indices(tris), 'material': writer.material(part['material'])}
        if morphs:
            primitive['targets'] = []
            for morph in morphs:
                t_unit = morph['scale'] / 4096 * UNIT
                t_rows = morph['parts'][index]['vertices']
                deltas = [tuple(a - b for a, b in zip(to_gltf(*(c * t_unit for c in t[0:3])), p)) for t, p in zip(t_rows, points)]
                normal_deltas = [tuple(a - b for a, b in zip(gltf_normal(t[3:6]), n)) for t, n in zip(t_rows, normals)]
                primitive['targets'].append({'POSITION': writer.floats(deltas, 'VEC3'), 'NORMAL': writer.floats(normal_deltas, 'VEC3')})
        primitives.append(primitive)
    return primitives


def shadow_primitives(writer, model):
    unit = model['scale'] / 4096 * UNIT
    primitives = []
    for part in model['parts']:
        idx = part['indices']
        tris = [tuple(idx[i:i + 3]) for i in range(0, len(idx) - 2, 3)]
        if tris:
            points = [to_gltf(*(c * unit for c in row)) for row in part['positions']]
            primitives.append({'attributes': {'POSITION': writer.floats(points, 'VEC3')}, 'indices': writer.indices(tris),
                               'material': writer.material(None)})
    return primitives


def skinned_primitives(writer, model):
    primitives = []
    for (part_index, vertices), part in zip(skinned_vertices(writer.folder, model), model['parts']):
        tris = triangles([v[4] for v in vertices])
        if not tris:
            continue
        joints, weights = [], []
        for v in vertices:
            pairs = sorted(v[2].items(), key=lambda kv: -kv[1])[:4]
            pairs += [(0, 0.0)] * (4 - len(pairs))
            joints.append([j for j, _ in pairs])
            weights.append([w for _, w in pairs])
        primitives.append({'attributes': {
            'POSITION': writer.floats((to_gltf(*(c * UNIT for c in v[0])) for v in vertices), 'VEC3'),
            'NORMAL': writer.floats((gltf_normal(v[1]) for v in vertices), 'VEC3'),
            'TEXCOORD_0': writer.floats(((v[3][0] / 256, 1 - v[3][1] / 256) for v in vertices), 'VEC2'),
            'JOINTS_0': writer.accessor(b''.join(struct.pack('<4H', *j) for j in joints), len(joints), 'VEC4', 5123),
            'WEIGHTS_0': writer.floats(weights, 'VEC4')},
            'indices': writer.indices(tris), 'material': writer.material(part['material'], part_index)})
    return primitives


def export(directory):
    """Write <directory>/blender/<file>.gltf and .bin; returns the number of meshes."""
    folder = Folder(directory)
    writer = Writer(folder)
    writer.objects()
    targets = {}
    for path, model in folder.models.items():
        if model['kind'] & 0xFFFE == 0x600:
            base = folder.base_of(path)
            if base:
                targets.setdefault(base, []).append(path)
    exported = 0
    for path, model in folder.models.items():
        kind, stem = model['kind'] & 0xFFFE, Path(path).stem
        node, extras = {'name': stem, 'extras': {'model': path}}, None
        if kind == 0x0:
            shapes = targets.get(path, [])
            primitives = rigid_primitives(writer, model, [folder.models[t] for t in shapes])
            writer.place(node, folder.owners.get(model['model']))
            if shapes and primitives:
                node['extras']['targets'] = shapes
                extras = {'targetNames': [Path(t).stem for t in shapes]}
        elif kind == 0x8:
            primitives = shadow_primitives(writer, model)
            writer.place(node, folder.shadow_owners.get(model['model']))
        elif kind == 0x4 and folder.clump(model):
            primitives = skinned_primitives(writer, model)
            if primitives:
                node['skin'] = writer.skin(folder.clump(model))
        else:
            continue
        if not primitives:
            continue
        mesh = {'name': stem, 'primitives': primitives}
        if extras:
            mesh['extras'] = extras
        writer.add(mesh, node)
        exported += 1
    writer.animations()
    writer.save(folder.directory / 'blender', folder.directory.name.rsplit('.', 1)[0])
    return exported


COMPONENTS = {5120: 'b', 5121: 'B', 5122: 'h', 5123: 'H', 5125: 'I', 5126: 'f'}
WIDTHS = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4, 'MAT4': 16}
NORMALIZE = {5120: 127, 5121: 255, 5122: 32767, 5123: 65535}


def read_accessor(gltf, buffers, index):
    entry = gltf['accessors'][index]
    fmt, width = COMPONENTS[entry['componentType']], WIDTHS[entry['type']]
    if 'bufferView' not in entry:
        values = [(0,) * width] * entry['count']
    else:
        view = gltf['bufferViews'][entry['bufferView']]
        size = struct.calcsize(fmt) * width
        stride = view.get('byteStride', size)
        data = buffers[view['buffer']]
        base = view.get('byteOffset', 0) + entry.get('byteOffset', 0)
        values = [struct.unpack_from(f'<{width}{fmt}', data, base + i * stride) for i in range(entry['count'])]
    if 'sparse' in entry:
        sparse = entry['sparse']
        values = list(values)
        positions = read_view(gltf, buffers, sparse['indices'], COMPONENTS[sparse['indices']['componentType']], 1, sparse['count'])
        replacements = read_view(gltf, buffers, sparse['values'], fmt, width, sparse['count'])
        for (i,), v in zip(positions, replacements):
            values[i] = v
    if entry.get('normalized'):
        scale = NORMALIZE[entry['componentType']]
        values = [tuple(v / scale for v in row) for row in values]
    return values


def read_view(gltf, buffers, ref, fmt, width, count):
    view = gltf['bufferViews'][ref['bufferView']]
    base = view.get('byteOffset', 0) + ref.get('byteOffset', 0)
    size = struct.calcsize(fmt) * width
    return [struct.unpack_from(f'<{width}{fmt}', buffers[view['buffer']], base + i * size) for i in range(count)]


def node_matrix(node):
    """A glTF node's local transform as a row-major 4x4 matrix."""
    if 'matrix' in node:
        m = node['matrix']
        return [[m[c * 4 + r] for c in range(4)] for r in range(4)]
    x, y, z, w = node.get('rotation', (0, 0, 0, 1))
    sx, sy, sz = node.get('scale', (1, 1, 1))
    tx, ty, tz = node.get('translation', (0, 0, 0))
    rot = [[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
           [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
           [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]]
    return [[rot[i][0] * sx, rot[i][1] * sy, rot[i][2] * sz, (tx, ty, tz)[i]] for i in range(3)] + [[0, 0, 0, 1]]


def node_worlds(nodes):
    """A function giving each node's world matrix."""
    parents = {child: index for index, node in enumerate(nodes) for child in node.get('children', [])}
    cache = {}

    def world(index):
        if index not in cache:
            matrix = node_matrix(nodes[index])
            cache[index] = matrix_multiply(world(parents[index]), matrix) if index in parents else matrix
        return cache[index]
    return world


IDENTITY = [[float(r == c) for c in range(4)] for r in range(4)]


def mesh_correction(folder, gltf, mesh_index, owner):
    """The matrix taking a mesh's imported vertices back to where export placed them (glTF space), or None when its
    node has not moved. Only the mesh node's own transform counts: its owner's node may hold an animated pose, which
    import_animations reads."""
    index = next((i for i, n in enumerate(gltf['nodes']) if n.get('mesh') == mesh_index), None)
    if index is None:
        return None
    flip = owner is not None and folder.mirrored(owner)
    mirror = [[-1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]] if flip else IDENTITY
    matrix = matrix_multiply(invert(mirror), node_matrix(gltf['nodes'][index]))
    return None if all(abs(a - b) < 1e-6 for r, s in zip(matrix, IDENTITY) for a, b in zip(r, s)) else matrix


def normal_matrix(matrix):
    """The inverse transpose of a matrix's 3x3 part, which carries normals."""
    inverse = invert(matrix)
    return [[inverse[c][r] for c in range(3)] + [0] for r in range(3)] + [[0, 0, 0, 1]]


def skin_matrices(gltf, buffers, skin, rest):
    """Per joint, the matrix taking the file's bind geometry to the rest pose (see import_skinned). Nodes above the
    joints that export did not write (Blender's armature) still apply."""
    nodes = gltf['nodes']
    world = node_worlds(nodes)
    parents = {child: index for index, node in enumerate(nodes) for child in node.get('children', [])}
    entry = gltf['skins'][skin]
    count = len(entry['joints'])
    if 'inverseBindMatrices' in entry:
        inverse = [[[m[c * 4 + r] for c in range(4)] for r in range(4)] for m in read_accessor(gltf, buffers, entry['inverseBindMatrices'])]
    else:
        inverse = [IDENTITY] * count
    # Each joint converts through its rest world as export wrote it (found by name) and the file's inverse bind:
    # Blender drops bone scale from its rest and rebuilds the bind geometry around it, and posed joint nodes are
    # animation, which import_animations reads. A joint without an invertible rest (a collapsed bone) takes another
    # joint's matrix, since at rest they agree; when no joint has one, export's inverse binds undo the rests, leaving
    # the armature's transform.
    out, shared, armatures = [], None, {}
    for j, index in enumerate(entry['joints']):
        name = re.sub(r'\.\d{3}$', '', nodes[index].get('name', ''))
        if name not in rest:
            out.append(matrix_multiply(world(index), inverse[j]))  # a joint this export did not write keeps its pose
            continue
        above = index
        while above in parents and re.sub(r'\.\d{3}$', '', nodes[parents[above]].get('name', '')) in rest:
            above = parents[above]
        armature = world(parents[above]) if above in parents else IDENTITY
        if abs(determinant(rest[name])) > 1e-9 and abs(determinant(inverse[j])) > 1e-9:
            out.append(matrix_multiply(matrix_multiply(armature, rest[name]), inverse[j]))
            shared = shared or out[-1]
        else:
            out.append(None)
            armatures[j] = armature
    return [m if m is not None else (shared or armatures[j]) for j, m in enumerate(out)]


def rest_worlds(folder):
    """{node name: world matrix} for the object nodes as export writes them (glTF space)."""
    writer = Writer(folder)
    writer.objects()
    world = node_worlds(writer.gltf['nodes'])
    return {writer.gltf['nodes'][index]['name']: world(index) for index in writer.object_nodes.values()}


def clamp(value, low, high, what):
    if not low <= value <= high:
        raise ValueError(f'{what} {value} is outside {low}..{high}')
    return value


def canonical(by_material):
    """{material: sorted [(vertices without normals, normals)]} for triangles of rows (x, y, z, nx, ny, nz, colour, uv),
    rotated so equal triangles compare equal; degenerate triangles (repeated positions) are dropped."""
    out = {}
    for material, tris in by_material.items():
        items = []
        for tri in tris:
            if len({tuple(v[:3]) for v in tri}) < 3:
                continue
            plain = [tuple(v[:3]) + tuple(v[6:]) for v in tri]
            keys = [p[:3] + p[7:] for p in plain]  # rotate by position and UV, which must match exactly
            k = keys.index(min(keys))
            order = [(k + j) % 3 for j in range(3)]
            items.append((tuple(plain[i] for i in order), tuple(tuple(tri[i][3:6]) for i in order)))
        # Sort by position and UV only, so colours and normals within tolerance still pair up.
        out[material] = sorted(items, key=lambda item: tuple(v[:3] + v[7:] for v in item[0]))
    return out


def same_geometry(a, b):
    """Whether two models draw the same triangles. Normals are not compared: Blender recomputes them where faces
    meet, so even untouched meshes come back with some different normals."""
    if a.keys() != b.keys():
        return False
    for material in a:
        if len(a[material]) != len(b[material]):
            return False
        for (va, na), (vb, nb) in zip(a[material], b[material]):
            for p, q in zip(va, vb):  # position, colour, UV
                if p[:3] != q[:3] or p[7:] != q[7:] or any(abs(x - y) > COLOUR_TOLERANCE for x, y in zip(p[3:7], q[3:7])):
                    return False
    return True


def model_triangles(model):
    out = {}
    for part in model['parts']:
        rows = part['vertices']
        for a, b, c in triangles([row[6] for row in rows]):
            out.setdefault(part['material'], []).append([rows[i][:6] + rows[i][7:] for i in (a, b, c)])
    return out


class Mesh:
    """A glTF mesh read back: per primitive its material name, attributes, and triangles."""

    def __init__(self, gltf, buffers, mesh):
        self.name = re.sub(r'\.\d{3}$', '', mesh['name'])  # Blender suffixes duplicate names
        self.primitives = []
        self.target_names = (mesh.get('extras') or {}).get('targetNames', [])
        for primitive in mesh['primitives']:
            if primitive.get('mode', 4) != 4:
                raise ValueError(f'{self.name}: only triangle lists can be imported')
            material = gltf['materials'][primitive['material']]['name'] if 'material' in primitive else ''
            attrs = {k: read_accessor(gltf, buffers, v) for k, v in primitive['attributes'].items()
                     if not k.startswith('COLOR_')}
            colours = colour_attribute(primitive['attributes'], gltf, buffers)
            count = len(attrs['POSITION'])
            index_list = [i[0] for i in read_accessor(gltf, buffers, primitive['indices'])] if 'indices' in primitive \
                else list(range(count))
            targets = [{k: read_accessor(gltf, buffers, v) for k, v in t.items()} for t in primitive.get('targets', [])]
            self.primitives.append((material, attrs, colours, [index_list[k:k + 3] for k in range(0, len(index_list) - 2, 3)], targets))


def import_rigid(folder, path, mesh, rewritten, correction=None):
    """Rebuild a rigid model and the shape keys on it; correction maps moved vertices back (see mesh_correction)."""
    normals_by = normal_matrix(correction) if correction else None
    place = (lambda v: transform(correction, v)) if correction else (lambda v: v)
    orient = (lambda v: rotate(normals_by, v)) if correction else (lambda v: v)
    original = folder.models[path]
    unit = original['scale'] / 4096 * UNIT
    stem = mesh.name
    # Blender exports colours without alpha; vertices keep their original alpha, new ones are opaque (128).
    alphas = {tuple(row[0:3] + row[11:13]): row[10] for part in original['parts'] for row in part['vertices']}
    by_material, shapes = {}, {}
    for name, attrs, colours, tris_index, targets in mesh.primitives:
        match = MATERIAL.match(name)
        if not match:
            raise ValueError(f'{stem}: material {name!r} does not name a CCS material (m<id>_...)')
        count = len(attrs['POSITION'])
        raw_points, raw_normals = attrs['POSITION'], attrs.get('NORMAL', [(0, 1, 0)] * count)
        points, normals = [place(v) for v in raw_points], [orient(v) for v in raw_normals]
        colours = colours or [(128 / 255,) * 4] * count
        uvs = attrs.get('TEXCOORD_0', [(0, 1)] * count)
        rows = []
        for i in range(count):
            xyz = [clamp(round(c / unit), -32768, 32767, f'{stem} position') for c in from_gltf(*points[i])]
            normal = [max(-127, min(127, round(c * NORMAL))) for c in from_gltf(*normals[i])]
            colour = [max(0, min(255, round(c * 255))) for c in colours[i]]
            uv = [clamp(round(uvs[i][0] * 256), -32768, 32767, f'{stem} UV'),
                  clamp(round((1 - uvs[i][1]) * 256), -32768, 32767, f'{stem} UV')]
            if len(colour) == 3:
                colour.append(alphas.get(tuple(xyz + uv), 128))
            rows.append(tuple(xyz + normal + colour + uv))
            for t, target in enumerate(targets):
                # Shape keys map by the base vertex's position and UV to the target's float position and normal.
                p = place([a + b for a, b in zip(raw_points[i], target['POSITION'][i])])
                n = orient([a + b for a, b in zip(raw_normals[i], target.get('NORMAL', [(0, 0, 0)] * count)[i])])
                # Vertices that meet in the base (closed lips, say) can part in a target, so a key keeps every candidate.
                found = shapes.setdefault(t, {}).setdefault(tuple(xyz + uv), [])
                if (from_gltf(*p), from_gltf(*n)) not in found:
                    found.append((from_gltf(*p), from_gltf(*n)))
        tris = by_material.setdefault(int(match.group(1)), [])
        for k in tris_index:
            tri = [rows[k[j]] for j in range(3)]
            if len({tri[0][:3], tri[1][:3], tri[2][:3]}) == 3:
                tris.append(tri)
    model = original
    if not same_geometry(canonical(by_material), canonical(model_triangles(original))):
        parents = {part['material']: part['parent'] for part in original['parts']}
        default_parent = original['parts'][0]['parent'] if original['parts'] else 0
        parts = []
        for material, tris in by_material.items():
            vertices = sorted({v for t in tris for v in t})
            ids = {v: i for i, v in enumerate(vertices)}
            strip = stripify([tuple(ids[v] for v in t) for t in tris])
            rows = [list(vertices[v][:6]) + [flag] + list(vertices[v][6:]) for v, flag in strip]
            parts.append({'parent': parents.get(material, default_parent), 'material': material, 'vertices': rows})
        model = dict(original, parts=parts)
        write_json(folder.directory / path, model, rewritten, path)
    for t, target_name in enumerate(mesh.target_names):
        target_path = next((p for p in folder.models if Path(p).stem == target_name), None)
        if target_path is None or t not in shapes:
            continue
        target = folder.models[target_path]
        t_unit = target['scale'] / 4096 * UNIT
        parts = []
        for index, part in enumerate(model['parts']):
            old_part = target['parts'][min(index, len(target['parts']) - 1)]
            old = old_part['vertices'] if index < len(target['parts']) else []
            rows = []
            for i, row in enumerate(part['vertices']):
                found = shapes[t].get(tuple(row[0:3] + row[11:13]))
                if not found:
                    raise ValueError(f'{target_name}: no shape-key position for a vertex of {stem}')
                p, n = found[0]
                if len(found) > 1 and i < len(old):
                    p, n = min(found, key=lambda c: sum((a / t_unit - b) ** 2 for a, b in zip(c[0], old[i][0:3])))
                xyz = [clamp(round(c / t_unit), -32768, 32767, f'{target_name} position') for c in p]
                normal = [max(-127, min(127, round(c * NORMAL))) for c in n]
                if model is original and i < len(old) and xyz == old[i][0:3]:
                    normal = old[i][3:6]  # unchanged vertices keep their stored normal
                rows.append(xyz + normal + [row[6]])
            new = {'parent': old_part['parent'], 'material': part['material'], 'vertices': rows}
            if 'padding' in old_part and len(rows) == len(old):
                new['padding'] = old_part['padding']
            parts.append(new)
        if model is original and [[r[0:3] for r in p['vertices']] for p in parts] == [[r[0:3] for r in p['vertices']] for p in target['parts']]:
            continue
        write_json(folder.directory / target_path, dict(target, parts=parts), rewritten, target_path)


def import_shadow(folder, path, mesh, rewritten, correction=None):
    original = folder.models[path]
    unit = original['scale'] / 4096 * UNIT
    tris = []
    for _, attrs, _, tris_index, _ in mesh.primitives:
        points = [tuple(clamp(round(c / unit), -32768, 32767, f'{mesh.name} position')
                        for c in from_gltf(*(transform(correction, p) if correction else p)))
                  for p in attrs['POSITION']]
        tris += [tuple(points[i] for i in k) for k in tris_index if len({points[i] for i in k}) == 3]

    def key(triangles):
        out = []
        for t in triangles:
            k = t.index(min(t))
            out.append(t[k:] + t[:k])
        return sorted(out)
    old = [tuple(tuple(part['positions'][i]) for i in part['indices'][j:j + 3])
           for part in original['parts'] for j in range(0, len(part['indices']) - 2, 3)]
    if key(tris) == key([t for t in old if len(set(t)) == 3]):
        return
    positions = sorted({p for t in tris for p in t})
    ids = {p: i for i, p in enumerate(positions)}
    part = {'positions': [list(p) for p in positions], 'indices': [ids[p] for t in tris for p in t]}
    write_json(folder.directory / path, dict(original, parts=[part]), rewritten, path)


def import_skinned(folder, path, mesh, joint_names, joint_matrices, rewritten):
    """Rebuild a skinned model from vertices with joints and weights; joint_names maps JOINTS_0 values to bone names,
    and joint_matrices to the matrices that pose them (see skin_matrices)."""
    original = folder.models[path]
    joint_inverses = [invert(m) for m in joint_matrices]
    nodes, unit = folder.clump(original), original['scale'] / 4096
    bones = {name: i for i, name in enumerate(folder.joint_names(nodes))}
    skin_part = next((i for i, p in enumerate(original['parts']) if 'weights' in p), None)
    by_part = {}
    for name, attrs, _, tris_index, _ in mesh.primitives:
        match = MATERIAL.match(name)
        if not match:
            raise ValueError(f'{mesh.name}: material {name!r} does not name a CCS material (m<id>[p<part>]_...)')
        part = int(match.group(2)) if match.group(2) is not None else skin_part
        if part is None or part >= len(original['parts']):
            raise ValueError(f'{mesh.name}: material {name!r} names no part of this model')
        count = len(attrs['POSITION'])
        normals = attrs.get('NORMAL', [(0, 1, 0)] * count)
        uvs = attrs.get('TEXCOORD_0', [(0, 1)] * count)
        joints, weights = attrs.get('JOINTS_0'), attrs.get('WEIGHTS_0')
        vertices = []
        for i in range(count):
            influence, blend = {}, [[0.0] * 4 for _ in range(4)]
            if joints and weights:
                total = sum(w for w in weights[i] if w > 0) or 1
                for j, w in zip(joints[i], weights[i]):
                    if w > 0:
                        bone = bones.get(re.sub(r'\.\d{3}$', '', joint_names[j]))
                        if bone is None:
                            raise ValueError(f'{mesh.name}: bone {joint_names[j]!r} is not in the model\'s clump')
                        influence[bone] = influence.get(bone, 0) + w
                        blend = [[a + w / total * b for a, b in zip(ra, rb)] for ra, rb in zip(blend, joint_inverses[j])]
                # The bind geometry blends each joint's rest-to-file transform, so it inverts as a whole.
                blend = invert(blend)
            else:
                blend = [[float(r == c) for c in range(4)] for r in range(4)]
            position = tuple(c / UNIT for c in from_gltf(*transform(blend, attrs['POSITION'][i])))
            normal = tuple(from_gltf(*rotate(blend, normals[i])))
            uv = (clamp(round(uvs[i][0] * 256), -32768, 32767, f'{mesh.name} UV'),
                  clamp(round((1 - uvs[i][1]) * 256), -32768, 32767, f'{mesh.name} UV'))
            vertices.append((position, normal, influence, uv))
        by_part.setdefault(part, []).extend([tuple(vertices[k] for k in t) for t in tris_index])

    # Rebuilt positions snap to the model's grid in bone space, so allow a grid step.
    tolerance = max(POSITION_TOLERANCE, unit)

    def close(a, b):
        (pa, _, wa, ua), (pb, _, wb, ub) = a, b
        return (ua == ub and all(abs(x - y) <= tolerance for x, y in zip(pa, pb))
                and all(abs(wa.get(k, 0) - wb.get(k, 0)) <= WEIGHT_TOLERANCE for k in set(wa) | set(wb)))

    def solid(tris):
        return [t for t in tris if len({tuple(round(c / POSITION_TOLERANCE) for c in v[0]) for v in t}) == 3]

    def same(new, old):
        """Whether two triangle lists match one to one, pairing by UVs and then by closeness."""
        new, old = solid(new), solid(old)
        if len(new) != len(old):
            return False
        pool = {}
        for tri in old:
            pool.setdefault(tuple(sorted(v[3] for v in tri)), []).append(tri)
        for tri in new:
            candidates = pool.get(tuple(sorted(v[3] for v in tri)), [])
            for k, other in enumerate(candidates):
                if any(all(close(tri[(r + j) % 3], other[j]) for j in range(3)) for r in range(3)):
                    del candidates[k]
                    break
            else:
                return False
        return True

    old = {}
    for part_index, vertices in skinned_vertices(folder, original):
        index = skin_part if part_index is None else part_index
        old[index] = [tuple((v[0], v[1], v[2], v[3]) for v in (vertices[a], vertices[b], vertices[c]))
                      for a, b, c in triangles([v[4] for v in vertices])]
    if by_part.keys() == {k for k, v in old.items() if v} and all(same(tris, old[k]) for k, tris in by_part.items()):
        return
    parts = []
    for index, part in enumerate(original['parts']):
        tris = by_part.get(index, [])
        if 'weights' not in part:
            matrix = invert(folder.world(nodes[part['parent']]))
            rows = {}
            for t in tris:
                for p, n, _, uv in t:
                    xyz = [clamp(round(c / unit), -32768, 32767, f'{mesh.name} position') for c in transform(matrix, p)]
                    normal = [max(-127, min(127, round(c * NORMAL))) for c in rotate(matrix, n)]
                    rows.setdefault((p, n, uv), tuple(xyz + normal + list(uv)))
            vertices = sorted(set(rows.values()))
            ids = {v: i for i, v in enumerate(vertices)}
            strip = stripify([tuple(ids[rows[(p, n, uv)]] for p, n, _, uv in t) for t in tris])
            parts.append({'material': part['material'], 'unknown': part['unknown'], 'parent': part['parent'],
                          'vertices': [list(vertices[v][:6]) + [flag] + list(vertices[v][6:]) for v, flag in strip]})
            continue
        # Coincident vertices with different weights stay distinct.
        encoded = {}

        def key(p, n, influence, uv):
            return p, n, uv, tuple(sorted(influence.items()))
        for t in tris:
            for p, n, influence, uv in t:
                if key(p, n, influence, uv) in encoded:
                    continue
                pairs = sorted(influence.items(), key=lambda kv: -kv[1])[:2] or [(0, 1.0)]
                total = sum(w for _, w in pairs)
                first = round(pairs[0][1] / total * 255)
                if len(pairs) == 1 or first >= 255:
                    groups = [(pairs[0][0], 0x100)]
                else:
                    groups = [(pairs[0][0], first), (pairs[1][0], 255 - first)]
                words = []
                for k, (bone, weight) in enumerate(groups):
                    matrix = invert(folder.world(nodes[bone]))
                    xyz = [clamp(round(c / unit), -32768, 32767, f'{mesh.name} position') for c in transform(matrix, p)]
                    normal = [max(-127, min(127, round(c * NORMAL))) for c in rotate(matrix, n)]
                    word = bone << 10 | weight | (0x200 if k == len(groups) - 1 else 0)
                    words.append(xyz + [word] + normal)
                encoded[key(p, n, influence, uv)] = (tuple(tuple(w) for w in words), uv)
        vertices = sorted(set(encoded.values()))
        ids = {v: i for i, v in enumerate(vertices)}
        strip = stripify([tuple(ids[encoded[key(*v)]] for v in t) for t in tris])
        weights, uvs = [], []
        for v, flag in strip:
            words, uv = vertices[v]
            weights += [list(w) + [flag] for w in words]
            uvs.append(list(uv))
        parts.append({'material': part['material'], 'weights': weights, 'uvs': uvs})
    write_json(folder.directory / path, dict(original, parts=parts), rewritten, path)


# Motion differences below these count as unchanged: metres, radians, and scale factors. Blender's exporter keeps only
# the first and last keys of a channel whose components each vary by less than 1e-4, so translation and scale allow more.
MOTION_TOLERANCE = {'translation': 2e-4, 'rotation': 1e-3, 'scale': 2e-4}


def write_json(path, data, rewritten, record):
    """Write data as JSON when it differs from the file, noting record as rewritten."""
    text = dumps(data)
    if path.read_text() != text:
        path.write_text(text)
        rewritten.append(record)


def motion_distance(path, a, b):
    if path == 'rotation':
        return 2 * math.acos(min(1.0, abs(sum(x * y for x, y in zip(a, b)))))
    return max(abs(x - y) for x, y in zip(a, b))


def restore_signs(actual, obj, tracks):
    """Respell an object's glTF rotation and scale keys with its track's scale signs where the parity allows.
    Blender keeps a mirror's transform but may move its negative scale to another axis with a half turn; the game
    interpolates scale and rotation keys separately, so the original spelling is kept."""
    rotation, scale = actual.get((obj, 'rotation')), actual.get((obj, 'scale'))
    if not rotation or not scale or 'CUBICSPLINE' in (rotation[2], scale[2]):
        return
    reference = tracks['scale']
    times = sorted(set(rotation[0]) | set(scale[0]))
    rotations, scales, flipped, previous = [], [], False, None
    for time in times:
        q, size = sample(*rotation, time), sample(*scale, time)
        want = sample([f / FPS for f, _ in reference], [v for _, v in reference], 'LINEAR', time)
        flips = [-1 if (w < 0) != (v < 0) else 1 for w, v in zip(want, size)]
        if -1 in flips and flips.count(-1) % 2 == 0:
            size = [v * f for v, f in zip(size, flips)]
            m = quaternion_matrix(q)
            q = list(quaternion([[m[r][c] * flips[c] for c in range(3)] for r in range(3)]))
            flipped = True
        if previous and sum(a * b for a, b in zip(q, previous)) < 0:
            q = [-c for c in q]
        previous = q
        rotations.append(list(q))
        scales.append(list(size))
    if not flipped:
        return
    respelled = ((times, rotations, rotation[2]), (times, scales, scale[2]))
    # Respelling is exact only where the same axes flip throughout: check between keys as well as at them.
    checks = times + [(a + b) / 2 for a, b in zip(times, times[1:])]
    for time in checks:
        before = trs_matrix([0, 0, 0], sample(*rotation, time), sample(*scale, time))
        after = trs_matrix([0, 0, 0], sample(*respelled[0], time), sample(*respelled[1], time))
        if any(abs(a - b) > MOTION_TOLERANCE['scale'] for ra, rb in zip(before, after) for a, b in zip(ra, rb)):
            return
    actual[(obj, 'rotation')], actual[(obj, 'scale')] = respelled


def trs_matrix(translation, rotation, scale):
    r = quaternion_matrix(rotation)
    return [[r[i][0] * scale[0], r[i][1] * scale[1], r[i][2] * scale[2], translation[i]] for i in range(3)] + [[0, 0, 0, 1]]


def check_times(anim, keys, channel):
    """(seconds, resampled): when an imported track is compared with the original keys, and whether it is an
    editor's resampling of them."""
    times, interpolation = channel[0], channel[2]
    on_frames = all(abs(t * FPS - round(t * FPS)) < 1e-3 for t in times)
    steps = [b - a for a, b in zip(times, times[1:])]
    uniform = len(times) > 2 and max(steps) - min(steps) < 1e-4
    if interpolation != 'CUBICSPLINE' and (uniform or not on_frames):
        # An editor that resamples at its own rate (Blender samples every frame of its scene, 24 fps by default)
        # interpolates its own samples between them, so only the sample times say whether the motion changed.
        return times, True
    # Every played frame and every key on either side (some retail keys lie far past the end).
    frames = set(range(anim['frames'])) | {frame for frame, _ in keys} | {round(t * FPS) for t in times}
    return sorted({f / FPS for f in frames} | set(times)), False


def track_distance(path, expected, channel, time, resampled):
    """How far an imported channel's value at time is from the original keys' motion. A resampling editor's key
    times are its frames rounded to float32, so the original may move by up to its travel over that rounding; and
    it may evaluate rotation keys component-wise rather than by slerp (Blender's quaternion curves do), which parts
    from slerp between keys far apart."""
    value = sample(*channel, time)
    if not resampled:
        return motion_distance(path, sample(*expected, time), value)
    step = math.ulp(time) * 2 ** 29  # a float32 step at this time
    nlerps = (False, True) if path == 'rotation' else (False,)
    return min(motion_distance(path, sample(*expected, time, nlerp=n), value)
               - motion_distance(path, sample(*expected, time - step, nlerp=n), sample(*expected, time + step, nlerp=n))
               for n in nlerps)


def same_transform(tracks, changed, time):
    """Whether an object's composed glTF transform at time is unchanged by the edited channels."""
    def value(path, source):
        if source is tracks:
            keys = tracks[path]
            return sample([f / FPS for f, _ in keys], [v for _, v in keys], 'LINEAR', time)
        return sample(*source[path], time)
    expected = trs_matrix(*(value(p, tracks) for p in ('translation', 'rotation', 'scale')))
    actual = trs_matrix(*(value(p, changed if p in changed else tracks) for p in ('translation', 'rotation', 'scale')))
    if any(abs(expected[r][3] - actual[r][3]) > MOTION_TOLERANCE['translation'] for r in range(3)):
        return False
    if determinant(expected) * determinant(actual) < 0:
        return False
    for c in range(3):  # each axis: its length is a scale, its direction a rotation
        e, a = [expected[r][c] for r in range(3)], [actual[r][c] for r in range(3)]
        ne, na = math.sqrt(sum(x * x for x in e)), math.sqrt(sum(x * x for x in a))
        if abs(ne - na) > MOTION_TOLERANCE['scale']:
            return False
        if ne > 1e-6 and na > 1e-6 and math.sqrt(sum((x / ne - y / na) ** 2 for x, y in zip(e, a))) > MOTION_TOLERANCE['rotation']:
            return False
    return True


def rebuilt_track(folder, obj, path, channel, original):
    """A controller track from a glTF channel: its keys when they fall on frames, otherwise one key per frame."""
    times, values, interpolation = channel
    on_frames = all(abs(t * FPS - round(t * FPS)) < 1e-3 for t in times) and interpolation == 'LINEAR'
    if on_frames:
        keys = [(round(t * FPS), v) for t, v in zip(times, values)]
    else:
        first, last = round(times[0] * FPS), round(times[-1] * FPS)
        keys = [(frame, sample(times, values, interpolation, frame / FPS)) for frame in range(first, last + 1)]
    name = {'translation': 'position', 'rotation': 'rotation', 'scale': 'scale'}[path]
    if isinstance(original, list):
        reference = original
    elif original:
        reference = original['keys'][0][1:]
    else:
        reference = [0, 0, 0]
    out = []
    for frame, value in keys:
        game = folder.game_value(obj, path, value, reference)
        reference = game
        out.append([frame] + list(f32s(game)))
    if all(key[1:] == out[0][1:] for key in out):
        return name, out[0][1:]
    return name, {'keys': out}


def import_animations(folder, gltf, buffers, rewritten):
    """Rewrite the object controller tracks whose motion in the glTF's animations differs from their JSON."""
    nodes = {label: obj for obj, label in folder.node_names().items()}
    paths = {path.stem: path for path in folder.animations if path.suffix == '.json'}
    for entry in gltf.get('animations', []):
        label = entry.get('name', '')
        stem = label if label in paths else max((s for s in paths if label.startswith(s)), key=len, default=None)
        if stem is None:
            continue
        anim, controllers = folder.tracks(paths[stem])
        actual = {}
        for channel in entry['channels']:
            target = channel['target']
            if target.get('path') not in MOTION_TOLERANCE or 'node' not in target:
                continue
            obj = nodes.get(re.sub(r'\.\d{3}$', '', gltf['nodes'][target['node']].get('name', '')))
            if obj is None:
                continue
            sampler = entry['samplers'][channel['sampler']]
            # Times are float32 seconds; snap those within a thousandth of a frame to the frame.
            times = [round(v[0] * FPS) / FPS if abs(v[0] * FPS - round(v[0] * FPS)) < 1e-3 else v[0]
                     for v in read_accessor(gltf, buffers, sampler['input'])]
            actual[(obj, target['path'])] = (times,
                                             [list(v) for v in read_accessor(gltf, buffers, sampler['output'])],
                                             sampler.get('interpolation', 'LINEAR'))
        for obj, tracks in controllers:
            restore_signs(actual, obj, tracks)
        edits = {}
        for obj, tracks in controllers:
            for path, keys in tracks.items():
                channel = actual.get((obj, path))
                if channel is None:
                    continue
                times, values, interpolation = channel
                expected = ([frame / FPS for frame, _ in keys], [v for _, v in keys], 'LINEAR')
                checked, resampled = check_times(anim, keys, channel)
                if any(track_distance(path, expected, channel, t, resampled) > MOTION_TOLERANCE[path] for t in checked):
                    edits.setdefault(folder.name(obj), (obj, {}))[1][path] = channel
        # A transform glTF can spell several ways (a mirror as a scale sign or a turn) is unchanged when the composed
        # matrices agree at every checked frame.
        for name, (obj, changed) in list(edits.items()):
            tracks = dict(next(t for o, t in controllers if o == obj))
            checked = set()
            for path, channel in changed.items():
                checked |= set(check_times(anim, tracks[path], channel)[0])
            if all(same_transform(tracks, changed, t) for t in sorted(checked)):
                del edits[name]
        if not edits:
            continue
        for chunk in anim['chunks']:
            if chunk.get('type') != 'Controller' or folder.name(chunk['object']) not in edits:
                continue
            obj, changed = edits[folder.name(chunk['object'])]
            for path, channel in changed.items():
                name = {'translation': 'position', 'rotation': 'rotation', 'scale': 'scale'}[path]
                name, track = rebuilt_track(folder, obj, path, channel, chunk['tracks'].get(name))
                chunk['tracks'][name] = track
                if isinstance(track, dict):
                    anim['frames'] = max(anim['frames'], track['keys'][-1][0] + 1)
        write_json(paths[stem], anim, rewritten, paths[stem].relative_to(folder.directory).as_posix())


def import_(directory):
    """Rewrite the models/*.json whose geometry in blender/*.gltf differs; returns the rewritten paths."""
    folder = Folder(directory)
    stems = {Path(path).stem: path for path in folder.models}
    changed, rest = [], None
    for gltf_path in sorted((folder.directory / 'blender').glob('*.gltf')):
        if gltf_path.with_suffix('.basis.json').is_file():
            folder.use_basis(gltf_path.with_suffix('.basis.json'))
        gltf = json.loads(gltf_path.read_text())
        buffers = []
        for buffer in gltf.get('buffers', []):
            uri = buffer['uri']
            if uri.startswith('data:'):
                buffers.append(base64.b64decode(uri.split(',', 1)[1]))
            else:
                buffers.append((gltf_path.parent / uri).read_bytes())
        skins = {node['mesh']: node['skin'] for node in gltf.get('nodes', []) if 'mesh' in node and 'skin' in node}
        rest = rest if rest is not None else rest_worlds(folder)
        for mesh_index, entry in enumerate(gltf.get('meshes', [])):
            mesh = Mesh(gltf, buffers, entry)
            path = stems.get(mesh.name)
            if path is None:
                continue
            model = folder.models[path]
            kind = model['kind'] & 0xFFFE
            if kind == 0x0:
                correction = mesh_correction(folder, gltf, mesh_index, folder.owners.get(model['model']))
                import_rigid(folder, path, mesh, changed, correction)
            elif kind == 0x8:
                correction = mesh_correction(folder, gltf, mesh_index, folder.shadow_owners.get(model['model']))
                import_shadow(folder, path, mesh, changed, correction)
            elif kind == 0x4:
                if mesh_index not in skins:
                    raise ValueError(f'{mesh.name}: skinned model exported without its skin')
                joint_names = [gltf['nodes'][j].get('name', '') for j in gltf['skins'][skins[mesh_index]]['joints']]
                rest = rest if rest is not None else rest_worlds(folder)
                import_skinned(folder, path, mesh, joint_names, skin_matrices(gltf, buffers, skins[mesh_index], rest), changed)
        import_animations(folder, gltf, buffers, changed)
    return changed
