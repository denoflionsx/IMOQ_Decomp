#include "eekernel.h"
#include "libmpeg.h"
#include "stdio.h"

// Partial decoder records; unidentified members retain their offsets.

typedef struct {
    unsigned int base, size, cur, dynamic;
} MpegHeap;

typedef struct {
    unsigned int addr;
    int width, height;
    int mbWidth, mbHeight;
    unsigned char unk_14[0x68 - 0x14];
} RefImage;

typedef struct {
    unsigned int refBuf, ipuBuf;
    unsigned char unk_08[0x140 - 8];
} MbCont;

typedef struct {
    unsigned char unk_000[0xC];
    sceMpegCallback errorCallback;
    unsigned char unk_010[0xD4 - 0x10];
    int picStructure;
    unsigned int imageBuff;
    unsigned char unk_0DC[0xFC - 0xDC];
    int frameBuff[3];
    MpegHeap heap;
    int frame;
    unsigned int unk_11C;
    int isSecondField;
    int horizontal_size, vertical_size;
    int mbWidth, mbHeight;
    int bit_rate, vbv_buffer_size;
    int progressive_sequence, chroma_format, matrix_coefficients;
    int display_horizontal_size, display_vertical_size;
    unsigned char unk_150[0x174 - 0x150];
    int picture_structure;
    unsigned int unk_178;
    int frame_pred_frame_dct;
    unsigned char unk_180[8];
    int progressive_frame;
    unsigned char unk_18C[0x1B0 - 0x18C];
    int sp_dcr;
    unsigned char unk_1B4[8];
    RefImage* backFrame;
    unsigned char unk_1C0[12];
    RefImage* backTop;
    unsigned char unk_1D0[12];
    RefImage* backBot;
    unsigned char unk_1E0[8];
    RefImage refFrame0, refFrame1, refFrame2;
    RefImage refTop0, refTop1, refTop2;
    RefImage refBot0, refBot1, refBot2;
    MbCont mbcont[2];
    int mbcont_index;
    unsigned int unk_814;
    int isTop32dirty;
    unsigned char unk_81C[0x840 - 0x81C];
    int load_intra_quantiser_matrix, load_non_intra_quantiser_matrix;
    int isMpeg2;
    unsigned char unk_84C[12];
    sceMpeg* mpeg;
    unsigned char unk_85C[0x880 - 0x85C];
    unsigned char ipuTags[1];
} MpegDecoder;

typedef struct {
    unsigned long long tag;
    unsigned long long unused;
} IpuDmaTag;

#define D_ENABLE_R ((volatile unsigned int*)0x1000F520)
#define D_ENABLE_W ((volatile unsigned int*)0x1000F590)
#define D3_CHCR ((volatile unsigned int*)0x1000B000)
#define D3_QWC ((volatile unsigned int*)0x1000B020)
#define D4_CHCR ((volatile unsigned int*)0x1000B400)
#define D4_MADR ((volatile unsigned int*)0x1000B410)
#define D4_QWC ((volatile unsigned int*)0x1000B420)
#define D4_TADR ((volatile unsigned int*)0x1000B430)
#define D9_CHCR ((volatile unsigned int*)0x1000D400)
#define D9_QWC ((volatile unsigned int*)0x1000D420)
#define IPU_CMD ((volatile unsigned int*)0x10002000)
#define IPU_CTRL ((volatile unsigned int*)0x10002010)
// Frame and field views use the accelerated uncached alias.
static inline unsigned int _uncachedAddr(int addr)
{
    return (addr & 0x0FFFFFFF) | 0x20000000;
}

