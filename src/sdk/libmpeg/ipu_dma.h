#ifndef MPEG_IPU_DMA_H
#define MPEG_IPU_DMA_H

typedef struct {
    unsigned long long tag;
    unsigned long long unused;
} IpuDmaTag;

static inline unsigned int _uncachedAddr(int addr)
{
    return (addr & 0x0FFFFFFF) | 0x20000000;
}

#endif
