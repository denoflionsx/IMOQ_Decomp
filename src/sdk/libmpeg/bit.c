#include "mpeg_sysbit.h"

static void _sysbitFlush(SysBit* bit, int n);

void _sysbitInit(SysBit* bit, unsigned char* start, unsigned char* ring_start, int ring_size)
{
    bit->start = start;
    bit->buffer = 0;
    bit->ptr = start;
    bit->bits = 0;
    bit->position = 0;
    bit->ring_start = ring_start;
    bit->ring_end = ring_start + ring_size;
    bit->ring_size = ring_size;
    _sysbitFlush(bit, 0);
}

int _sysbitNext(SysBit* bit, int n)
{
    return (int)(bit->buffer >> (64 - n));
}

static void _sysbitFlush(SysBit* bit, int n)
{
    bit->buffer <<= n;
    bit->bits -= n;
    while (bit->bits <= 56) {
        bit->buffer |= (unsigned long long)*bit->ptr++ << (56 - bit->bits);
        if (bit->ptr >= bit->ring_end) {
            bit->ptr = bit->ring_start;
        }

        bit->bits += 8;
    }

    bit->position += n;
}

int _sysbitGet(SysBit* bit, int n)
{
    int value = _sysbitNext(bit, n);

    _sysbitFlush(bit, n);
    return value;
}

int _sysbitMarker(SysBit* bit)
{
    int value = _sysbitNext(bit, 1);

    _sysbitFlush(bit, 1);
    return value;
}

void _sysbitJump(SysBit* bit, int n)
{
    bit->buffer = 0;
    bit->bits = 0;
    bit->position += n << 3;
    bit->ptr = bit->start + (int)(bit->position >> 3);
    if (bit->ptr >= bit->ring_end) {
        bit->ptr -= bit->ring_size;
    }

    _sysbitFlush(bit, 0);
}

unsigned char* _sysbitPtr(SysBit* bit, int n)
{
    unsigned char* ptr = bit->start + (n >> 3);

    if (ptr >= bit->ring_end) {
        ptr -= bit->ring_size;
    }

    return ptr;
}