void _ipuSetMPEG1(int);
void _dispRefImage(MpegDecoder*, RefImage*, int);
void _dispRefImageField(MpegDecoder*, RefImage*, RefImage*, int);
void _dispatchMpegCallback(sceMpeg*, void*);
void _sendIpuCommand(MpegDecoder*, unsigned int);
void _waitIpuIdle(MpegDecoder*);
unsigned int _nextBit(MpegDecoder*, int);
void _extensionAndUserData(MpegDecoder*);
void _alalcFree(MpegHeap*);
unsigned int _alalcAlloc(MpegDecoder*, MpegHeap*, unsigned int, unsigned int);
int DIntr(void);
int EIntr(void);
void FlushCache(int);
int sceIpuSync(int, int);
void _initSeqAgain(MpegDecoder*);
void _lastFrame(MpegDecoder*);
void _clearOnce(MpegDecoder*);
void _clearEach(MpegDecoder*);
void _ErrMessage(char*);
void _Error1(MpegDecoder*, char*, int);
void _Error(MpegDecoder*, char*);
void _sendDataToIPU(MpegDecoder*, unsigned int, int);
static int _RefImageInit(RefImage*, int, int);
void _sequenceHeader(MpegDecoder*);
void _initSeq(sceMpeg*);
static void _initRefImages(RefImage*, RefImage*, RefImage*, RefImage*, RefImage*, RefImage*, RefImage*, RefImage*, RefImage*, int, int, int, int, int);
static void _setDefaultQM(MpegDecoder*, unsigned int, unsigned char*);
void _sequenceExtension(MpegDecoder*);
void _sequenceDisplayExtension(MpegDecoder*);
void _sequenceScalableExtension(MpegDecoder*);
void _unknown_extension(MpegDecoder*);
void _pictureSpatialScalableExtension(MpegDecoder*);
void _pictureTemporalScalableExtension(MpegDecoder*);
extern unsigned char _defIQM[64], _defNIQM[64];

unsigned char _defIQM[64] __attribute__((aligned(8))) = {
    8,  16, 16, 19, 16, 19, 22, 22, 22, 22, 22, 22, 26, 24, 26, 27, 27, 27, 26, 26, 26, 26, 27, 27, 27, 29, 29, 29, 34, 34, 34, 29,
    29, 29, 27, 27, 29, 29, 32, 32, 34, 34, 37, 38, 37, 35, 35, 34, 35, 38, 38, 40, 40, 40, 48, 48, 46, 46, 56, 56, 58, 69, 69, 83,
};

unsigned char _defNIQM[64] __attribute__((aligned(8))) = {
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
    16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16,
};

void _initSeqAgain(MpegDecoder* decoder)
{
    decoder->isMpeg2 = 0;
    _ipuSetMPEG1(1);
}

void _lastFrame(MpegDecoder* decoder)
{
    int frame = decoder->frame;

    if (decoder->isSecondField) {
        _Error(decoder, "the second field is missing");
    }
    else if (decoder->picture_structure == 3) {
        _dispRefImage(decoder, decoder->backFrame, frame - 1);
    }
    else {
        _dispRefImageField(decoder, decoder->backTop, decoder->backBot, frame - 1);
    }
    decoder->isSecondField = 0;
}

void _clearOnce(MpegDecoder* decoder)
{
    int base = 0x70000000;

    _ipuSetMPEG1(1);
    decoder->mbcont[0].refBuf = base;
    decoder->mbcont[0].ipuBuf = base + 0x1800;
    decoder->mbcont[1].refBuf = base + 0x1B00;
    decoder->mbcont[1].ipuBuf = base + 0x3300;
    decoder->mbcont_index = 0;
}

void _clearEach(MpegDecoder* decoder)
{
    decoder->isTop32dirty = 1;
    decoder->sp_dcr = 0;
    DIntr();
    *D_ENABLE_W = *D_ENABLE_R | 0x10000;
    *D3_CHCR = 0;
    *D4_CHCR = 0;
    *D9_CHCR = 0;
    *D_ENABLE_W = *D_ENABLE_R & 0xFFFEFFFF;
    EIntr();
    *D3_QWC = 0;
    *D4_QWC = 0;
    *D9_QWC = 0;
    *IPU_CTRL = 0x40000000;
    sceIpuSync(0, 0);
}

void _ErrMessage(char* msg)
{
    printf("[MPEG ERROR]%s\n", msg);
}

void _Error1(MpegDecoder* decoder, char* fmt, int val)
{
    char buf[256];

    sprintf(buf, fmt, val);
    _Error(decoder, buf);
}

void _Error(MpegDecoder* decoder, char* msg)
{
    sceMpeg* mp = decoder->mpeg;
    sceMpegCbDataError data;

    if (mp && decoder && decoder->errorCallback) {
        data.type = sceMpegCbError;
        data.errMessage = msg;
        _dispatchMpegCallback(mp, &data);
    }
    else {
        _ErrMessage(msg);
    }
}

