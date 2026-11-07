"""Edit CCS models in Blender through glTF.

export: <CCS folder>/blender/<file>.gltf (+ .bin) with one mesh per rigid model (named after its models/*.json),
        placed at its object's rest pose, with materials that use the unpacked texture PNGs.
import: rebuild the models/*.json whose triangles changed in the glTF; unchanged models keep their exact data.

glTF is Y-up in metres; the game is Z-up, so a game vertex (x, y, z) is exported as (x, z, -y), and 1 game unit
is 1 cm. Positions are quantized back to the model's 16-bit grid (scale / 4096), normals to signed bytes of
length 64, colours to bytes (exported as value / 255), and UVs to 1/256ths. Triangles are restripped: a vertex with
flag 1 restarts a strip, flag 0 closes a triangle with the two before it, and winding alternates along a strip.
Skinned, shadow, and morph-target models are not exported yet; their JSON stays authoritative.
"""
import base64
import json
import math
import re
import struct
from pathlib import Path

import ccs as ccs_codec
import model as model_codec
from extract import scene

UNIT = 0.01  # metres per game unit
NORMAL = 64  # stored normals have this length
COLOUR_TOLERANCE = 2  # Blender stores colours as 8-bit sRGB, which shifts some linear byte values by a step


def colour_attribute(attributes, gltf, buffers):
    """The vertex colours to use. Blender 4.2 exports a constant white COLOR_0 for its material and the mesh's own
    colours as COLOR_1, so constant white sets are skipped and the last set with data wins."""
    chosen = None
    for name in sorted(k for k in attributes if k.startswith('COLOR_')):
        values = read_accessor(gltf, buffers, attributes[name])
        if any(any(abs(c - 1) > 1e-6 for c in v) for v in values):
            chosen = values
    return chosen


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


def matrix_columns(m):
    return [m[r][c] for c in range(4) for r in range(4)]


def convert_matrix(m):
    """A game-space 4x4 transform as the same transform in glTF space (axes swapped, metres)."""
    c = [[1, 0, 0], [0, 0, 1], [0, -1, 0]]  # to_gltf as a matrix
    rot = [[sum(c[i][k] * m[k][l] * c[j][l] for k in range(3) for l in range(3)) for j in range(3)] for i in range(3)]
    t = to_gltf(*[m[i][3] for i in range(3)])
    return [[*rot[i], t[i] * UNIT] for i in range(3)] + [[0, 0, 0, 1]]


def load(directory):
    manifest = json.loads((directory / 'ccs.json').read_text())
    names, materials, textures, owners = [], {}, {}, {}
    for entry in manifest['chunks']:
        kind = entry.get('type')
        if kind == 'Index':
            names = [o if isinstance(o, str) else o['name'] for o in entry['objects']]
        elif kind == 'Material':
            materials[entry['material']] = entry['texture']
        elif kind == 'Texture':
            textures[entry['texture']] = entry['images'][0]['image']
        elif kind == 'Obj':
            owners[entry['model']] = entry['object']
    models = {}
    for entry in manifest['chunks']:
        if entry.get('type') == 'Model' and entry.get('data', '').endswith('.json'):
            models[entry['data']] = json.loads((directory / entry['data']).read_text())
    return names, materials, textures, owners, models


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


