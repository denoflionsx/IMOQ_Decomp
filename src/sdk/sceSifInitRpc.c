#include "eekernel.h"
#include "sifrpc.h"

typedef struct {
    unsigned int psize : 8;
    unsigned int dsize : 24;
    unsigned int dest;
    int cid;
    unsigned int opt;
} SifCmdHeader;
typedef struct {
    SifCmdHeader header;
    int recId;
    void* pktAddr;
    unsigned int rpcId;
} SifRpcPktHeader;
typedef struct {
    SifRpcPktHeader rpch;
    char body[36];
} SifRpcPkt;
typedef struct {
    SifRpcPktHeader rpch;
    sceSifClientData* client;
    unsigned int sid;
} SifRpcBindPkt;
typedef struct {
    SifRpcPktHeader rpch;
    sceSifReceiveData* receive;
    void* src;
    void* dest;
    int size;
} SifRpcOtherDataPkt;
typedef struct {
    SifRpcPktHeader rpch;
    sceSifClientData* client;
    unsigned int cid;
    sceSifServeData* server;
    void* buff;
    void* cbuff;
} SifRpcRendPkt;
typedef struct {
    SifRpcPktHeader rpch;
    sceSifClientData* client;
    unsigned int fno;
    int size;
    void* receive;
    int rsize;
    int rmode;
    sceSifServeData* server;
} SifRpcCallPkt;

// A source address, bind ID, or reply command occupies the same wire word, depending on the command.
typedef struct {
    SifCmdHeader header;
    int recId;
    unsigned int pktAddr;
    unsigned int rpcId;
    unsigned int receiver;
    union {
        struct {
            unsigned int src;
            unsigned int dest;
            int size;
        } data;
        unsigned int cid;
        unsigned int sid;
        struct {
            unsigned int fno;
            int size;
            unsigned int receive;
            int rsize;
            int rmode;
            unsigned int server;
        } call;
        struct {
            unsigned int cid;
            unsigned int server;
            unsigned int buff;
            unsigned int cbuff;
        } reply;
    } payload;
} SifRpcTransferWire;
typedef struct {
    int pid;
    void* pkt_table;
    int pkt_table_len;
    int unused1;
    int unused2;
    unsigned char* rdata_table;
    int rdata_table_len;
    unsigned char* client_table;
    int client_table_len;
    int rdata_table_idx;
    sceSifQueueData* active_queue;
} SifRpcData;
typedef void (*SifCmdHandler)(void*, void*);

static int _sceSifInitCheck __attribute__((aligned(8), section(".data"))) = 0;
// Command and reply slots are cache-line aligned for SIF DMA.
static SifRpcPkt _packet_buffer[32] __attribute__((section(".bss"), aligned(64)));
static unsigned char _free_buffer[2048] __attribute__((section(".bss"), aligned(64)));
static unsigned char _free_buffer2[2048] __attribute__((section(".bss"), aligned(64)));
static SifRpcData _data_table __attribute__((section(".bss")));

void sceSifInitCmd(void);
void sceSifExitCmd(void);
void sceSifAddCmdHandler(int, SifCmdHandler, void*);
unsigned int sceSifSendCmd(int, void*, int, void*, void*, int);
unsigned int isceSifSendCmd(int, void*, int, void*, void*, int);
unsigned int sceSifGetReg(unsigned int);
int sceSifSetReg(unsigned int, unsigned int);
unsigned int sceSifGetSreg(int);
void sceSifWriteBackDCache(void*, int);
int iSignalSema(int);
int iWakeupThread(int);
void sceSifExitRpc(void);
static void* _sceRpcGetPacket(SifRpcData*);
static void _sceRpcFreePacket(void*);
static void* _sceRpcGetFPacket(SifRpcData*);
static void* _sceRpcGetFPacket2(SifRpcData*, int);
static void _request_end(void*, void*);
static void _request_rdata(void*, void*);
int sceSifGetOtherData(sceSifReceiveData*, void*, void*, int, unsigned int);
static sceSifServeData* _search_svdata(unsigned int, SifRpcData*);
static void _request_bind(void*, void*);
static void _request_call(void*, void*);
void sceSifSetRpcQueue(sceSifQueueData*, int);
void sceSifRegisterRpc(sceSifServeData*, unsigned int, sceSifRpcFunc, void*, sceSifRpcFunc, void*, sceSifQueueData*);
sceSifServeData* sceSifRemoveRpc(sceSifServeData*, sceSifQueueData*);
sceSifQueueData* sceSifRemoveRpcQueue(sceSifQueueData*);
sceSifServeData* sceSifGetNextRequest(sceSifQueueData*);
void sceSifExecRequest(sceSifServeData*);
void sceSifRpcLoop(sceSifQueueData*);

