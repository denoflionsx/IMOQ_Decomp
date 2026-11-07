"""Shortest decimal forms for float32 values, so JSON shows 89.99999 rather than 89.99999237060547."""
import struct


def f32(value):
    """The float with the shortest decimal form that packs to the same float32 bits as value."""
    bits = struct.pack('<f', value)
    for digits in range(1, 10):
        candidate = float(f'{value:.{digits}g}')
        if struct.pack('<f', candidate) == bits:
            return candidate
    return value


def f32s(values):
    return [f32(v) for v in values]
