#include "eekernel.h"
#include "libmpeg.h"

// Partial decoder and reference-image records.
typedef struct {
    /* 0x000 */ unsigned char unk_000[0xD8];
    /* 0x0D8 */ unsigned int imageBuff;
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
    // Updated by the channel-3 interrupt while the conversion waits.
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

#define IPU_CMD ((volatile unsigned int*)0x10002000)
#define IPU_CTRL ((volatile int*)0x10002010)
#define D3_CHCR ((volatile unsigned int*)0x1000B000)
#define D3_MADR ((volatile unsigned int*)0x1000B010)
#define D3_QWC ((volatile unsigned int*)0x1000B020)
#define D4_CHCR ((volatile unsigned int*)0x1000B400)
#define D4_MADR ((volatile unsigned int*)0x1000B410)
#define D4_QWC ((volatile unsigned int*)0x1000B420)
#define D_STAT ((volatile unsigned int*)0x1000E010)

extern int AddDmacHandler2(int channel, int (*handler)(), int next, void* data);
extern void _sendIpuCommand(MpegDecoder* decoder, unsigned int cmd);
extern void _dispatchMpegCallback(sceMpeg* mp, sceMpegCbData* data);
extern void _Error(MpegDecoder* decoder, char* msg);

static void _doCSC(MpegDecoder* decoder, unsigned int addr, int n);
static int _ch3dmaCSC(int channel, CscDma* data);
static void _doCSC2(MpegDecoder* decoder, unsigned int addr, int n);
static int _ch4dma(int channel, StoreDma* data);

static void _doCSC(MpegDecoder* decoder, unsigned int addr, int n)
{
    sceMpegCbData buf[8];

    while (*IPU_CTRL < 0) {
    }
    DIntr();
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = n << 6;
    *D3_CHCR = 0x100;
    EIntr();
    _sendIpuCommand(decoder, n | 0x70000000);
    buf[0].type = sceMpegCbBackground;
    _dispatchMpegCallback(decoder->mpeg, buf);
    while ((*D3_CHCR >> 8) & 1) {
    }
    while (*IPU_CTRL < 0) {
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
        DIntr();
        *D3_MADR = data->addr;
        *D3_QWC = 0xFFC0;
        *D3_CHCR = 0x100;
        EIntr();
        *IPU_CMD = 0x700003FF;
        data->addr = (data->addr + 0xFFC00) & 0x0FFFFFFF;
    }
    else if (data->count == data->chunks - 1) {
        data->rest -= data->count * 1023;
        DIntr();
        *D3_MADR = data->addr;
        *D3_QWC = data->rest << 6;
        *D3_CHCR = 0x100;
        EIntr();
        *IPU_CMD = data->rest | 0x70000000;
    }
    __asm__ volatile("sync\n\tei" : : : "memory");
    return 0;
}

static void _doCSC2(MpegDecoder* decoder, unsigned int addr, int n)
{
    sceMpegCbData buf[8];
    CscDma data;
    int id;
    int qwc = 0xFFC0;

    data.chunks = n / 1023 + 1;
    data.rest = n;
    data.addr = (addr + 0xFFC00) & 0x0FFFFFFF;
    data.error = 0;
    data.count = 0;
    while (*IPU_CTRL < 0) {
    }
    id = AddDmacHandler2(3, _ch3dmaCSC, 0, &data);
    *D_STAT = 8;
    EnableDmac(3);
    DIntr();
    *D3_MADR = addr & 0x0FFFFFFF;
    *D3_QWC = qwc;
    *D3_CHCR = 0x100;
    EIntr();
    *IPU_CMD = 0x700003FF;
    buf[0].type = sceMpegCbBackground;
    _dispatchMpegCallback(decoder->mpeg, buf);
    while (data.count < data.chunks) {
    }
    if (data.error) {
        _Error(decoder, "CSC handler error\n");
    }
    while (*IPU_CTRL < 0) {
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
        DIntr();
        *D4_MADR = data->addr;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
        EIntr();
        data->addr = (data->addr + 0xFFFF0) & 0x0FFFFFFF;
        data->qwc -= 0xFFFF;
    }
    else {
        DIntr();
        *D4_MADR = data->addr;
        *D4_QWC = data->qwc;
        *D4_CHCR = 0x101;
        EIntr();
        data->qwc = 0;
    }
    return 0;
}

void _csc_storeRefImage(MpegDecoder* decoder, RefImage* image)
{
    sceMpegCbData buf[8];
    StoreDma data;
    int n;
    unsigned int addr;
    unsigned int qwc;
    int hid;

    buf[0].type = sceMpegCbStopDMA;
    n = image->width * image->height;
    _dispatchMpegCallback(decoder->mpeg, buf);
    if (*IPU_CTRL & 0x4000) {
        *IPU_CTRL = 0x40000000;
    }
    while (*IPU_CTRL < 0) {
    }
    _sendIpuCommand(decoder, 0);
    while (*IPU_CTRL < 0) {
    }
    addr = image->addr & 0x0FFFFFFF;
    qwc = n * 24;
    data.qwc = qwc;
    data.addr = addr;
    if (data.qwc > 0xFFFF) {
        hid = AddDmacHandler2(4, _ch4dma, 0, &data);
        *D_STAT = 0x10;
        EnableDmac(4);
        DIntr();
        *D4_MADR = data.addr;
        *D4_QWC = 0xFFFF;
        *D4_CHCR = 0x101;
        EIntr();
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
        DIntr();
        *D4_MADR = image->addr & 0x0FFFFFFF;
        *D4_QWC = data.qwc;
        *D4_CHCR = 0x101;
        EIntr();
        data.qwc = 0;
        if (n < 1024) {
            _doCSC(decoder, decoder->imageBuff, n);
        }
        else {
            _doCSC2(decoder, decoder->imageBuff, n);
        }
    }
    buf[0].type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(decoder->mpeg, buf);
}
