#include "include_asm.h"
#include "eekernel.h"
#include "string.h"
#include "libmpeg.h"
#include "libipu.h"

typedef struct {
    unsigned int base, size, cur, dynamic;
} MpegHeap;

typedef struct {
    unsigned int addr;
    int width, height;
    int mbWidth, mbHeight;
    unsigned char unk_14[0x28 - 0x14];
    int valid;
    unsigned char unk_2C[0x68 - 0x2C];
} RefImage;

typedef struct {
    unsigned int refBuf, ipuBuf;
    unsigned char unk_08[0x140 - 8];
} MbCont;

typedef struct {
    sceMpegCallback func;
    void* data;
} MpegCb;

typedef struct {
    int isEnd, refCount, outState;
    MpegCb cb[7];
    void* strCb;
    int nStrCb;
    sceIpuDmaEnv dmaEnv;
    int usePtsGap;
    int unk_074;
    long long ptsGap;
    int lastPts;
    int unk_084;
    long long lastShow;
    int halfCount;
    int ni, np, nb;
    int iCount, pCount, bCount;
    int frameBase;
    int csc;
    int centerOffX[3], centerOffY[3];
    int dispWidth, dispHeight;
    int picStructure;
    unsigned int imageBuff;
    int buffWidth, buffHeight, buffSize;
    int brokenLink;
    int unk_0EC;
    long long ptm;
    int ptmState;
    unsigned int frameBuff[3];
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
    unsigned int unk_1B4;
    RefImage* forwFrame;
    RefImage* backFrame;
    RefImage* unk_1C0;
    RefImage* zFrame;
    RefImage* forwTop;
    RefImage* backTop;
    RefImage* unk_1D0;
    RefImage* zTop;
    RefImage* forwBot;
    RefImage* backBot;
    RefImage* unk_1E0;
    RefImage* zBot;
    RefImage refFrame0, refFrame1, refFrame2;
    RefImage refTop0, refTop1, refTop2;
    RefImage refBot0, refBot1, refBot2;
    MbCont mbcont[2];
    int mbcont_index;
    unsigned int unk_814;
    int isTop32dirty;
    unsigned int refBlockp;
    int isOutputPicture;
    unsigned char unk_824[0x840 - 0x824];
    int load_intra_quantiser_matrix, load_non_intra_quantiser_matrix;
    int isMpeg2;
    int unk_84C, unk_850, unk_854;
    sceMpeg* mpeg;
    unsigned char unk_85C[0x880 - 0x85C];
    unsigned char ipuTags[0x840];
} MpegDecoder;

void sceIpuInit(void);
int _defStopDMA(sceMpeg*, sceMpegCbData*, void*);
int _defRestartDMA(sceMpeg*, sceMpegCbData*, void*);
void _Error(MpegDecoder*, char*);
void _Error1(MpegDecoder*, char*, unsigned int);
void _clearOnce(MpegDecoder*);
void _clearEach(MpegDecoder*);
void _initSeqAgain(MpegDecoder*);
void _sendDataToIPU(MpegDecoder*, void*, int);
int _nextHeader(MpegDecoder*);
int _updateRefImage(MpegDecoder*, int);
int _decPicture(MpegDecoder*);
void _outputFrame(MpegDecoder*, int, int);
void _lastFrame(MpegDecoder*);
int sceMpegClearRefBuff(sceMpeg*);
void sceMpegAddBs(sceMpeg*, void*, int);
int sceMpegGetPictureRAW8(sceMpeg*, void*, int);
int sceMpegGetPictureRAW8xy(sceMpeg*, void*, int, int);
void sceMpegSetDecodeMode(sceMpeg*, int, int, int);
void sceMpegGetDecodeMode(sceMpeg*, int*, int*, int*);
int _dispatchMpegCallback(sceMpeg*, sceMpegCbData*);
void _dispatchMpegCbNodata(sceMpeg*);
void sceMpegSetDefaultPtsGap(sceMpeg*, long long);
void sceMpegResetDefaultPtsGap(sceMpeg*);
void sceMpegSetImageBuff(sceMpeg*, void*);
int sceMpegDispWidth(sceMpeg*);
int sceMpegDispHeight(sceMpeg*);
int* sceMpegDispCenterOffX(sceMpeg*);
int* sceMpegDispCenterOffY(sceMpeg*);
int sceSetBrokenLink(sceMpeg*, int);
void sceSetPtm(sceMpeg*, long long);
void _alalcInit(MpegHeap*, unsigned int, unsigned int);
void _alalcSetDynamic(MpegHeap*);
void _alalcFree(MpegHeap*);
unsigned int _alalcAlloc(MpegDecoder*, MpegHeap*, unsigned int, unsigned int);
unsigned int _alalcRest(MpegHeap*);
static int _getpic(sceMpeg*);
static int _decodeOrSkipFrame(sceMpeg*, int, int);
static int _decodeOrSkip(sceMpeg*, int, int);
static int _decodeOrSkipField(sceMpeg*, int, int);
int _sceMpegFlush(sceMpeg*);

