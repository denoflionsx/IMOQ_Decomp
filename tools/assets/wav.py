"""16-bit PCM WAV files, the editable form of voice banks and cutscene audio."""
import wave

RATE = 48000


def write(path, samples, channels=1, rate=RATE):
    path.parent.mkdir(parents=True, exist_ok=True)
    with wave.open(str(path), 'wb') as file:
        file.setnchannels(channels)
        file.setsampwidth(2)
        file.setframerate(rate)
        file.writeframes(samples)


def read(path, channels=None):
    """Interleaved sample bytes; raises when the file is not 16-bit or not the expected channel count."""
    with wave.open(str(path), 'rb') as file:
        if file.getsampwidth() != 2 or (channels and file.getnchannels() != channels):
            raise ValueError(f'{path}: expected 16-bit PCM{f" with {channels} channels" if channels else ""}')
        return file.readframes(file.getnframes())
