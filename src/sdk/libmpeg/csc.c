#include "types.h"
#include "eekernel.h"
#include "eeregs.h"
#include "libmpeg.h"

// Partial decoder records
typedef struct {
    /* 0x000 */ unsigned char unk_000[0xD8];
    /* 0x0D8 */ upointer imageBuff;
    /* 0x0DC */ unsigned char unk_0DC[0x858 - 0xDC];
    /* 0x858 */ sceMpeg* mpeg;
} MpegDecoder;

typedef struct {
    unsigned int addr;
    unsigned char unk_04[8];
    int width;
    int height;
} RefImage;

typedef struct {
    // Updated by the DMA channel-3 interrupt
    volatile int count;
    int error;
    int rest;
    unsigned int addr;
    int chunks;
} CscDma;

typedef struct {
    unsigned int qwc;
    unsigned int addr;
} StoreDma;

extern int AddDmacHandler2(int channel, int (*handler)(), int next, void* data);
extern void _sendIpuCommand(MpegDecoder* decoder, unsigned int cmd);
extern int _dispatchMpegCallback(sceMpeg* mp, sceMpegCbData* data);
extern void _Error(MpegDecoder* decoder, char* msg);

static void _doCSC(MpegDecoder* decoder, unsigned int addr, int n);
static int _ch3dmaCSC(int channel, CscDma* data);
static void _doCSC2(MpegDecoder* decoder, unsigned int addr, int n);
static int _ch4dma(int channel, StoreDma* data);