void sceSifInitRpc(unsigned int mode)
{
    SifCmdHeader* hdr;

    DIntr();
    if (_sceSifInitCheck != 0) {
        EIntr();
        return;
    }
    _sceSifInitCheck = 1;
    EIntr();
    sceSifInitCmd();
    DIntr();
    _data_table.pkt_table = (void*)((unsigned int)_packet_buffer | 0x20000000);
    _data_table.pkt_table_len = 32;
    _data_table.unused1 = 0;
    _data_table.unused2 = 0;
    _data_table.rdata_table = (unsigned char*)((unsigned int)_free_buffer | 0x20000000);
    _data_table.rdata_table_len = 32;
    _data_table.client_table = (unsigned char*)((unsigned int)_free_buffer2 | 0x20000000);
    _data_table.client_table_len = 32;
    _data_table.rdata_table_idx = 0;
    _data_table.pid = 1;
    sceSifAddCmdHandler(0x80000008, _request_end, &_data_table);
    sceSifAddCmdHandler(0x80000009, _request_bind, &_data_table);
    sceSifAddCmdHandler(0x8000000A, _request_call, &_data_table);
    sceSifAddCmdHandler(0x8000000C, _request_rdata, &_data_table);
    EIntr();
    if (sceSifGetReg(0x80000002) != 0) {
        return;
    }
    hdr = &_packet_buffer[1].rpch.header;
    hdr->opt = 1;
    sceSifSendCmd(0x80000002, hdr, 0x10, 0, 0, 0);
    while (sceSifGetSreg(0) == 0) {
    }
    sceSifSetReg(0x80000002, 1);
}

void sceSifExitRpc(void)
{
    sceSifExitCmd();
    _sceSifInitCheck = 0;
}

static void* _sceRpcGetPacket(SifRpcData* rd)
{
    SifRpcPkt* p;
    int i;
    int sid;

    DIntr();
    p = rd->pkt_table;
    for (i = 0; i < rd->pkt_table_len; i++) {
        if ((p->rpch.recId & 1) == 0) {
            p->rpch.recId = (i << 16) | 5;
            ++rd->pid;
            if (rd->pid == 1) {
                ++rd->pid;
                sid = 1;
            }
            else {
                sid = rd->pid;
            }
            p->rpch.pktAddr = p;
            p->rpch.rpcId = sid;
            EIntr();
            return p;
        }
        p++;
    }
    EIntr();
    return 0;
}

static void _sceRpcFreePacket(void* pkt)
{
    SifRpcPkt* p = pkt;
    p->rpch.rpcId = 0;
    p->rpch.recId &= 0xFFFFFFFE;
}

static void* _sceRpcGetFPacket(SifRpcData* rd)
{
    int rem = rd->rdata_table_idx % rd->rdata_table_len;
    void* ret = rd->rdata_table + rem * 64;
    rd->rdata_table_idx = rem + 1;
    return ret;
}

static void* _sceRpcGetFPacket2(SifRpcData* rd, int rid)
{
    if (rid < 0) {
        goto err;
    }
    if (rid < rd->client_table_len) {
        goto elem;
    }
err:
    return _sceRpcGetFPacket(rd);
elem:
    return rd->client_table + rid * 64;
}

static void _request_end(void* packet, void* data)
{
    SifRpcTransferWire* rend = packet;
    sceSifClientData* c;
    sceSifEndFunc fn;
    sceSifRpcData* rpc;

    switch (rend->payload.cid) {
    case 0x8000000A:
        c = (sceSifClientData*)rend->receiver;
        fn = c->func;
        if (fn != 0) {
            fn(c->para);
        }
        break;
    case 0x80000009:
        c = (sceSifClientData*)rend->receiver;
        c->serve = (sceSifServeData*)rend->payload.reply.server;
        c->buff = (void*)rend->payload.reply.buff;
        c->cbuff = (void*)rend->payload.reply.cbuff;
        break;

    case 0x8000000C:
        break;
    }
    rpc = (sceSifRpcData*)rend->receiver;
    if (rpc->tid >= 0) {
        iSignalSema(rpc->tid);
    }
    _sceRpcFreePacket(rpc->paddr);
    rpc->paddr = 0;
}

