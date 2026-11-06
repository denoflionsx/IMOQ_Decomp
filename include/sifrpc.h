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

typedef struct _sif_rpc_data {
    void* paddr;
    unsigned int pid;
    int tid;
    unsigned int mode;
} sceSifRpcData;

typedef void (*sceSifEndFunc)(void*);

typedef struct _sif_client_data {
    struct _sif_rpc_data rpcd;
    unsigned int command;
    void* buff;
    void* cbuff;
    sceSifEndFunc func;
    void* para;
    struct _sif_serve_data* serve;
} sceSifClientData;

int sceSifBindRpc(sceSifClientData* cd, unsigned int request, unsigned int mode);
int sceSifCallRpc(sceSifClientData* cd, unsigned int fno, unsigned int mode, void* send, int ssize, void* receive,
                  int rsize, sceSifEndFunc end_func, void* end_para);
int sceSifCheckStatRpc(sceSifRpcData* cd);
int sceSifDmaStat(unsigned int id);
#ifdef __cplusplus
}
#endif

#endif
