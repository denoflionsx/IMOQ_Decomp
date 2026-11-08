"""Sony SQ sequences and standard MIDI files.

An SQ file is a Vers chunk, a Sequ chunk, and a Midi chunk holding one sequence: a data offset, the resolution in
ticks per quarter note, and a MIDI event stream. The stream differs from a standard MIDI track in two ways. A
note-off carries only its key. And an event whose last data byte has its top bit set is followed by the next event
with no delta time (a delta of zero). Under running status a one-byte event cannot carry that flag, as its byte
would read as a status byte. The game's sequences also write other zero deltas out, with no rule the events show,
so each sequence records which (its explicit zeros); they apply while its events are unchanged. A meta event ends
running status; channel events otherwise use it.

Sequences unpack to format 0 MIDI files at their own resolution. Packing takes format 0 or 1 files: tracks are
merged, note-off velocities dropped, and meta events other than tempo and the end of track left out, as the
game's sequences have no others.
"""
import hashlib
import struct

DATA_BYTES = {0x8: 1, 0x9: 2, 0xA: 2, 0xB: 2, 0xC: 1, 0xD: 1, 0xE: 2}
KEPT_META = (0x51, 0x2F)
NOTE_OFF_VELOCITY = 0x40


def read_vlq(data, position):
    value = 0
    while True:
        byte = data[position]
        position += 1
        value = value << 7 | byte & 0x7F
        if not byte & 0x80:
            return value, position


def vlq(value):
    out = [value & 0x7F]
    value >>= 7
    while value:
        out.append(value & 0x7F | 0x80)
        value >>= 7
    return bytes(reversed(out))


def chunk(tag, body):
    """An SCEI chunk: its tag as two little-endian words (so 'SCEIVers' reads IECSsreV), then its size including
    the header."""
    return tag[:4][::-1] + tag[4:][::-1] + struct.pack('<I', 12 + len(body)) + body


def parse_sq(data):
    """(resolution, events, explicit zeros) from an SQ file. An event is (delta, status, data): a meta event has
    status 0xFF and data of its type and contents; a note-off's data is its key alone. The explicit zeros are the
    events whose zero delta is written out where it could have been implied."""
    if data[:8] != b'IECSsreV' or data[16:24] != b'IECSuqeS' or data[48:56] != b'IECSidiM':
        raise ValueError('not an SQ sequence')
    midi = 48
    count = struct.unpack_from('<I', data, midi + 12)[0] + 1
    if count != 1:
        raise ValueError(f'{count} sequences in one Midi chunk')
    start = midi + struct.unpack_from('<I', data, midi + 16)[0]
    offset, resolution = struct.unpack_from('<IH', data, start)
    position, events, explicit, status, delta_next, forced = start + offset, [], [], None, True, True
    while True:
        if delta_next:
            delta, position = read_vlq(data, position)
            if delta == 0 and not forced:
                explicit.append(len(events))
        else:
            delta = 0
        byte = data[position]
        if byte == 0xFF:
            kind, size = data[position + 1], data[position + 2]
            events.append((delta, 0xFF, bytes([kind]) + bytes(data[position + 3:position + 3 + size])))
            position += 3 + size
            status, delta_next, forced = None, True, True
            if kind == 0x2F:
                return resolution, events, explicit
            continue
        running = not byte & 0x80
        if not running:
            status = byte
            position += 1
        count = DATA_BYTES[status >> 4]
        raw = data[position:position + count]
        position += count
        delta_next = not raw[-1] & 0x80
        forced = running and count == 1  # the next delta must be written out
        events.append((delta, status, bytes(raw[:-1]) + bytes([raw[-1] & 0x7F])))