void _sendDataToIPU(MpegDecoder* decoder, unsigned int data, int size)
{
    IpuDmaTag* first = (IpuDmaTag*)(((unsigned int)decoder->ipuTags + 15) >> 4 << 4);
    IpuDmaTag* tag = first;
    unsigned int p = data;
    int n = size;

    while (n > 0) {
        int len = n > 0xFFF40 ? 0xFFF40 : n;
        unsigned int addr = p & 0x0FFFFFFF;
        int id;
        int qwc;

        n -= len;
        id = n != 0 ? 3 : 0;
        qwc = (len + 15) / 16;
        tag->tag = ((unsigned long long)addr << 32) | ((unsigned long long)id << 28) | (unsigned int)qwc;
        __asm__ volatile("sync" : : : "memory");
        p += len;
        tag++;
    }
    FlushCache(0);
    DIntr();
    *D4_TADR = (unsigned int)first & 0x0FFFFFFF;
    *D4_QWC = 0;
    *D4_CHCR = 0x105;
    EIntr();
}

static int _RefImageInit(RefImage* image, int width, int height)
{
    image->width = width;
    image->height = height;
    image->mbWidth = width >> 4;
    image->mbHeight = height >> 4;
    return 1;
}

void _sequenceHeader(MpegDecoder* decoder)
{
    unsigned int v;

    decoder->picStructure = 0;
    v = _nextBit(decoder, 32);
    decoder->horizontal_size = v >> 20;
    decoder->vertical_size = (v >> 8) & 0xFFF;
    if (decoder->vertical_size > 2800) {
        _Error(decoder, "vertical size > 2800");
    }
    v = _nextBit(decoder, 30);
    decoder->bit_rate = v >> 12;
    decoder->vbv_buffer_size = (v >> 1) & 0x3FF;
    decoder->load_intra_quantiser_matrix = _nextBit(decoder, 1);
    if (decoder->load_intra_quantiser_matrix) {
        _waitIpuIdle(decoder);
        _sendIpuCommand(decoder, 0x50000000);
        _waitIpuIdle(decoder);
    }
    else {
        _setDefaultQM(decoder, 0x50000000, _defIQM);
    }
    decoder->load_non_intra_quantiser_matrix = _nextBit(decoder, 1);
    if (decoder->load_non_intra_quantiser_matrix) {
        _waitIpuIdle(decoder);
        _sendIpuCommand(decoder, 0x58000000);
        _waitIpuIdle(decoder);
    }
    else {
        _setDefaultQM(decoder, 0x58000000, _defNIQM);
    }
    _extensionAndUserData(decoder);
    _initSeq(decoder->mpeg);
}

void _initSeq(sceMpeg* mp)
{
    MpegDecoder* decoder = (MpegDecoder*)mp->sys;
    MpegHeap* heap;
    unsigned int size;
    int width, height, halfHeight;

    if (decoder->isMpeg2 == 0) {
        decoder->progressive_sequence = 1;
        decoder->chroma_format = 1;
        decoder->progressive_frame = 1;
        decoder->picture_structure = 3;
        decoder->frame_pred_frame_dct = 1;
        decoder->matrix_coefficients = 5;
    }
    decoder->mbWidth = (decoder->horizontal_size + 15) >> 4;
    decoder->mbHeight = decoder->isMpeg2 && !decoder->progressive_sequence ? ((decoder->vertical_size + 31) >> 5) * 2 : (decoder->vertical_size + 15) >> 4;
    width = decoder->mbWidth * 16;
    height = decoder->mbHeight * 16;
    if (width != mp->width || height != mp->height) {
        RefImage* refFrame0 = &decoder->refFrame0;
        RefImage* refFrame1 = &decoder->refFrame1;
        RefImage* refFrame2 = &decoder->refFrame2;
        RefImage* refTop0 = &decoder->refTop0;
        RefImage* refTop1 = &decoder->refTop1;
        RefImage* refTop2 = &decoder->refTop2;
        RefImage* refBot0 = &decoder->refBot0;
        RefImage* refBot1 = &decoder->refBot1;
        RefImage* refBot2 = &decoder->refBot2;

        mp->width = width;
        mp->height = height;
        halfHeight = height >> 1;
        heap = &decoder->heap;
        size = (unsigned int)(width * 384 * height) >> 8;
        _alalcFree(heap);
        decoder->frameBuff[0] = _alalcAlloc(decoder, heap, size, 64);
        decoder->frameBuff[1] = _alalcAlloc(decoder, heap, size, 64);
        decoder->frameBuff[2] = _alalcAlloc(decoder, heap, size, 64);
        _initRefImages(
            refFrame0,
            refFrame1,
            refFrame2,
            refTop0,
            refTop1,
            refTop2,
            refBot0,
            refBot1,
            refBot2,
            decoder->frameBuff[0],
            decoder->frameBuff[1],
            decoder->frameBuff[2],
            width,
            height
        );
        _RefImageInit(refFrame0, width, height);
        _RefImageInit(refFrame1, width, height);
        _RefImageInit(refFrame2, width, height);
        _RefImageInit(refTop0, width, halfHeight);
        _RefImageInit(refTop1, width, halfHeight);
        _RefImageInit(refTop2, width, halfHeight);
        _RefImageInit(refBot0, width, halfHeight);
        _RefImageInit(refBot1, width, halfHeight);
        _RefImageInit(refBot2, width, halfHeight);
    }
}