def export(directory):
    directory = Path(directory)
    names, materials, textures, owners, models = load(directory)
    _, _, _, _, world = scene(ccs_codec.pack(directory))
    gltf = {'asset': {'version': '2.0', 'generator': 'IMOQ tools/assets/gltf.py'}, 'scene': 0, 'scenes': [{'nodes': []}],
            'nodes': [], 'meshes': [], 'materials': [], 'textures': [], 'images': [], 'samplers': [{}],
            'accessors': [], 'bufferViews': [], 'buffers': []}
    blob = bytearray()
    material_index, image_index = {}, {}

    def accessor(data, fmt, count, kind, component, normalized=False, minmax=None):
        while len(blob) % 4:
            blob.append(0)
        view = len(gltf['bufferViews'])
        gltf['bufferViews'].append({'buffer': 0, 'byteOffset': len(blob), 'byteLength': len(data)})
        blob.extend(data)
        entry = {'bufferView': view, 'componentType': component, 'count': count, 'type': kind}
        if normalized:
            entry['normalized'] = True
        if minmax:
            entry['min'], entry['max'] = minmax
        gltf['accessors'].append(entry)
        return len(gltf['accessors']) - 1

    def material(identifier):
        if identifier not in material_index:
            entry = {'name': f'm{identifier}_{names[identifier] if identifier < len(names) else ""}',
                     'pbrMetallicRoughness': {'metallicFactor': 0, 'roughnessFactor': 1}, 'alphaMode': 'BLEND'}
            image = textures.get(materials.get(identifier))
            if image:
                if image not in image_index:
                    image_index[image] = len(gltf['images'])
                    gltf['images'].append({'uri': f'../{image}'})
                    gltf['textures'].append({'source': image_index[image], 'sampler': 0})
                entry['pbrMetallicRoughness']['baseColorTexture'] = {'index': gltf['textures'].index(
                    {'source': image_index[image], 'sampler': 0})}
            material_index[identifier] = len(gltf['materials'])
            gltf['materials'].append(entry)
        return material_index[identifier]

    exported = 0
    for path, model in models.items():
        if model['kind'] & 0xFFFE or not model['parts']:
            continue
        unit = model['scale'] / 4096 * UNIT
        primitives = []
        for part in model['parts']:
            rows = part['vertices']
            tris = triangles([row[6] for row in rows])
            if not tris:
                continue
            points = [to_gltf(*(c * unit for c in row[0:3])) for row in rows]
            normals = []
            for row in rows:
                n = to_gltf(*(c / 127 for c in row[3:6]))
                length = math.sqrt(sum(c * c for c in n)) or 1
                normals.append(tuple(c / length for c in n))
            minmax = ([min(p[i] for p in points) for i in range(3)], [max(p[i] for p in points) for i in range(3)])
            attributes = {
                'POSITION': accessor(b''.join(struct.pack('<3f', *p) for p in points), None, len(rows), 'VEC3', 5126, minmax=minmax),
                'NORMAL': accessor(b''.join(struct.pack('<3f', *n) for n in normals), None, len(rows), 'VEC3', 5126),
                'COLOR_0': accessor(b''.join(struct.pack('<4f', *(c / 255 for c in row[7:11])) for row in rows), None,
                                    len(rows), 'VEC4', 5126),
                'TEXCOORD_0': accessor(b''.join(struct.pack('<2f', row[11] / 256, 1 - row[12] / 256) for row in rows),
                                       None, len(rows), 'VEC2', 5126)}
            indices = accessor(b''.join(struct.pack('<3I', *t) for t in tris), None, len(tris) * 3, 'SCALAR', 5125)
            primitives.append({'attributes': attributes, 'indices': indices, 'material': material(part['material'])})
        if not primitives:
            continue
        stem = Path(path).stem
        gltf['meshes'].append({'name': stem, 'primitives': primitives})
        node = {'name': stem, 'mesh': len(gltf['meshes']) - 1, 'extras': {'model': path}}
        owner = owners.get(model['model'])
        if owner is not None:
            node['matrix'] = matrix_columns(convert_matrix(world(owner)))
        gltf['scenes'][0]['nodes'].append(len(gltf['nodes']))
        gltf['nodes'].append(node)
        exported += 1
    out = directory / 'blender'
    out.mkdir(exist_ok=True)
    name = directory.name.rsplit('.', 1)[0]
    gltf['buffers'].append({'uri': f'{name}.bin', 'byteLength': len(blob)})
    if not gltf['images']:
        del gltf['images'], gltf['textures'], gltf['samplers']
    (out / f'{name}.bin').write_bytes(blob)
    (out / f'{name}.gltf').write_text(json.dumps(gltf, indent=1) + '\n')
    return exported


COMPONENTS = {5120: 'b', 5121: 'B', 5122: 'h', 5123: 'H', 5125: 'I', 5126: 'f'}
WIDTHS = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4}
NORMALIZE = {5120: 127, 5121: 255, 5122: 32767, 5123: 65535}


