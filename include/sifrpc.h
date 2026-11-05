/* SIF RPC and IOP control from the PS2 SDK's sifrpc.h and sifdev.h (only what
   the game uses so far). */
#ifndef SIFRPC_H
#define SIFRPC_H

#ifdef __cplusplus
extern "C" {
#endif

void sceSifInitRpc(unsigned int mode);
int sceSifRebootIop(const char* img);
int sceSifSyncIop(void);
int sceSifInitIopHeap(void);
void* sceSifAllocIopHeap(unsigned int size);
int sceSifLoadModule(const char* filename, int args, const char* argp);
int sceFsReset(void);

int sceSifFreeIopHeap(void* addr);

typedef struct {
    unsigned int data;
    unsigned int addr;
    unsigned int size;
    unsigned int mode;
} sceSifDmaData;

unsigned int sceSifSetDma(sceSifDmaData* sdd, int len);
int sceSifDmaStat(unsigned int id);
#ifdef __cplusplus
}
#endif

#endif
