// D:\usr\RpgUS\prog\system\syshelper.cpp
// Chunk-name helpers. Work in progress.

#include "types.h"

// Chunk names are 32 bytes compared as four 64-bit words; the last two bytes
// are ignored.
int ccCmpChunkName(const char* name1, const char* name2)
{
    if (((const u64*)name1)[0] == ((const u64*)name2)[0] &&
        ((const u64*)name1)[1] == ((const u64*)name2)[1] &&
        ((const u64*)name1)[2] == ((const u64*)name2)[2] &&
        ((((const u64*)name1)[3] ^ ((const u64*)name2)[3]) & 0x0000FFFFFFFFFFFFull) == 0) {
        return 1;
    }
    return 0;
}