int sceMpegInit(void)
{
    DIntr();
    *(volatile unsigned int*)0x1000F590 = *(volatile unsigned int*)0x1000F520 | 0x10000;
    *(volatile unsigned int*)0x1000B000 &= 0xFFFFFEFF;
    *(volatile unsigned int*)0x1000B400 &= 0xFFFFFEFF;
    *(volatile unsigned int*)0x1000F590 = *(volatile unsigned int*)0x1000F520 & 0xFFFEFFFF;
    EIntr();
    *(volatile unsigned int*)0x1000B020 = 0;
    *(volatile unsigned int*)0x1000B420 = 0;
    sceIpuInit();
}

#ifdef NON_MATCHING
int sceMpegCreate(sceMpeg* mp, unsigned char* work_area, int work_area_size)
{
    MpegHeap* heap;
    MpegDecoder* p;
    unsigned int size;

    memset(work_area, 0, work_area_size);
    p = (MpegDecoder*)(((unsigned int)work_area + 3) >> 2 << 2);
    size = work_area_size - ((unsigned int)p - (unsigned int)work_area);
    if (size < sizeof(MpegDecoder)) {
        _Error(p, "The size of work area is too small");
        return 0;
    }
    heap = &p->heap;
    mp->sys = p;
    _alalcInit(heap, (unsigned int)(p + 1), size - sizeof(MpegDecoder));
    mp->width = 0;
    mp->height = 0;
    mp->frameCount = 0;
    mp->pts = -1;
    mp->dts = -1;
    mp->flags = 0;
    mp->pts2nd = -1;
    mp->dts2nd = -1;
    mp->flags2nd = 0;
    p->centerOffX[0] = 0;
    p->centerOffX[1] = 0;
    p->centerOffX[2] = 0;
    p->centerOffY[0] = 0;
    p->centerOffY[1] = 0;
    p->centerOffY[2] = 0;
    p->dispWidth = 0;
    p->dispHeight = 0;
    p->picStructure = 0;
    p->imageBuff = 0;
    p->buffWidth = 0;
    p->buffHeight = 0;
    p->buffSize = 0;
    p->brokenLink = 0;
    p->ptmState = 0;
    p->cb[0].func = 0;
    p->cb[1].func = 0;
    p->cb[4].func = 0;
    p->cb[5].func = 0;
    p->cb[6].func = 0;
    p->ptm = -1;
    p->cb[2].func = _defStopDMA;
    p->cb[3].func = _defRestartDMA;
    p->strCb = (void*)_alalcAlloc(p, heap, 0x600, 8);
    p->nStrCb = 0;
    p->frameBuff[0] = 0;
    p->frameBuff[1] = 0;
    p->frameBuff[2] = 0;
    p->usePtsGap = 0;
    p->ptsGap = 0;
    p->lastPts = -1;
    p->lastShow = 0;
    p->halfCount = 0;
    p->frameBase = 0;
    p->ni = -1;
    p->np = -1;
    p->nb = -1;
    p->mpeg = mp;
    p->csc = 1;
    _clearOnce(p);
    sceMpegReset(mp);
    sceMpegClearRefBuff(mp);
    p->forwFrame = &p->refFrame0;
    p->backFrame = &p->refFrame1;
    p->zFrame = &p->refFrame2;
    p->forwTop = &p->refTop0;
    p->backTop = &p->refTop1;
    p->zTop = &p->refTop2;
    p->forwBot = &p->refBot0;
    p->backBot = &p->refBot1;
    p->zBot = &p->refBot2;
    _alalcSetDynamic(heap);
    p->unk_850 = -1;
    p->unk_854 = 0;
    p->refBlockp = 0x70003600;
    p->unk_84C = 0;
    // The SDK leaves the success return value unspecified.
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceMpegInit", sceMpegCreate);
#endif

int sceMpegDelete(sceMpeg* mp)
{
    return 1;
}

void sceMpegAddBs(sceMpeg* mp, void* data, int size)
{
    _sendDataToIPU(mp->sys, data, (size + 0x13) / 16 * 16);
}

int sceMpegGetPicture(sceMpeg* mp, sceIpuRGB32* rgb32, int mbcount)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->csc = 1;
    p->imageBuff = ((int)rgb32 & 0x0FFFFFFF) | 0x20000000;
    p->buffSize = mbcount;
    p->buffHeight = 0;
    p->buffWidth = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8(sceMpeg* mp, void* buff, int size)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->buffSize = size;
    p->imageBuff = ((int)buff & 0x0FFFFFFF) | 0x20000000;
    p->csc = 0;
    p->buffHeight = 0;
    p->buffWidth = 0;
    return _getpic(mp);
}