def write_sq(resolution, events, explicit=()):
    """An SQ file; explicit lists the events whose zero delta is written out rather than implied."""
    explicit, stream, status = set(explicit), bytearray(), None
    implied = False
    for index, (delta, kind, data) in enumerate(events):
        if not implied:
            stream += vlq(delta)
        if kind == 0xFF:
            stream += bytes([0xFF, data[0], len(data) - 1]) + data[1:]
            status, implied = None, False
            continue
        running = kind == status
        if not running:
            stream.append(kind)
            status = kind
        following = events[index + 1] if index + 1 < len(events) else None
        # Under running status a one-byte event's flagged byte would read as a status byte, so its next delta is
        # written out.
        implied = following is not None and following[0] == 0 and index + 1 not in explicit and not (running and len(data) == 1)
        stream += data[:-1] + bytes([data[-1] | (0x80 if implied else 0)])
    body = struct.pack('<IIIH', 0, 0x14, 6, resolution) + bytes(stream)
    body += b'\xFF' * (-(12 + len(body)) % 16)
    midi = chunk(b'SCEIMidi', body)
    total = 16 + 32 + len(midi)
    return (chunk(b'SCEIVers', struct.pack('<HH', 0, 1)) + chunk(b'SCEISequ', struct.pack('<5i', total, -1, 0x30, -1, -1))
            + midi)


def fingerprint(resolution, events):
    """A short hash of a sequence's events, telling whether its explicit zeros still apply."""
    digest = hashlib.sha1(repr((resolution, events)).encode())
    return digest.hexdigest()[:16]


def write_midi(resolution, events):
    """A format 0 standard MIDI file."""
    track, status = bytearray(), None
    for delta, kind, data in events:
        track += vlq(delta)
        if kind == 0xFF:
            track += bytes([0xFF, data[0]]) + vlq(len(data) - 1) + data[1:]
            status = None
            continue
        if kind != status:
            track.append(kind)
            status = kind
        track += data + (bytes([NOTE_OFF_VELOCITY]) if kind >> 4 == 0x8 else b'')
    return (b'MThd' + struct.pack('>IHHH', 6, 0, 1, resolution) + b'MTrk' + struct.pack('>I', len(track)) + bytes(track))


def read_midi(data, where):
    """(resolution, events) from a format 0 or 1 standard MIDI file, merged into one track in the SQ form."""
    if data[:4] != b'MThd':
        raise ValueError(f'{where}: not a MIDI file')
    _, form, tracks, division = struct.unpack_from('>IHHH', data, 4)
    if form > 1 or division & 0x8000:
        raise ValueError(f'{where}: only format 0 and 1 files with ticks per quarter note are supported')
    position, timed, end = 8 + struct.unpack_from('>I', data, 4)[0], [], 0
    for track in range(tracks):
        if data[position:position + 4] != b'MTrk':
            raise ValueError(f'{where}: track {track} is not an MTrk chunk')
        size = struct.unpack_from('>I', data, position + 4)[0]
        p, stop, time, status = position + 8, position + 8 + size, 0, None
        while p < stop:
            delta, p = read_vlq(data, p)
            time += delta
            byte = data[p]
            if byte == 0xFF:
                kind = data[p + 1]
                length, q = read_vlq(data, p + 2)
                if kind == 0x2F:
                    end = max(end, time)
                elif kind in KEPT_META:
                    timed.append((time, track, len(timed), 0xFF, bytes([kind]) + data[q:q + length]))
                p = q + length
                continue
            if byte in (0xF0, 0xF7):
                length, q = read_vlq(data, p + 1)
                p = q + length
                continue
            if byte & 0x80:
                status = byte
                p += 1
            if status is None:
                raise ValueError(f'{where}: running status with no status byte')
            count = 1 if status >> 4 in (0xC, 0xD) else 2
            raw = bytes(data[p:p + count])
            p += count
            timed.append((time, track, len(timed), status, raw[:1] if status >> 4 == 0x8 else raw))
        position = stop
    timed.sort()
    events, previous = [], 0
    for time, _, _, kind, payload in timed:
        events.append((time - previous, kind, payload))
        previous = time
    events.append((max(end, previous) - previous, 0xFF, b'\x2F'))
    return division, events
