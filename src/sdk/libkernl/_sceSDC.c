#include "eekernel.h"

static inline void cache_operation(int operation, int offset, int index)
{
    __asm__ volatile("cache %0,%1(%2)" : : "i"(operation), "i"(offset), "r"(index) : "memory");
}

static inline void sync_cache(void)
{
    __asm__ volatile("sync" : : : "memory");
}

static inline unsigned int cache_tag(void)
{
    unsigned int tag;

    __asm__ volatile("mfc0 %0,$28" : "=r"(tag));
    return tag;
}

void _sceSDC(unsigned int start, unsigned int end)
{
    int index = 0;
    unsigned int address;

    // Each index addresses both ways; compare the loaded physical tag inclusively.
    do {
        sync_cache();
        cache_operation(0x10, 0, index);
        sync_cache();
        address = (cache_tag() & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            sync_cache();
            cache_operation(0x14, 0, index);
            sync_cache();
        }
        sync_cache();
        cache_operation(0x10, 1, index);
        sync_cache();
        address = (cache_tag() & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            sync_cache();
            cache_operation(0x14, 1, index);
            sync_cache();
        }
        sync_cache();
        index += 0x40;
    } while (index < 0x1000);
}

void SyncDCache(void* start, void* end)
{
    int enabled;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }
    _sceSDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
    if (enabled) {
        EIntr();
    }
}

void iSyncDCache(void* start, void* end)
{
    _sceSDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
}

void _sceIDC(unsigned int start, unsigned int end)
{
    int index = 0;
    unsigned int address;

    // Each index addresses both ways; compare the loaded physical tag inclusively.
    do {
        sync_cache();
        cache_operation(0x10, 0, index);
        sync_cache();
        address = (cache_tag() & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            sync_cache();
            cache_operation(0x16, 0, index);
            sync_cache();
        }
        sync_cache();
        cache_operation(0x10, 1, index);
        sync_cache();
        address = (cache_tag() & 0xFFFFF000) + index;
        if (address >= start && address <= end) {
            sync_cache();
            cache_operation(0x16, 1, index);
            sync_cache();
        }
        sync_cache();
        index += 0x40;
    } while (index < 0x1000);
}

void InvalidDCache(void* start, void* end)
{
    int enabled;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }
    _sceIDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
    if (enabled) {
        EIntr();
    }
}

void iInvalidDCache(void* start, void* end)
{
    _sceIDC((unsigned int)start & ~63U, (unsigned int)end & ~63U);
}