static void _initRefImages(
    RefImage* frame0,
    RefImage* frame1,
    RefImage* frame2,
    RefImage* top0,
    RefImage* top1,
    RefImage* top2,
    RefImage* bot0,
    RefImage* bot1,
    RefImage* bot2,
    int y,
    int cb,
    int cr,
    int width,
    int height
)
{
    int size = width * height;

    frame0->addr = _uncachedAddr(y);
    frame1->addr = _uncachedAddr(cb);
    frame2->addr = _uncachedAddr(cr);
    top0->addr = _uncachedAddr(y);
    top1->addr = _uncachedAddr(cb);
    top2->addr = _uncachedAddr(cr);
    bot0->addr = _uncachedAddr(y + size / 512 * 384);
    bot1->addr = _uncachedAddr(cb + size / 512 * 384);
    bot2->addr = _uncachedAddr(cr + size / 512 * 384);
}

static void _setDefaultQM(MpegDecoder* decoder, unsigned int cmd, unsigned char* qm)
{
    sceMpegCbData buf[8];

    buf[0].type = sceMpegCbStopDMA;
    _dispatchMpegCallback(decoder->mpeg, buf);
    _waitIpuIdle(decoder);
    *IPU_CMD = 0;
    _waitIpuIdle(decoder);
    DIntr();
    *D4_MADR = (unsigned int)qm & 0x0FFFFFFF;
    *D4_QWC = 4;
    *D4_CHCR = 0x101;
    EIntr();
    _sendIpuCommand(decoder, cmd);
    _waitIpuIdle(decoder);
    buf[0].type = sceMpegCbRestartDMA;
    _dispatchMpegCallback(decoder->mpeg, buf);
}

void _sequenceExtension(MpegDecoder* decoder)
{
    unsigned int v;
    int horiz_ext, vert_ext, bit_rate_ext, vbv_ext, profile;

    decoder->isMpeg2 = 1;
    _ipuSetMPEG1(0);
    v = _nextBit(decoder, 28);
    bit_rate_ext = (v >> 1) & 0xFFF;
    decoder->chroma_format = (v >> 17) & 3;
    vert_ext = (v >> 13) & 3;
    horiz_ext = (v >> 15) & 3;
    if (decoder->chroma_format != 1) {
        _Error(decoder, "_chroma_format needs to be 1: 420");
    }
    decoder->progressive_sequence = (v >> 19) & 1;
    profile = v >> 20;
    v = _nextBit(decoder, 16);
    vbv_ext = v >> 8;
    if (profile != 0x48 && profile != 0x58 && profile != 0x44) {
        _Error(decoder, "Unsupported profile/level");
    }
    decoder->horizontal_size = (horiz_ext << 12) | (decoder->horizontal_size & 0xFFF);
    decoder->vertical_size = (vert_ext << 12) | (decoder->vertical_size & 0xFFF);
    decoder->bit_rate += bit_rate_ext << 18;
    decoder->vbv_buffer_size += vbv_ext << 10;
}

void _sequenceDisplayExtension(MpegDecoder* decoder)
{
    _nextBit(decoder, 3);
    if (_nextBit(decoder, 1)) {
        _nextBit(decoder, 8);
        _nextBit(decoder, 8);
        decoder->matrix_coefficients = _nextBit(decoder, 8);
    }
    decoder->display_horizontal_size = _nextBit(decoder, 14);
    _nextBit(decoder, 1);
    decoder->display_vertical_size = _nextBit(decoder, 14);
}

void _sequenceScalableExtension(MpegDecoder* decoder)
{
    _Error(decoder, "_sequenceScalableExtension() is not implemented");
}

void _unknown_extension(MpegDecoder* decoder)
{
    _Error(decoder, "Unknown Extension");
}

void _pictureSpatialScalableExtension(MpegDecoder* decoder)
{
    _Error(decoder, "_pictureSpatialScalableExtension is not supported");
}

void _pictureTemporalScalableExtension(MpegDecoder* decoder)
{
    _Error(decoder, "_pictureTemporalScalableExtension is not supported");
}