def read_accessor(gltf, buffers, index):
    entry = gltf['accessors'][index]
    view = gltf['bufferViews'][entry['bufferView']]
    fmt, width = COMPONENTS[entry['componentType']], WIDTHS[entry['type']]
    size = struct.calcsize(fmt) * width
    stride = view.get('byteStride', size)
    data = buffers[view['buffer']]
    base = view.get('byteOffset', 0) + entry.get('byteOffset', 0)
    values = [struct.unpack_from(f'<{width}{fmt}', data, base + i * stride) for i in range(entry['count'])]
    if entry.get('normalized'):
        scale = NORMALIZE[entry['componentType']]
        values = [tuple(v / scale for v in row) for row in values]
    return values


def clamp(value, low, high, what):
    if not low <= value <= high:
        raise ValueError(f'{what} {value} is outside {low}..{high}')
    return value


def import_(directory):
    """Rewrite the models/*.json whose geometry in blender/*.gltf differs; returns the rewritten paths."""
    directory = Path(directory)
    names, materials, textures, owners, models = load(directory)
    stems = {Path(path).stem: path for path in models}
    changed = []
    for gltf_path in sorted((directory / 'blender').glob('*.gltf')):
        gltf = json.loads(gltf_path.read_text())
        buffers = []
        for buffer in gltf['buffers']:
            uri = buffer['uri']
            if uri.startswith('data:'):
                buffers.append(base64.b64decode(uri.split(',', 1)[1]))
            else:
                buffers.append((gltf_path.parent / uri).read_bytes())
        for mesh in gltf.get('meshes', []):
            stem = re.sub(r'\.\d{3}$', '', mesh['name'])  # Blender suffixes duplicate names
            path = stems.get(stem)
            if path is None:
                continue
            original = models[path]
            unit = original['scale'] / 4096 * UNIT
            # Blender exports colours without alpha; vertices keep their original alpha, new ones are opaque (128).
            alphas = {tuple(row[0:3] + row[11:13]): row[10] for part in original['parts'] for row in part['vertices']}
            by_material = {}
            for primitive in mesh['primitives']:
                if primitive.get('mode', 4) != 4:
                    raise ValueError(f'{stem}: only triangle lists can be imported')
                name = gltf['materials'][primitive['material']]['name'] if 'material' in primitive else ''
                match = re.match(r'm(\d+)_', name)
                if not match:
                    raise ValueError(f'{stem}: material {name!r} does not name a CCS material (m<id>_...)')
                attrs = primitive['attributes']
                points = read_accessor(gltf, buffers, attrs['POSITION'])
                count = len(points)
                normals = read_accessor(gltf, buffers, attrs['NORMAL']) if 'NORMAL' in attrs else [(0, 0, 1)] * count
                colours = colour_attribute(attrs, gltf, buffers) or [(128 / 255,) * 4] * count
                uvs = read_accessor(gltf, buffers, attrs['TEXCOORD_0']) if 'TEXCOORD_0' in attrs else [(0, 1)] * count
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
                index_list = [i[0] for i in read_accessor(gltf, buffers, primitive['indices'])] if 'indices' in primitive \
                    else list(range(count))
                tris = by_material.setdefault(int(match.group(1)), [])
                for k in range(0, len(index_list), 3):
                    tri = [rows[index_list[k + j]] for j in range(3)]
                    if len({tri[0][:3], tri[1][:3], tri[2][:3]}) == 3:
                        tris.append(tri)
            if same_geometry(canonical(by_material), canonical(model_triangles(original))):
                continue
            parents = {part['material']: part['parent'] for part in original['parts']}
            default_parent = original['parts'][0]['parent'] if original['parts'] else 0
            parts = []
            for material, tris in by_material.items():
                vertices = sorted({v for t in tris for v in t})
                ids = {v: i for i, v in enumerate(vertices)}
                strip = stripify([tuple(ids[v] for v in t) for t in tris])
                rows = [list(vertices[v][:6]) + [flag] + list(vertices[v][6:]) for v, flag in strip]
                parts.append({'parent': parents.get(material, default_parent), 'material': material, 'vertices': rows})
            rebuilt = dict(original, parts=parts)
            (directory / path).write_text(model_codec.dumps(rebuilt))
            changed.append(path)
    return changed
