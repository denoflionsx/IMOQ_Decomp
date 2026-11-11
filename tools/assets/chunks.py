"""CCS chunk types and the chunk walk.

A CCS file is a sequence of chunks: a 16-bit type, a 16-bit tag (0xCCCC), a size in words, and the payload.
Setup chunks are decoded by ccStream::DecodeSetupSection and frame chunks by DecodeFrameChunk. Controller
chunks appear only inside Anime payloads.
"""
import struct

CHUNKS = {
    0x0001: 'Header', 0x0002: 'Index', 0x0003: 'Setup', 0x0005: 'Frame', 0x0100: 'Obj', 0x0102: 'Controller',
    0x0200: 'Material', 0x0300: 'Texture', 0x0400: 'Clut', 0x0500: 'Camera', 0x0600: 'Light', 0x0700: 'Anime',
    0x0800: 'Model', 0x0900: 'Clump', 0x0A00: 'ExtObj', 0x0B00: 'Hit', 0x0C00: 'Bbox', 0x0D00: 'Particle',
    0x0E00: 'Eff', 0x1000: 'BltGrp', 0x1100: 'FBRect', 0x1200: 'FBPage', 0x1300: 'DummyPos', 0x1400: 'DummyPosRot',
    0x1700: 'Layer', 0x1800: 'Shadow', 0x1900: 'Morpher', 0x2000: 'Obj2', 0x2200: 'Pcm',
    0x0202: 'MaterialController', 0x0603: 'DistantLightController', 0x0605: 'DirectLightController',
    0x0607: 'SpotLightController', 0x0609: 'OmniLightController',
    0xFF01: 'F_Top', 0x0101: 'F_Obj', 0x0108: 'F_Note', 0x0201: 'F_Material', 0x0502: 'F_Camera',
    0x0601: 'F_Ambient', 0x0602: 'F_DistantLight', 0x0604: 'F_DirectLight', 0x0606: 'F_SpotLight',
    0x0608: 'F_OmniLight', 0x0802: 'F_ModelVertex', 0x0803: 'F_ModelNormal', 0x1801: 'F_Shadow',
    0x1901: 'F_Morpher', 0x2201: 'F_Pcm',
}
TYPES = {name: kind for kind, name in CHUNKS.items()}
TAG = 0xCCCC


def name(kind):
    return CHUNKS.get(kind, f'{kind:#06x}')


def kind(name):
    return TYPES.get(name) or int(name, 16)


def pad4(size):
    return (size + 3) & ~3


def texture_end(data, offset):
    # Texture chunk sizes are unreliable; the header gives the pixel size and mip count.
    *_, mips, _, _, _, _, _, words = struct.unpack_from('<IIIBBBBBBHII', data, offset + 8)
    position = offset + 36 + words * 4
    for _ in range(mips):
        _, count = struct.unpack_from('<II', data, position)
        position += 8 + count * 4
    return position


def model_end(data, offset):
    """Model chunk sizes are unreliable, so the parts are walked instead (see model.py for the layouts)."""
    _, _, model_kind, parts = struct.unpack_from('<IfHH', data, offset + 8)
    position, model_kind = offset + 28, model_kind & 0xFFFE
    for index in range(parts):
        if model_kind in (0x0, 0x600):
            count = struct.unpack_from('<I', data, position + 8)[0]
            position += 12 + pad4(count * 6) + count * (12 if model_kind == 0x0 else 4)
        elif model_kind == 0x8:
            count, indices = struct.unpack_from('<II', data, position)
            position += 8 + pad4(count * 6) + indices * 4
        elif model_kind == 0x4:
            _, count, skinned = struct.unpack_from('<III', data, position)
            if index == parts - 1 and skinned:
                position += 12 + skinned * 12 + count * 4
            else:
                position += 16 + pad4(count * 6) + count * 8
        else:
            raise ValueError(f'unknown model kind {model_kind:#x} at {offset:#x}')
    return position


def chunks(data):
    """(offset, type, size in words, end) for each chunk. The upper half of the type word is ignored."""
    position = 0
    while position + 8 <= len(data):
        chunk_kind, _, words = struct.unpack_from('<HHI', data, position)
        if chunk_kind == 0x0300:
            end = texture_end(data, position)
        elif chunk_kind == 0x0800:
            end = model_end(data, position)
        else:
            end = position + 8 + words * 4
        yield position, chunk_kind, words, end
        position = end
