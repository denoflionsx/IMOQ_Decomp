// D:\usr\RpgUS\prog\system\syshelper.cpp
// Chunk-name helpers. Work in progress.

typedef unsigned long long u64;

// Chunk names are 32 bytes compared as four 64-bit words; the last two bytes
// are ignored.
int ccCmpChunkName(const char* a, const char* b)
{
    const u64* p = (const u64*)a;
    const u64* q = (const u64*)b;
    if (p[0] == q[0] && p[1] == q[1] && p[2] == q[2] && ((p[3] ^ q[3]) & 0x0000FFFFFFFFFFFFull) == 0) {
        return 1;
    }
    return 0;
}
