#include "eekernel.h"
#include "deci2.h"

typedef struct {
    /* 0x00 */ int size;
    // The DECI2 handler produces bytes while sceTtyRead polls this count.
    /* 0x04 */ volatile int count;
    /* 0x08 */ unsigned char* rp;
    /* 0x0C */ unsigned char* wp;
    /* 0x10 */ unsigned char buf[256];
} Queue; /* size 0x110 */

typedef struct {
    /* 0x00 */ unsigned short len;
    /* 0x02 */ unsigned short reserved;
    /* 0x04 */ unsigned short protocol;
    /* 0x06 */ char source;
    /* 0x07 */ char dest;
    /* 0x08 */ int id;
} TtyHdr; /* size 0xC */

typedef struct {
    /* 0x00 */ TtyHdr hdr;
    /* 0x0C */ unsigned char data[256];
} TtyPacket; /* size 0x10C */

// The first four words are shared with the interrupt-level DECI2 handler.
typedef struct {
    /* 0x00 */ volatile int socket;
    /* 0x04 */ volatile int wlen;
    /* 0x08 */ volatile int rlen;
    /* 0x0C */ volatile int writing;
    /* 0x10 */ unsigned char* wbuf;
    /* 0x14 */ unsigned char* rbuf;
    /* 0x18 */ Queue* queue;
} TtyInfo; /* size 0x1C */

#define UNCACHED(ptr) ((void*)((unsigned int)(ptr) | 0x20000000))

static TtyInfo tinfo __attribute__((section(".bss")));
static unsigned char wbuf[320] __attribute__((section(".bss"), aligned(64)));
static unsigned char rbuf[320] __attribute__((section(".bss"), aligned(64)));

int kprintf(const char* format, ...);

static Queue* QueueInit(int size)
{
    static Queue q __attribute__((section(".bss")));

    q.size = size;
    q.count = 0;
    q.rp = q.wp = q.buf;
    return &q;
}

static void QueuePeekWriteDone(Queue* q)
{
    q->count++;
    q->wp++;
    if (q->wp == q->buf + q->size) {
        q->wp = q->buf;
    }
}

static void QueuePeekReadDone(Queue* q)
{
    q->count--;
    q->rp++;
    if (q->rp == q->buf + q->size) {
        q->rp = q->buf;
    }
}

static void sceTtyHandler(int event, int param, void* opt)
{
    TtyInfo* ti = (TtyInfo*)opt;
    TtyHdr* hdr;
    int count;
    int sent;

    switch (event) {
    case 1:
    case 2:
        if (param != 0) {
            if (ti->rlen + param > sizeof(rbuf)) {
                kprintf("TTY: packet size larger than expect\n");
            }
            count = sceDeci2ExRecv(ti->socket, ti->rbuf + ti->rlen, param);
            if (count < 0) {
                kprintf("TTY: receive error");
            }
            ti->rlen += count;
        }
        else {
            hdr = (TtyHdr*)ti->rbuf;
            for (count = sizeof(TtyHdr); count < hdr->len; count++) {
                *ti->queue->wp = ti->rbuf[count];
                QueuePeekWriteDone(ti->queue);
            }
            ti->rlen = 0;
        }
        return;
    case 3:
        sent = sceDeci2ExSend(ti->socket, ti->wbuf, ti->wlen);
        if (sent < 0) {
            kprintf("TTY: send err %d\n", sent);
            break;
        }
        ti->wbuf += sent;
        ti->wlen -= sent;
        return;
    case 4:
        if (ti->wlen != 0) {
            kprintf("TTY: err ti->wlen=%08x\n", ti->wlen);
        }
        break;
    default:
        return;
    }
    ti->writing = 0;
}

int sceTtyWrite(const char* buf, int len)
{
    TtyPacket* packet;
    unsigned char* out;
    int count = 0;
    int written = 0;

    if (tinfo.writing) {
        return -1;
    }
    DIntr();
    tinfo.writing = 1;
    packet = UNCACHED(wbuf);
    tinfo.wbuf = (unsigned char*)packet;
    // Count source bytes separately from CR bytes inserted before LF.
    out = packet->data;
    while (len-- != 0) {
        if (*buf == '\n') {
            *out++ = '\r';
            if (++count >= 256) {
                break;
            }
        }
        *out++ = *buf++;
        count++;
        written++;
        if (count >= 256) {
            break;
        }
    }
    tinfo.wlen = count + sizeof(TtyHdr);
    packet->hdr.len = tinfo.wlen;
    if (sceDeci2ReqSend(tinfo.socket, packet->hdr.dest) < 0) {
        tinfo.writing = 0;
        EIntr();
        return -1;
    }
    while (tinfo.writing) {
        sceDeci2Poll(tinfo.socket);
    }
    EIntr();
    return written;
}

int sceTtyRead(char* buf, int len)
{
    int i;

    for (i = 0; i < len; i++) {
        while (tinfo.queue->count == 0) {
        }
        buf[i] = *tinfo.queue->rp;
        QueuePeekReadDone(tinfo.queue);
        if (buf[i] == '\n' || buf[i] == '\r') {
            return i + 1;
        }
    }
    return i;
}

int sceTtyInit(void)
{
    TtyHdr* hdr;

    FlushCache(0);
    tinfo.socket = sceDeci2Open(0x210, &tinfo, sceTtyHandler);
    if (tinfo.socket < 0) {
        return 0;
    }
    tinfo.writing = 0;
    tinfo.wlen = 0;
    tinfo.rlen = 0;
    // DECI2 transfers use uncached aliases of the aligned packet buffers.
    tinfo.rbuf = UNCACHED(rbuf);
    hdr = UNCACHED(wbuf);
    tinfo.wbuf = (unsigned char*)hdr;
    hdr->protocol = 0x210;
    hdr->source = 'E';
    hdr->dest = 'H';
    hdr->reserved = 0;
    hdr->id = 0;
    tinfo.queue = QueueInit(256);
    return 1;
}