static void _doCSC(MpegDecoder* decoder, unsigned int addr, int n)
{
    sceMpegCbData buf;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif

    while ((int)*IPU_CTRL < 0) {
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
#else
    DIntr();
#endif
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = n << 6;
    *D3_CHCR = 0x100;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#else
    EIntr();
#endif
    _sendIpuCommand(decoder, n | 0x70000000);
    buf.type = sceMpegCbBackground;
    _dispatchMpegCallback(decoder->mpeg, &buf);
    while ((*D3_CHCR >> 8) & 1) {
    }

    while ((int)*IPU_CTRL < 0) {
    }
}

static int _ch3dmaCSC(int channel, CscDma* data)
{
    *D_STAT = 8;
    data->count++;
    if (*D3_QWC != 0 || (*D3_CHCR & 0x100) != 0) {
        data->error = 1;
        return 0;
    }

    if (data->count < data->chunks - 1) {
#if defined(VERSION_US) || defined(VERSION_JP)
        DIntr();
#endif
        *D3_MADR = data->addr;
        *D3_QWC = 0xFFC0;
        *D3_CHCR = 0x100;
#if defined(VERSION_US) || defined(VERSION_JP)
        EIntr();
#endif
        *IPU_CMD = 0x700003FF;
        data->addr = (data->addr + 0xFFC00) & 0x0FFFFFFF;
    }
    else if (data->count == data->chunks - 1) {
        data->rest -= data->count * 1023;
#if defined(VERSION_US) || defined(VERSION_JP)
        DIntr();
#endif
        *D3_MADR = data->addr;
        *D3_QWC = data->rest << 6;
        *D3_CHCR = 0x100;
#if defined(VERSION_US) || defined(VERSION_JP)
        EIntr();
#endif
        *IPU_CMD = data->rest | 0x70000000;
    }

    __asm__ volatile("sync\n\tei" : : : "memory");
    return 0;
}

static void _doCSC2(MpegDecoder* decoder, unsigned int addr, int n)
{
    sceMpegCbData buf;
    CscDma data;
    int id;
    int qwc = 0xFFC0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif

    data.chunks = n / 1023 + 1;
    data.rest = n;
    data.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    data.error = 0;
    data.count = 0;
    while ((int)*IPU_CTRL < 0) {
    }

    id = AddDmacHandler2(3, _ch3dmaCSC, 0, &data);
    *D_STAT = 8;
    EnableDmac(3);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    intr = DIntr();
#else
    DIntr();
#endif
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = qwc;
    *D3_CHCR = 0x100;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    if (intr) {
        EIntr();
    }
#else
    EIntr();
#endif
    *IPU_CMD = 0x700003FF;
    buf.type = sceMpegCbBackground;
    _dispatchMpegCallback(decoder->mpeg, &buf);
    while (data.count < data.chunks) {
    }

    if (data.error) {
        _Error(decoder, "CSC handler error\n");
    }

    while ((int)*IPU_CTRL < 0) {
    }

    DisableDmac(3);
    RemoveDmacHandler(3, id);
}

static int _ch4dma(int channel, StoreDma* data)
{
    *D_STAT = 0x10;
    if (data->qwc == 0) {
        return 1;
    }

    if (data->qwc > 0xFFFF) {
#if defined(VERSION_US) || defined(VERSION_JP)
        DIntr();
#endif
        *D4_MADR = data->addr;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
#if defined(VERSION_US) || defined(VERSION_JP)
        EIntr();
#endif
        data->addr = (data->addr + 0xFFFF0) & 0x0FFFFFFF;
        data->qwc -= 0xFFFF;
    }
    else {
#if defined(VERSION_US) || defined(VERSION_JP)
        DIntr();
#endif
        *D4_MADR = data->addr;
        *D4_QWC = data->qwc;
        *D4_CHCR = 0x101;
#if defined(VERSION_US) || defined(VERSION_JP)
        EIntr();
#endif
        data->qwc = 0;
    }

#if defined(VERSION_KR) || defined(VERSION_PAL)
    __asm__ volatile("sync\n\tei" : : : "memory");
#endif

    return 0;
}

void _csc_storeRefImage(MpegDecoder* decoder, RefImage* image)
{
    sceMpegCbData buf;
    StoreDma data;
    int n;
    unsigned int addr;
    unsigned int qwc;
    int hid;
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int intr;
#endif

    buf.type = sceMpegCbStopDMA;
    n = image->width * image->height;
    _dispatchMpegCallback(decoder->mpeg, &buf);
    if (*IPU_CTRL & 0x4000) {
        *IPU_CTRL = 0x40000000;
    }

    while ((int)*IPU_CTRL < 0) {
    }

    _sendIpuCommand(decoder, 0);
    while ((int)*IPU_CTRL < 0) {
    }

    addr = image->addr & 0x0FFFFFFF;
    qwc = n * 24;
    data.qwc = qwc;
    data.addr = addr;
    if (data.qwc > 0xFFFF) {
        hid = AddDmacHandler2(4, _ch4dma, 0, &data);
        *D_STAT = 0x10;
        EnableDmac(4);
#if defined(VERSION_KR) || defined(VERSION_PAL)
        intr = DIntr();
#else
        DIntr();
#endif
        *D4_MADR = data.addr;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (intr) {
            EIntr();
        }
#else
        EIntr();
#endif
        data.addr = (data.addr + 0xFFFF0) & 0x0FFFFFFF;
        data.qwc -= 0xFFFF;
        if (n < 1024) {
            _doCSC(decoder, decoder->imageBuff, n);
        }
        else {
            _doCSC2(decoder, decoder->imageBuff, n);
        }

        DisableDmac(4);
        RemoveDmacHandler(4, hid);
    }
    else {
#if defined(VERSION_KR) || defined(VERSION_PAL)
        intr = DIntr();
#else
        DIntr();
#endif
        *D4_MADR = image->addr & 0x0FFFFFFF;
        *D4_QWC = data.qwc;
        *D4_CHCR = 0x101;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        if (intr) {
            EIntr();
        }
#else
        EIntr();
#endif
        data.qwc = 0;
        if (n < 1024) {
            _doCSC(decoder, decoder->imageBuff, n);
        }
        else {
            _doCSC2(decoder, decoder->imageBuff, n);
        }
    }

    buf.type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(decoder->mpeg, &buf);
}
