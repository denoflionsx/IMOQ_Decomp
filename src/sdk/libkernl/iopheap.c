#include "sifrpc.h"
#include "types.h"

typedef struct {
    void* addr;
    char path[252];
} LoadRequest;

static sceSifClientData cd __attribute__((aligned(64)));
static spointer rdata[16] __attribute__((aligned(64)));
static spointer sdata[16] __attribute__((aligned(64)));
static LoadRequest _lih_data __attribute__((aligned(64)));
static int _bind = -1;

int sceSifInitIopHeap(void)
{
    int i;

    while (1) {
        if (sceSifBindRpc(&cd, 0x80000003, 0) < 0) {
            return -1;
        }

        if (cd.serve) {
            _bind = 0;
            break;
        }

        // Delay before retrying the bind
        for (i = 0x100000; i != -1; i--) {
        }
    }

    return 0;
}

void* sceSifAllocIopHeap(unsigned int size)
{
    if (_bind < 0) {
        return 0;
    }

    sdata[0] = size;
    if (sceSifCallRpc(&cd, 1, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0;
    }

    return (void*)rdata[0];
}

void* sceSifAllocSysMemory(int mode, unsigned int size, void* addr)
{
    if (_bind < 0) {
        return 0;
    }

    sdata[0] = size;
    sdata[1] = mode;
    sdata[2] = (spointer)addr;
    if (sceSifCallRpc(&cd, 4, 0, sdata, 12, rdata, 4, 0, 0) < 0) {
        return 0;
    }

    return (void*)rdata[0];
}

int sceSifFreeSysMemory(void* addr)
{
    if (_bind < 0) {
        return 0;
    }

    sdata[0] = (spointer)addr;
    if (sceSifCallRpc(&cd, 2, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return -1;
    }

    return rdata[0];
}

int sceSifFreeIopHeap(void* addr)
{
    return sceSifFreeSysMemory(addr);
}

int sceSifLoadIopHeap(const char* filename, void* addr)
{
    int i;

    if (_bind < 0) {
        return 0;
    }

    for (i = 0; i < 252 && (_lih_data.path[i] = filename[i]); i++) {
    }

    if (i == 252) {
        i = 251;
        _lih_data.path[i] = 0;
    }

    _lih_data.addr = addr;
    _lih_data.path[251] = 0;
    if (sceSifCallRpc(&cd, 3, 0, &_lih_data, i + 5, rdata, 4, 0, 0) < 0) {
        return -1;
    }

    return rdata[0];
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
unsigned int sceSifQueryMemSize(void)
{
    if (_bind < 0) {
        return 0;
    }

    if (sceSifCallRpc(&cd, 5, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }

    return rdata[0];
}

unsigned int sceSifQueryMaxFreeMemSize(void)
{
    if (_bind < 0) {
        return 0;
    }

    if (sceSifCallRpc(&cd, 6, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }

    return rdata[0];
}

unsigned int sceSifQueryTotalFreeMemSize(void)
{
    if (_bind < 0) {
        return 0;
    }

    if (sceSifCallRpc(&cd, 7, 0, 0, 0, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }

    return rdata[0];
}

void* sceSifQueryBlockTopAddress(void* addr)
{
    if (_bind < 0) {
        return 0;
    }

    sdata[0] = (spointer)addr;
    if (sceSifCallRpc(&cd, 8, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return (void*)0xFFFFFFFF;
    }

    return (void*)rdata[0];
}

unsigned int sceSifQueryBlockSize(void* addr)
{
    if (_bind < 0) {
        return 0;
    }

    sdata[0] = (spointer)addr;
    if (sceSifCallRpc(&cd, 9, 0, sdata, 4, rdata, 4, 0, 0) < 0) {
        return 0xFFFFFFFF;
    }

    return rdata[0];
}
#endif