int sceMpegGetPictureRAW8xy(sceMpeg* mp, void* buff, int mbw, int mbh)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->buffHeight = mbh * 0x10;
    p->imageBuff = ((int)buff & 0x0FFFFFFF) | 0x20000000;
    p->buffSize = mbw * mbh;
    p->buffWidth = mbw * 0x10;
    p->csc = 0;
    return _getpic(mp);
}

void sceMpegSetDecodeMode(sceMpeg* mp, int ni, int np, int nb)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->ni = ni;
    p->np = np;
    p->nb = nb;
}

void sceMpegGetDecodeMode(sceMpeg* mp, int* ni, int* np, int* nb)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    *ni = p->ni;
    *np = p->np;
    *nb = p->nb;
}

int sceMpegIsEnd(sceMpeg* mp)
{
    return ((MpegDecoder*)mp->sys)->isEnd;
}

int sceMpegIsRefBuffEmpty(sceMpeg* mp)
{
    return ((MpegDecoder*)mp->sys)->refCount == 0;
}

int sceMpegReset(sceMpeg* mp)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->isEnd = 0;
    p->refCount = 0;
    p->outState = 0;
    mp->frameCount = 0;
    p->frameBase = 0;
    p->lastPts = -1;
    _clearEach(p);
    p->frame = 0;
    _initSeqAgain(p);
}

int sceMpegClearRefBuff(sceMpeg* mp)
{
    MpegDecoder* p;
    RefImage* forwFrame;
    RefImage* forwTop;
    RefImage* forwBot;
    RefImage* backFrame;
    RefImage* backTop;
    RefImage* backBot;

    p = (MpegDecoder*)mp->sys;
    forwFrame = p->forwFrame;
    if (forwFrame != 0) {
        forwFrame->valid = 0;
    }
    forwTop = p->forwTop;
    if (forwTop != 0) {
        forwTop->valid = 0;
    }
    forwBot = p->forwBot;
    if (forwBot != 0) {
        forwBot->valid = 0;
    }
    backFrame = p->backFrame;
    if (backFrame != 0) {
        backFrame->valid = 0;
    }
    backTop = p->backTop;
    if (backTop != 0) {
        backTop->valid = 0;
    }
    backBot = p->backBot;
    if (backBot != 0) {
        backBot->valid = 0;
    }
    return 1;
}

