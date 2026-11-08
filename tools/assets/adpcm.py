"""Sony SPU ADPCM (VAG data), as sound banks hold their samples.

A block is 16 bytes: a filter and shift byte, a flag byte, and 28 four-bit samples. Each sample is its nibble scaled
by the shift plus a prediction from the two before it. The game's samples begin with a silent block; a looped sample
flags its blocks 2, with 6 at the loop start and 3 on its last block, and any other sample flags its last block 1
and is followed by a fixed end block. Only the first block of a looped sample is flagged 0.

Decoding loses nothing a nibble holds: given the filter and shift of every block, the samples give the nibbles back,
so a sample's filter and shift bytes are enough to rebuild its retail blocks from its WAV. Where a decoded value was
clamped, more than one nibble gives it, so those blocks are kept whole.
"""
from array import array

FILTERS = ((0, 0), (60, 0), (115, -52), (98, -55), (122, -60))
END_BLOCK = bytes([0x00, 0x07]) + bytes([0x77]) * 14
SAMPLES = 28


def decode(data):
    """16-bit samples from whole blocks."""
    out, h1, h2 = array('h'), 0, 0
    for b in range(0, len(data), 16):
        k0, k1 = FILTERS[data[b] >> 4]
        shift = data[b] & 15
        for byte in data[b + 2:b + 16]:
            for nibble in (byte & 15, byte >> 4):
                value = (((nibble - 16 if nibble & 8 else nibble) << 12) >> shift) + ((h1 * k0 + h2 * k1 + 32) >> 6)
                value = -32768 if value < -32768 else 32767 if value > 32767 else value
                out.append(value)
                h2, h1 = h1, value
    return out


def flags(count, loop):
    """The flag byte of each block: loop is the loop's first block, or None."""
    if loop is None:
        return [0] * (count - 1) + [1]
    out = [0] + [2] * (count - 1)
    out[loop] = 6
    out[-1] = 3
    return out


def check_flags(data, loop):
    """The retail flags of a sample's audio blocks follow from its loop."""
    return [data[b + 1] for b in range(0, len(data), 16)] == flags(len(data) // 16, loop)


def block_from(target, header, mark, h1, h2):
    """The block whose nibbles give target with this filter and shift, or None if there is none."""
    k0, k1 = FILTERS[header >> 4]
    step = 1 << (12 - (header & 15))
    block, low = bytearray([header, mark]), None
    for x in target:
        delta = x - ((h1 * k0 + h2 * k1 + 32) >> 6)
        if delta % step or not -8 <= delta // step <= 7:
            return None
        nibble = (delta // step) & 15
        if low is None:
            low = nibble
        else:
            block.append(low | nibble << 4)
            low = None
        h2, h1 = h1, x
    return bytes(block)


def blocks_from(samples, shifts, loop):
    """Each block rebuilt from samples and its filter and shift byte (None where none gives them back)."""
    out, h1, h2 = [], 0, 0
    for index, mark in enumerate(flags(len(shifts), loop)):
        target = samples[index * SAMPLES:(index + 1) * SAMPLES]
        out.append(block_from(target, shifts[index], mark, h1, h2) if len(target) == SAMPLES else None)
        if len(target) == SAMPLES:
            h1, h2 = target[-1], target[-2]
    return out


def rebuild(samples, shifts, loop, kept=None):
    """Blocks from samples and each block's filter and shift byte, or None when the samples cannot have come from
    them (an edited WAV). kept gives whole blocks by index, used as they are."""
    if len(samples) != len(shifts) * SAMPLES:
        return None
    kept = kept or {}
    out = [kept.get(index, block) for index, block in enumerate(blocks_from(samples, shifts, loop))]
    return None if None in out else b''.join(out)


def mismatched(data, samples, shifts, loop):
    """Indexes of the blocks that rebuilding from samples does not give back (where a value was clamped)."""
    return [index for index, block in enumerate(blocks_from(samples, shifts, loop)) if block != data[index * 16:index * 16 + 16]]


def encode_block(target, h1, h2):
    """The filter and shift with the least error for 28 samples, given the two decoded samples before them."""
    best = None
    for index, (k0, k1) in enumerate(FILTERS):
        # Estimate the largest residual from the source samples, then choose the finest shift that holds it.
        p1, p2, peak = h1, h2, 0
        for x in target:
            peak = max(peak, abs(x - ((p1 * k0 + p2 * k1 + 32) >> 6)))
            p2, p1 = p1, x
        shift = 12
        while shift > 0 and peak > 7 << (12 - shift):
            shift -= 1
        for s in {shift, max(shift - 1, 0)}:
            step, q1, q2, error, nibbles = 1 << (12 - s), h1, h2, 0, []
            for x in target:
                prediction = (q1 * k0 + q2 * k1 + 32) >> 6
                nibble = max(-8, min(7, round((x - prediction) / step)))
                value = max(-32768, min(32767, nibble * step + prediction))
                error += (x - value) ** 2
                nibbles.append(nibble & 15)
                q2, q1 = q1, value
            if best is None or error < best[0]:
                best = (error, index << 4 | s, nibbles, q1, q2)
    return best[1:]


def encode(samples, loop):
    """New blocks for edited samples, padded to whole blocks with silence; loop is the loop's first block, or None."""
    samples = list(samples) + [0] * (-len(samples) % SAMPLES)
    count = len(samples) // SAMPLES
    marks = flags(count, loop)
    out, h1, h2 = bytearray(), 0, 0
    for index in range(count):
        header, nibbles, h1, h2 = encode_block(samples[index * SAMPLES:(index + 1) * SAMPLES], h1, h2)
        out += bytes([header, marks[index]]) + bytes(nibbles[i] | nibbles[i + 1] << 4 for i in range(0, SAMPLES, 2))
    return bytes(out)