static void _request_rdata(void* packet, void* context)
{
    SifRpcTransferWire* req = packet;
    SifRpcTransferWire* reply = _sceRpcGetFPacket(context);
    unsigned int address = req->pktAddr;
    unsigned int receiver = req->receiver;

    reply->pktAddr = address;
    reply->receiver = receiver;
    reply->payload.cid = 0x8000000C;
    isceSifSendCmd(0x80000008, reply, 64, (void*)req->payload.data.src, (void*)req->payload.data.dest, req->payload.data.size);
}

int sceSifGetOtherData(sceSifReceiveData* rd, void* src, void* dest, int size, unsigned int mode)
{
    SifRpcOtherDataPkt* pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    rd->rpcd.paddr = pkt;
    rd->rpcd.pid = pid;
    pkt->src = src;
    pkt->dest = dest;
    pkt->size = size;
    pkt->rpch.pktAddr = pkt;
    pkt->receive = rd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        rd->rpcd.tid = CreateSema(&buf);
        if (rd->rpcd.tid < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(rd->rpcd.tid);
            return -2;
        }
        WaitSema(rd->rpcd.tid);
        DeleteSema(rd->rpcd.tid);
        return 0;
    }
    rd->rpcd.tid = -1;
    if (sceSifSendCmd(0x8000000C, pkt, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

static sceSifServeData* _search_svdata(unsigned int sid, SifRpcData* rd)
{
    sceSifQueueData* q;
    sceSifServeData* s;
    for (q = rd->active_queue; q != 0; q = q->next) {
        for (s = q->link; s != 0; s = s->link) {
            if (s->command == sid) {
                return s;
            }
        }
    }
    return 0;
}

static void _request_bind(void* packet, void* context)
{
    SifRpcTransferWire* req = packet;
    SifRpcData* data = context;
    SifRpcTransferWire* reply = _sceRpcGetFPacket(data);
    unsigned int address = req->pktAddr;
    unsigned int receiver = req->receiver;
    sceSifServeData* server;

    reply->receiver = receiver;
    reply->pktAddr = address;
    reply->payload.reply.cid = 0x80000009;
    server = _search_svdata(req->payload.sid, data);
    if (server == 0) {
        reply->payload.reply.server = 0;
        reply->payload.reply.buff = 0;
        reply->payload.reply.cbuff = 0;
    }
    else {
        reply->payload.reply.server = (unsigned int)server;
        reply->payload.reply.buff = (unsigned int)server->buff;
        reply->payload.reply.cbuff = (unsigned int)server->cbuff;
    }
    isceSifSendCmd(0x80000008, reply, 64, 0, 0, 0);
}

int sceSifBindRpc(sceSifClientData* cd, unsigned int sid, unsigned int mode)
{
    SifRpcBindPkt* pkt;
    struct SemaParam buf;
    int pid;

    cd->command = 0;
    cd->serve = 0;
    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = pkt->rpch.rpcId;
    cd->rpcd.paddr = pkt;
    cd->rpcd.pid = pid;
    pkt->sid = sid;
    pkt->rpch.pktAddr = pkt;
    pkt->client = cd;
    if ((mode & 1) == 0) {
        buf.maxCount = 1;
        buf.initCount = 0;
        cd->rpcd.tid = CreateSema(&buf);
        if (cd->rpcd.tid < 0) {
            _sceRpcFreePacket(pkt);
            return -3;
        }
        if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
            _sceRpcFreePacket(pkt);
            DeleteSema(cd->rpcd.tid);
            return -2;
        }
        WaitSema(cd->rpcd.tid);
        DeleteSema(cd->rpcd.tid);
        return 0;
    }
    cd->rpcd.tid = -1;
    if (sceSifSendCmd(0x80000009, pkt, 0x40, 0, 0, 0) == 0) {
        _sceRpcFreePacket(pkt);
        return -2;
    }
    return 0;
}

static void _request_call(void* packet, void* data)
{
    SifRpcTransferWire* req = packet;
    sceSifServeData* sd = (sceSifServeData*)req->payload.call.server;
    sceSifQueueData* q = sd->base;

    if (!q->start) {
        q->start = sd;
    }
    else {
        q->end->next = sd;
    }
    q->end = sd;
    // FAKEMATCH: retain the queue-tail store before the request reads.
    __asm__ volatile("" : : : "memory");
    {
        unsigned int address = req->pktAddr;
        unsigned int receiver = req->receiver;

        sd->paddr = (void*)address;
        sd->client = (sceSifClientData*)receiver;
    }
    sd->fno = req->payload.call.fno;
    sd->size = req->payload.call.size;
    sd->receive = (void*)req->payload.call.receive;
    sd->rsize = req->payload.call.rsize;
    sd->rmode = req->payload.call.rmode;
    sd->rid = req->recId;
    if (q->key < 0) {
        return;
    }
    if (q->active != 0) {
        return;
    }
    iWakeupThread(q->key);
}

int sceSifCallRpc(
    sceSifClientData* cd,
    unsigned int rpc_number,
    unsigned int mode,
    void* sendbuf,
    int ssize,
    void* recvbuf,
    int rsize,
    sceSifEndFunc end_func,
    void* end_param
)
{
    // FAKEMATCH: volatile views retain the slot-ID read and client publication order.
    volatile sceSifClientData* vcd = cd;
    SifRpcTransferWire* pkt;
    struct SemaParam buf;
    int pid;

    pkt = _sceRpcGetPacket(&_data_table);
    if (pkt == 0) {
        return -1;
    }
    pid = ((volatile SifRpcTransferWire*)pkt)->rpcId;
    vcd->para = end_param;
    vcd->rpcd.paddr = pkt;
    vcd->rpcd.pid = pid;
    vcd->func = end_func;
    pkt->payload.call.fno = rpc_number;
    pkt->payload.call.size = ssize;
    pkt->payload.call.receive = (unsigned int)recvbuf;
    pkt->payload.call.rsize = rsize;
    pkt->pktAddr = (unsigned int)pkt;
    pkt->receiver = (unsigned int)cd;
    pkt->payload.call.server = (unsigned int)cd->serve;
    // A shared send/receive buffer needs the larger cache writeback range.
    if ((mode & 2) == 0) {
        if (sendbuf == recvbuf) {
            sceSifWriteBackDCache(sendbuf, (ssize < rsize) ? rsize : ssize);
        }
        else {
            if (ssize > 0) {
                sceSifWriteBackDCache(sendbuf, ssize);
            }
            if (rsize > 0) {
                sceSifWriteBackDCache(recvbuf, rsize);
            }
        }
    }
    if (mode & 1) {
        if (end_func == 0) {
            pkt->payload.call.rmode = 0;
        }
        else {
            pkt->payload.call.rmode = 1;
        }
        cd->rpcd.tid = -1;
        if (sceSifSendCmd(0x8000000A, pkt, 0x40, sendbuf, (void*)cd->buff, ssize) != 0) {
            return 0;
        }
        _sceRpcFreePacket(pkt);
        return -2;
    }
    buf.maxCount = 1;
    buf.initCount = 0;
    cd->rpcd.tid = CreateSema(&buf);
    if (cd->rpcd.tid < 0) {
        _sceRpcFreePacket(pkt);
        return -3;
    }
    pkt->payload.call.rmode = 1;
    if (sceSifSendCmd(0x8000000A, pkt, 0x40, sendbuf, (void*)cd->buff, ssize) == 0) {
        DeleteSema(cd->rpcd.tid);
        _sceRpcFreePacket(pkt);
        return -2;
    }
    WaitSema(cd->rpcd.tid);
    DeleteSema(cd->rpcd.tid);
    return 0;
}

int sceSifCheckStatRpc(sceSifRpcData* cd)
{
    SifRpcPkt* p = cd->paddr;
    if (p == 0) {
        goto ret0;
    }
    if (cd->pid != p->rpch.rpcId) {
        goto ret0;
    }
    if (p->rpch.recId & 1) {
        goto ret1;
    }
ret0:
    return 0;
ret1:
    return 1;
}

void sceSifSetRpcQueue(sceSifQueueData* qd, int key)
{
    sceSifQueueData* q;

    DIntr();
    qd->key = key;
    qd->active = 0;
    qd->link = 0;
    qd->start = 0;
    qd->end = 0;
    qd->next = 0;
    if (_data_table.active_queue == 0) {
        _data_table.active_queue = qd;
    }
    else {
        for (q = _data_table.active_queue; q->next != 0; q = q->next) {
        }
        q->next = qd;
    }
    EIntr();
}

void sceSifRegisterRpc(sceSifServeData* sd, unsigned int sid, sceSifRpcFunc func, void* buff, sceSifRpcFunc cfunc, void* cbuff, sceSifQueueData* qd)
{
    sceSifServeData* head;
    sceSifServeData* q;

    DIntr();
    sd->next = 0;
    sd->link = 0;
    // FAKEMATCH: these barriers retain the link clears, command store, and queue-head read order.
    __asm__ volatile("" : : : "memory");
    sd->command = sid;
    __asm__ volatile("" : : : "memory");
    head = qd->link;
    sd->func = func;
    sd->buff = buff;
    sd->cfunc = cfunc;
    sd->cbuff = cbuff;
    sd->base = qd;
    if (head == 0) {
        qd->link = sd;
    }
    else {
        for (q = head; q->link != 0; q = q->link) {
        }
        q->link = sd;
    }
    EIntr();
}

sceSifServeData* sceSifRemoveRpc(sceSifServeData* sd, sceSifQueueData* qd)
{
    sceSifServeData* q;
    DIntr();
    q = qd->link;
    if (q == sd) {
        qd->link = sd->link;
    }
    else {
        while (q != 0) {
            if (q->link == sd) {
                q->link = sd->link;
                break;
            }
            q = q->link;
        }
    }
    EIntr();
    return q;
}

sceSifQueueData* sceSifRemoveRpcQueue(sceSifQueueData* qd)
{
    sceSifQueueData* q;
    DIntr();
    q = _data_table.active_queue;
    if (q == qd) {
        _data_table.active_queue = qd->next;
    }
    else {
        while (q != 0) {
            if (q->next == qd) {
                q->next = qd->next;
                break;
            }
            q = q->next;
        }
    }
    EIntr();
    return q;
}

sceSifServeData* sceSifGetNextRequest(sceSifQueueData* qd)
{
    sceSifServeData* p;
    sceSifServeData* v;
    DIntr();
    p = qd->start;
    if (p == 0) {
        qd->active = 0;
        goto after;
    }
    v = p->next;
    qd->active = 1;
    qd->start = v;
after:
    EIntr();
    return p;
}

void sceSifExecRequest(sceSifServeData* sd)
{
    int size = 0;
    void* rec;
    SifRpcRendPkt* pkt;
    int i;
    sceSifDmaData dmat[2];
    int j;
    int r;

    rec = sd->func(sd->fno, sd->buff, sd->size);
    if (rec != 0) {
        size = sd->rsize;
    }
    if (sd->size > 0) {
        sceSifWriteBackDCache(sd->buff, sd->size);
    }
    if (size > 0) {
        sceSifWriteBackDCache(rec, size);
    }
    DIntr();
    if (sd->rid & 4) {
        pkt = _sceRpcGetFPacket2(&_data_table, sd->rid >> 16);
    }
    else {
        pkt = _sceRpcGetFPacket(&_data_table);
    }
    EIntr();
    pkt->cid = 0x8000000A;
    pkt->client = sd->client;
    if (sd->rmode != 0) {
        while (sceSifSendCmd(0x80000008, pkt, 0x40, rec, sd->receive, size) == 0) {
        }
        return;
    }
    pkt->rpch.rpcId = 0;
    i = 0;
    pkt->rpch.recId = 0;
    if (size > 0) {
        dmat[0].data = (unsigned int)rec;
        dmat[0].addr = (unsigned int)sd->receive;
        dmat[0].size = size;
        dmat[0].mode = 0;
        i = 1;
    }
    dmat[i].data = (unsigned int)pkt;
    dmat[i].addr = (unsigned int)sd->paddr;
    dmat[i].size = 0x40;
    dmat[i].mode = 0;
    i++;
    do {
        r = sceSifSetDma(dmat, i);
        if (r != 0) {
            break;
        }
        for (j = 0x100000; j != -1; j--) {
        }
    } while (r == 0);
}

void sceSifRpcLoop(sceSifQueueData* qd)
{
    sceSifServeData* item;
    for (;;) {
        while ((item = sceSifGetNextRequest(qd)) != 0) {
            sceSifExecRequest(item);
        }
        SleepThread();
    }
}