#ifdef NON_MATCHING
sceMpegCallback sceMpegAddCallback(sceMpeg* mp, sceMpegCbType type, sceMpegCallback callback, void* anyData)
{
    MpegDecoder* p = (MpegDecoder*)mp->sys;
    MpegCb* entry = &p->cb[type];
    sceMpegCallback old;

    p->cb[type].data = anyData;
    old = entry->func;
    entry->func = callback;
    return old;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceMpegInit", sceMpegAddCallback);
#endif

int _dispatchMpegCallback(sceMpeg* mp, sceMpegCbData* data)
{
    MpegDecoder* p;
    int (*callback)(sceMpeg*, sceMpegCbData*, void*);
    int type;
    int result;

    result = 0;
    if (mp != 0) {
        p = (MpegDecoder*)mp->sys;
        if (p != 0) {
            type = data->type;
            callback = p->cb[type].func;
            if (callback != 0) {
                result = callback(mp, data, p->cb[type].data);
            }
        }
    }
    return result;
}

void _dispatchMpegCbNodata(sceMpeg* mp)
{
    sceMpegCbData data;

    data.type = sceMpegCbNodata;
    _dispatchMpegCallback(mp, &data);
}

void sceMpegSetDefaultPtsGap(sceMpeg* mp, long long gap)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->usePtsGap = 1;
    p->ptsGap = gap;
}

void sceMpegResetDefaultPtsGap(sceMpeg* mp)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->usePtsGap = 0;
    p->ptsGap = 0;
}

void sceMpegSetImageBuff(sceMpeg* arg0, void* arg1)
{
    ((MpegDecoder*)arg0->sys)->imageBuff = (unsigned int)arg1;
}

int sceMpegDispWidth(sceMpeg* arg0)
{
    return ((MpegDecoder*)arg0->sys)->dispWidth;
}

int sceMpegDispHeight(sceMpeg* arg0)
{
    return ((MpegDecoder*)arg0->sys)->dispHeight;
}

int* sceMpegDispCenterOffX(sceMpeg* arg0)
{
    return ((MpegDecoder*)arg0->sys)->centerOffX;
}

int* sceMpegDispCenterOffY(sceMpeg* arg0)
{
    return ((MpegDecoder*)arg0->sys)->centerOffX;
}

int sceSetBrokenLink(sceMpeg* mp, int pending)
{
    MpegDecoder* p;
    int old;

    p = (MpegDecoder*)mp->sys;
    old = p->brokenLink;
    p->brokenLink = pending;
    return old;
}

void sceSetPtm(sceMpeg* mp, long long ptm)
{
    MpegDecoder* p;

    p = (MpegDecoder*)mp->sys;
    p->ptm = ptm;
    p->ptmState = 1;
}

void _alalcInit(MpegHeap* heap, unsigned int base, unsigned int size)
{
    heap->base = base;
    heap->size = size;
    heap->cur = base;
    heap->dynamic = base;
}

void _alalcSetDynamic(MpegHeap* heap)
{
    heap->dynamic = heap->cur;
}

void _alalcFree(MpegHeap* heap)
{
    heap->cur = heap->dynamic;
}

