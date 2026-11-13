#line 2 "include/sifrpc.h"
#ifndef SIFRPC_H
#define SIFRPC_H

#include "types.h"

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
    upointer data;
    upointer addr;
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

typedef struct _sif_receive_data {
    sceSifRpcData rpcd;
    void* src;
    void* dest;
    int size;
} sceSifReceiveData;
typedef void* (*sceSifRpcFunc)(unsigned int, void*, int);
typedef struct _sif_serve_data {
    unsigned int command;
    sceSifRpcFunc func;
    void* buff;
    int size;
    sceSifRpcFunc cfunc;
    void* cbuff;
    int csize;
    sceSifClientData* client;
    void* paddr;
    unsigned int fno;
    void* receive;
    int rsize;
    int rmode;
    unsigned int rid;
    struct _sif_serve_data* link;
    struct _sif_serve_data* next;
    struct _sif_queue_data* base;
} sceSifServeData;
typedef struct _sif_queue_data {
    int key;
    int active;
    sceSifServeData* link;
    sceSifServeData* start;
    sceSifServeData* end;
    struct _sif_queue_data* next;
} sceSifQueueData;

int sceSifBindRpc(sceSifClientData* cd, unsigned int request, unsigned int mode);
int sceSifCallRpc(sceSifClientData* cd, unsigned int fno, unsigned int mode, void* send, int ssize, void* receive, int rsize, sceSifEndFunc end_func, void* end_para);
int sceSifCheckStatRpc(sceSifRpcData* cd);
int sceSifDmaStat(unsigned int id);
void sceSifExitRpc(void);
int sceSifGetOtherData(sceSifReceiveData*, void*, void*, int, unsigned int);
void sceSifSetRpcQueue(sceSifQueueData*, int);
void sceSifRegisterRpc(sceSifServeData*, unsigned int, sceSifRpcFunc, void*, sceSifRpcFunc, void*, sceSifQueueData*);
sceSifServeData* sceSifRemoveRpc(sceSifServeData*, sceSifQueueData*);
sceSifQueueData* sceSifRemoveRpcQueue(sceSifQueueData*);
sceSifServeData* sceSifGetNextRequest(sceSifQueueData*);
void sceSifExecRequest(sceSifServeData*);
void sceSifRpcLoop(sceSifQueueData*);
#ifdef __cplusplus
}
#endif

#endif
