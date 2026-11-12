"""16-bit PCM WAV files, the editable form of voice banks, sound bank samples, and cutscene audio."""
import struct
import wave

RATE = 48000


def write(path, samples, channels=1, rate=RATE):
    path.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(path), 'wb') as file:
        file.setnchannels(channels)
        file.setsampwidth(2)
        file.setframerate(rate)
        file.writeframes(samples)


def read(path, channels, rate=RATE):
    """Interleaved sample bytes; raises unless the file is 16-bit PCM with the given channels and rate."""
    with wave.open(str(path), 'rb') as file:
        if (file.getsampwidth(), file.getnchannels(), file.getframerate()) != (2, channels, rate):
            raise ValueError(f'{path}: expected 16-bit PCM, {channels} channel(s) at {rate} Hz, not '
                             f'{file.getsampwidth() * 8}-bit, {file.getnchannels()} channel(s) at {file.getframerate()} Hz')
        return file.readframes(file.getnframes())


def write_chunks(path, samples, rate, chunks):
    """A mono 16-bit WAV with extra RIFF chunks after its data, as (four-character id, bytes) pairs."""
    body = b'WAVE' + riff_chunk(b'fmt ', struct.pack('<HHIIHH', 1, 1, rate, rate * 2, 2, 16)) + riff_chunk(b'data', samples)
    for name, data in chunks:
        body += riff_chunk(name, data)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_bytes(b'RIFF' + struct.pack('<I', len(body)) + body)


def riff_chunk(name, data):
    return name + struct.pack('<I', len(data)) + data + b'\0' * (len(data) & 1)


def read_chunks(path):
    """(rate, mono 16-bit sample bytes, {chunk id: bytes}) from a WAV file."""
    data = path.read_bytes()
    if data[:4] != b'RIFF' or data[8:12] != b'WAVE':
        raise ValueError(f'{path}: not a WAV file')
    chunks, position = {}, 12
    while position + 8 <= len(data):
        name, size = data[position:position + 4], struct.unpack_from('<I', data, position + 4)[0]
        chunks.setdefault(name, data[position + 8:position + 8 + size])
        position += 8 + size + (size & 1)
    form, channels, rate, _, _, bits = struct.unpack_from('<HHIIHH', chunks[b'fmt '])
    if form != 1 or channels != 1 or bits != 16:
        raise ValueError(f'{path}: expected mono 16-bit PCM')
    return rate, chunks[b'data'], chunks