#ifdef NON_MATCHING
unsigned int _alalcAlloc(MpegDecoder* p, MpegHeap* heap, unsigned int size, unsigned int align)
{
    unsigned int end;
    unsigned int addr;

    addr = ((unsigned int)((heap->cur + align) - 1) / align) * align;
    end = addr + size;
    if ((unsigned int)(heap->base + heap->size) < end) {
        _Error(p, "work area size is too small");
        return 0U;
    }
    heap->cur = end;
    return addr;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceMpegInit", _alalcAlloc);
#endif

unsigned int _alalcRest(MpegHeap* heap)
{
    return (heap->base + heap->size) - heap->cur;
}

#ifdef NON_MATCHING
static int _getpic(sceMpeg* mp)
{
    int code = 1;
    int ret = 0;
    MpegDecoder* p = (MpegDecoder*)mp->sys;
    unsigned int addr = p->imageBuff;

    p->isEnd = 0;
    if (addr & 63) {
        _Error1(p, "image buffer needs to be aligned to 64byte boundary(0x%08x)", addr);
        return -1;
    }
    p->isOutputPicture = 0;
    do {
        if (ret != -1) {
            do {
                code = _nextHeader(p);
            } while (code && p->picture_structure != p->picStructure && p->isMpeg2);
        }
        switch (code) {
        case 0:
            _sceMpegFlush(mp);
            p->isEnd = 1;
            break;
        case 1:
            p->bCount = 0;
            p->pCount = 0;
            p->iCount = 0;
            ret = _decodeOrSkip(mp, 0, p->ni);
            p->iCount++;
            break;
        case 2:
            ret = _decodeOrSkip(mp, p->pCount, p->np);
            p->pCount++;
            break;
        case 3:
        case 4:
            ret = _decodeOrSkip(mp, p->bCount, p->nb);
            p->bCount++;
            break;
        }
    } while (!p->isOutputPicture && !p->isEnd);
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceMpegInit", _getpic);
#endif

#ifdef NON_MATCHING
static int _decodeOrSkipFrame(sceMpeg* mp, int count, int limit)
{
    MpegDecoder* p;
    int ret;
    int skip;
    int decoded;

    skip = 0;
    p = (MpegDecoder*)mp->sys;
    if ((limit == -1) || (count < limit)) {
        if (p->outState == 0) {
            mp->frameCount = 0;
            p->outState = 1;
        }
        decoded = 0;
        if (_updateRefImage(p, 0) != 0) {
            decoded = _decPicture(p) != 0;
        }
        ret = decoded;
    }
    else {
        skip = 1;
        ret = _updateRefImage(p, 0);
        _dispatchMpegCbNodata(mp);
    }
    _outputFrame(p, p->frame, p->refCount);
    if ((p->picture_structure != 3) && (skip == 0)) {
        p->isSecondField = p->isSecondField == 0;
    }
    mp->frameCount = p->frame - p->frameBase;
    if (p->isSecondField == 0) {
        p->frame += 1;
        p->refCount += 1;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceMpegInit", _decodeOrSkipFrame);
#endif

static int _decodeOrSkip(sceMpeg* mp, int count, int limit)
{
    if (((MpegDecoder*)mp->sys)->picture_structure != 3) {
        return _decodeOrSkipField(mp, count, limit);
    }
    return _decodeOrSkipFrame(mp, count, limit);
}

#ifdef NON_MATCHING
static int _decodeOrSkipField(sceMpeg* mp, int count, int limit)
{
    MpegDecoder* p;
    int decode;
    int ret;
    int result;

    decode = 0;
    p = (MpegDecoder*)mp->sys;
    p->isSecondField = 0;
    if ((limit == -1) || (count < limit)) {
        decode = 1;
    }
    if (p->outState == 0) {
        mp->frameCount = 0;
        p->outState = 1;
    }
    if (_updateRefImage(p, 0) != 0) {
        if (decode != 0) {
            _decPicture(p);
        }
    }
    p->isSecondField = 1;
    if (_nextHeader(p) != 0) {
        result = -1;
        if (p->picture_structure == (p->picStructure == 1 ? 2 : 1)) {
            ret = 0;
            if ((_updateRefImage(p, 1) != 0) && (decode != 0)) {
                ret = _decPicture(p) != 0;
            }
            _outputFrame(p, p->frame, p->refCount);
            p->isSecondField = 0;
            mp->frameCount = p->frame - p->frameBase;
            p->frame += 1;
            p->refCount += 1;
            if (decode == 0) {
                _dispatchMpegCbNodata(mp);
            }
            result = ret;
        }
        return result;
    }
    _sceMpegFlush(mp);
    p->isEnd = 1;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceMpegInit", _decodeOrSkipField);
#endif

int _sceMpegFlush(sceMpeg* mp)
{
    MpegDecoder* p;
    int ret;

    p = (MpegDecoder*)mp->sys;
    ret = 0;
    if (p->refCount != 0) {
        if (p->outState != 0) {
            _lastFrame(p);
            ret = 1;
            mp->frameCount = p->frame - p->frameBase;
            p->refCount = 0;
        }
    }
    return ret;
}
