#include "include_asm.h"
#include "libmpeg.h"
#include "libipu.h"
#include "ee_mmi.h"
#include "eekernel.h"
#include "stdio.h"

typedef struct {
    unsigned int base, size, cur, dynamic;
} MpegHeap;

typedef struct {
    unsigned int addr;
    int width, height, mbWidth, mbHeight;
    int unk_014;
    long pts, dts;
    int valid, picture_coding_type, picture_structure, progressive_sequence;
    int progressive_frame, top_field_first, repeat_first_field;
    int centerOffX[3], centerOffY[3];
    int display_horizontal_size, display_vertical_size;
    int unk_064;
} RefImage;

typedef struct {
    void* dst;
    int xoff;
    int rows0;
    int rows1;
    int stride;
    void* src0;
    void* src1;
} MCRefDesc;

typedef struct {
    int refBuf;
    int ipuBuf;
    void* srcAddr[2][4];
    void (*lumaFn[4])(MCRefDesc*);
    void (*chromaFn[4])(MCRefDesc*);
    MCRefDesc luma[4];
    MCRefDesc chroma[4];
    void* dst;
    int count;
    int intra;
    int coded;
    int busy;
    int skip;
} MCRecord;

typedef MCRecord MbCont;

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
    long ptsGap;
    int lastPts;
    int unk_084;
    long lastShow;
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
    long ptm;
    int ptmState;
    unsigned int frameBuff[3];
    MpegHeap heap;
    int frame;
    int isError;
    int isSecondField;
    int horizontal_size, vertical_size;
    int mbWidth, mbHeight;
    int bit_rate, vbv_buffer_size;
    int progressive_sequence, chroma_format, matrix_coefficients;
    int display_horizontal_size, display_vertical_size;
    int picture_coding_type;
    int full_pel_forward_vector;
    int forward_f_code;
    int full_pel_backward_vector;
    int backward_f_code;
    int f_code[2][2];
    int picture_structure;
    int top_field_first;
    int frame_pred_frame_dct;
    int concealment_motion_vectors, repeat_first_field;
    int progressive_frame;
    int frame_center_horizontal_offset[3], frame_center_vertical_offset[3];
    int closed_gop;
    int broken_link;
    int trFrameNumber;
    int sp_dcr;
    unsigned int qscqsc;
    RefImage* forwFrame;
    RefImage* backFrame;
    RefImage* curFrame;
    RefImage* zFrame;
    RefImage* forwTop;
    RefImage* backTop;
    RefImage* curTop;
    RefImage* zTop;
    RefImage* forwBot;
    RefImage* backBot;
    RefImage* curBot;
    RefImage* zBot;
    RefImage refFrame0, refFrame1, refFrame2;
    RefImage refTop0, refTop1, refTop2;
    RefImage refBot0, refBot1, refBot2;
    MbCont mbcont[2];
    int mbcont_index;
    int mbcont_aux;
    int isTop32dirty;
    unsigned int refBlockp;
    int isOutputPicture;
    int unk_824;
    long headerPts, headerDts;
    int top32;
    int top32len;
    int load_intra_quantiser_matrix, load_non_intra_quantiser_matrix;
    int isMpeg2;
    int tmpRefBase, trFrameNumberA, tmpRefGOPreset;
    sceMpeg* mpeg;
    int unk_85C;
    int unk_860;
    int unk_864;
    int unk_868;
    int unk_86C;
    int unk_870;
    int unk_874;
    int unk_878;
    int unk_87C;
    unsigned char ipuTags[0x840];
} MpegDecoder;

// IPU and DMA registers require uncached, volatile accesses.
#define REG32(addr) (*(volatile unsigned int*)(addr))
#define REG64(addr) (*(volatile long long*)(addr))

static int _motionComp0(MpegDecoder* dec, int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2], int mv_field_sel[2][2], int* dmvector);
void _getAllRefs(MpegDecoder* dec, int x, int y, int mbflags, int motion_type, int PMV[2][2][2], int mv_field_sel[2][2], int* dmvector);
void _getRef0(MpegDecoder* dec, RefImage* img, int lineOff, int predIdx, int yoff, int h, int x, int y, int mvx, int mvy, int fld, int avg);
static void _doMC(MpegDecoder* dec, int idx);
void _copyAddRefImage(void* dst, void* ref, void* diff);
void _copyRefImage(void* dst, void* src);
void _ipuSetMPEG1(int on);
int _waitBdecOut(MpegDecoder* dec);
int _dmVector(MpegDecoder* dec);
void _dualPrimeVector(MpegDecoder* dec, int* DMV, int* dmvector, int mvx, int mvy);
int _mbAddressIncrement(MpegDecoder* dec);
int _pictureData0(MpegDecoder* dec);
static int _sliceA0(MpegDecoder* dec, int total, int* mba, int* inc, int PMV[2][2][2]);
static int _slice0(MpegDecoder* dec, int total);
static int _skipMB0(MpegDecoder* dec, int PMV[2][2][2], int* motion_type, int mv_field_sel[2][2], int* mb_type);
static int _decMB0(MpegDecoder* dec, int* mb_type, int* motion_type, int* dct_type, int PMV[2][2][2], int mv_field_sel[2][2], int* dmvector);
static void _decode_motion_vector(int* pred, int r_size, int motion_code, int motion_r, int full_pel);
void _motionVectors(
    MpegDecoder* dec,
    int PMV[2][2][2],
    int* dmvector,
    int mv_field_sel[2][2],
    int s,
    int mv_count,
    int mv_format,
    int h_r_size,
    int v_r_size,
    int dmv,
    int mvscale
);
void _motionVector(MpegDecoder* dec, int* PMV, int* dmvector, int h_r_size, int v_r_size, int dmv, int mvscale, int full_pel);
void _sendIpuCommand(MpegDecoder* dec, unsigned int cmd);
void _waitIpuIdle(MpegDecoder* dec);
long long _waitIpuIdle64(MpegDecoder* dec);
int _ipuVdec(MpegDecoder* dec, int tbl);
int _peepBit(MpegDecoder* dec, int bits);
void _flushBuf(MpegDecoder* dec, int bits);
unsigned int _nextBit(MpegDecoder* dec, int bits);
void _nextStartCode(MpegDecoder* dec);
int _sliceB(MpegDecoder* dec);
int _nextHeader(MpegDecoder* dec);
void _pictureHeader(MpegDecoder* dec);
void _extensionAndUserData(MpegDecoder* dec);
void _pictureCodingExtension(MpegDecoder* dec);
void _extrainfo(MpegDecoder* dec);
static void _updateTempTackData(MpegDecoder* dec, int temporal_reference);
void _groupOfPicturesHeader(MpegDecoder* dec);
void _quantMatrixExtension(MpegDecoder* dec);
void _pictureDisplayExtension(MpegDecoder* dec);
void _copyrightExtension(MpegDecoder* dec);
int _decPicture(MpegDecoder* dec);
void _outputFrame(MpegDecoder* dec, int frame, int refCount);
int _updateRefImage(MpegDecoder* dec, int second);
static int _isOutSizeOK(MpegDecoder* dec, RefImage* p);
void _cpr8(MpegDecoder* dec, RefImage* im);
static void _markOutput(MpegDecoder* dec);
static void _getPtsDtsFlags(MpegDecoder* dec, RefImage* img, long* pts, long* dts, unsigned long* flags);
void _dispRefImage(MpegDecoder* dec, RefImage* img, int frame);
void _dispRefImageField(MpegDecoder* dec, RefImage* top, RefImage* bot, int frame);
void _rix_000(MCRefDesc*);
void _ri0_000(MCRefDesc*);
void _rix_001(MCRefDesc*);
void _ri0_001(MCRefDesc*);
void _rix_010(MCRefDesc*);
void _ri0_010(MCRefDesc*);
void _rix_011(MCRefDesc*);
void _ri0_011(MCRefDesc*);
void _rix_100(MCRefDesc*);
void _ri0_100(MCRefDesc*);
void _rix_101(MCRefDesc*);
void _ri0_101(MCRefDesc*);
void _rix_110(MCRefDesc*);
void _ri0_110(MCRefDesc*);
void _rix_111(MCRefDesc*);
void _ri0_111(MCRefDesc*);
static void dmaRefImage(MpegDecoder*);
static void receiveDataFromIPU(void*, int);
void _Error(MpegDecoder*, char*);
void _Error1(MpegDecoder*, char*, unsigned int);
int _dispatchMpegCallback(sceMpeg*, sceMpegCbData*);
void _dispatchMpegCbNodata(sceMpeg*);
void _sequenceHeader(MpegDecoder*), _sequenceExtension(MpegDecoder*), _sequenceDisplayExtension(MpegDecoder*), _sequenceScalableExtension(MpegDecoder*),
    _unknown_extension(MpegDecoder*), _pictureSpatialScalableExtension(MpegDecoder*), _pictureTemporalScalableExtension(MpegDecoder*);
static void _setDefaultQM(MpegDecoder*, int, unsigned char*);
void _csc_storeRefImage(MpegDecoder*, RefImage*);

static void (*_rix[8])(MCRefDesc*) = { _rix_000, _rix_001, _rix_010, _rix_011, _rix_100, _rix_101, _rix_110, _rix_111 };
static void (*_ri0[8])(MCRefDesc*) = { _ri0_000, _ri0_001, _ri0_010, _ri0_011, _ri0_100, _ri0_101, _ri0_110, _ri0_111 };

int _isDirty[10] = { 1, 1, 0, 0, 0, 1, 1, 1, 1, 1 };
unsigned int _showCount[16] = { 2, 0, 2, 0, 2, 3, 2, 3, 0, 0, 0, 0, 2, 4, 0, 6 };

#ifdef NON_MATCHING
// Retail embeds this mask in _copyRefImage's handwritten text.
static const unsigned short _maxval[8] __attribute__((aligned(16))) = { 255, 255, 255, 255, 255, 255, 255, 255 };
#endif

static inline u_long128 mc_addh(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("paddh %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline u_long128 mc_clip(u_long128 a, u_long128 maxval)
{
    u_long128 result;

    __asm__("pminh %0,%1,%2\n\tpmaxh %0,%0,$0" : "=r"(result) : "r"(a), "r"(maxval));
    return result;
}

static inline u_long128 mc_packb(u_long128 high, u_long128 low)
{
    u_long128 result;

    __asm__("ppacb %0,%1,%2" : "=r"(result) : "r"(high), "r"(low));
    return result;
}

static inline u_long128 mc_align(u_long128 high, u_long128 low, int bytes)
{
    u_long128 result;

    __asm__("mtsab %3,0\n\tqfsrv %0,%1,%2" : "=r"(result) : "r"(high), "r"(low), "r"(bytes));
    return result;
}

static inline u_long128 mc_lowbytes(u_long128 value)
{
    u_long128 result;

    __asm__("pextlb %0,$0,%1" : "=r"(result) : "r"(value));
    return result;
}

static inline u_long128 mc_highbytes(u_long128 value)
{
    u_long128 result;

    __asm__("pextub %0,$0,%1" : "=r"(result) : "r"(value));
    return result;
}

static inline u_long128 mc_one(void)
{
    u_long128 result;

    __asm__("pnor %0,$0,$0\n\tpsrlh %0,%0,15" : "=r"(result));
    return result;
}

static inline u_long128 mc_positive(u_long128 value)
{
    u_long128 result;

    __asm__("pcgth %0,%1,$0\n\tpsrlh %0,%0,15" : "=r"(result) : "r"(value));
    return result;
}

static inline u_long128 mc_half(u_long128 value)
{
    u_long128 result;

    __asm__("psrlh %0,%1,1" : "=r"(result) : "r"(value));
    return result;
}

static inline u_long128 mc_quarter(u_long128 value)
{
    u_long128 result;

    __asm__("psrlh %0,%1,2" : "=r"(result) : "r"(value));
    return result;
}

#ifdef NON_MATCHING
static int _motionComp0(MpegDecoder* dec, int mba, int inc, int mb_type, int motion_type, int PMV[2][2][2], int mv_field_sel[2][2], int* dmvector)
{
    int col = mba % dec->mbWidth;
    int row = mba / dec->mbWidth;
    int x = col * 16;
    int y = row * 16;
    int intra = mb_type & 1;

    if (intra) {
        while ((REG32(0x1000D400) >> 8) & 1) {
        }
        dec->mbcont[dec->mbcont_index].busy = 0;
    }
    else {
        if ((unsigned int)(motion_type - 1) >= 3) {
            _Error1(dec, "Invalid modion type -- ignored(%d)", motion_type);
            dec->isError = 1;
            return 0;
        }
        _getAllRefs(dec, x, y, mb_type, motion_type, PMV, mv_field_sel, dmvector);
        while ((REG32(0x1000D400) >> 8) & 1) {
        }
        dmaRefImage(dec);
        dec->mbcont[dec->mbcont_index].busy = 1;
    }
    if (inc == 1 && (mb_type & 2)) {
        dec->mbcont[dec->mbcont_index].coded = inc;
    }
    else {
        dec->mbcont[dec->mbcont_index].coded = 0;
    }
    dec->mbcont[dec->mbcont_index].intra = intra;
    if (dec->picture_structure == 3) {
        RefImage* p = dec->curFrame;
        dec->mbcont[dec->mbcont_index].dst = (void*)(p->addr + (col * p->mbHeight + row) * 0x180);
    }
    else {
        RefImage* p = dec->picture_structure == 2 ? dec->curBot : dec->curTop;
        dec->mbcont[dec->mbcont_index].dst = (void*)(p->addr + (col * p->mbHeight + row) * 0x180);
    }
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _motionComp0);
#endif

#ifdef NON_MATCHING
void _getAllRefs(MpegDecoder* dec, int x, int y, int mbflags, int motion_type, int PMV[2][2][2], int mv_field_sel[2][2], int* dmvector)
{
    int DMV[4];
    RefImage* fields[2][2];
    int fld = 1;
    int avg = 0;

    dec->mbcont[dec->mbcont_index].count = 0;
    if ((mbflags & 8) || dec->picture_coding_type == 2) {
        if (dec->picture_structure == 3) {
            if (motion_type == 2 || (mbflags & 8) == 0) {
                _getRef0(dec, dec->forwFrame, 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            }
            else if (motion_type == 1) {
                _getRef0(dec, dec->forwFrame, mv_field_sel[0][0], 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld, 0);
                _getRef0(dec, dec->forwFrame, mv_field_sel[1][0], 1, 0, 8, x, y, PMV[1][0][0], PMV[1][0][1] >> 1, fld, 0);
            }
            else if (motion_type == 3) {
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1] >> 1);
                _getRef0(dec, dec->forwFrame, 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld, 0);
                _getRef0(dec, dec->forwFrame, 1, 0, 0, 8, x, y, DMV[0], DMV[1], fld, 1);
                _getRef0(dec, dec->forwFrame, 1, 1, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1] >> 1, fld, 0);
                _getRef0(dec, dec->forwFrame, 0, 1, 0, 8, x, y, DMV[2], DMV[3], fld, 1);
            }
            else {
                _Error1(dec, "(a) invalid motion_type(%d)-0", motion_type);
            }
        }
        else {
            int sel;

            fields[0][0] = dec->forwTop;
            fields[0][1] = dec->forwBot;
            fields[1][0] = dec->backTop;
            fields[1][1] = dec->backBot;

            fld = dec->picture_structure == 2;
            if (dec->picture_coding_type == 2 && dec->isSecondField != 0 && fld != mv_field_sel[0][0]) {
                sel = 1;
            }
            else {
                sel = 0;
            }
            if (motion_type == 1 || (mbflags & 8) == 0) {
                _getRef0(dec, fields[sel][mv_field_sel[0][0]], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
            }
            else if (motion_type == 2) {
                _getRef0(dec, fields[sel][mv_field_sel[0][0]], 0, 0, 0, 8, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                sel = 0;
                if (dec->picture_coding_type == motion_type && dec->isSecondField != 0 && fld != mv_field_sel[1][0]) {
                    sel = 1;
                }
                _getRef0(dec, fields[sel][mv_field_sel[1][0]], 0, 0, 8, 8, x, y, PMV[1][0][0], PMV[1][0][1], 0, 0);
            }
            else if (motion_type == 3) {
                sel = 0;
                if (dec->isSecondField != 0) {
                    sel = 1;
                }
                _dualPrimeVector(dec, DMV, dmvector, PMV[0][0][0], PMV[0][0][1]);
                _getRef0(dec, fields[0][fld], 0, 0, 0, 16, x, y, PMV[0][0][0], PMV[0][0][1], 0, 0);
                _getRef0(dec, fields[sel][fld ? 0 : 1], 0, 0, 0, 16, x, y, DMV[0], DMV[1], 0, 1);
            }
            else {
                _Error1(dec, "(b) invalid motion_type(%d)-1", motion_type);
            }
        }
        avg = 1;
    }
    if (mbflags & 4) {
        if (dec->picture_structure == 3) {

            int bfld = 1;

            if (motion_type == 2) {
                _getRef0(dec, dec->backFrame, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, avg);
            }
            else {
                _getRef0(dec, dec->backFrame, mv_field_sel[0][1], 0, 0, 8, x, y, PMV[0][1][0], PMV[0][1][1] >> 1, bfld, avg);
                _getRef0(dec, dec->backFrame, mv_field_sel[1][1], 1, 0, 8, x, y, PMV[1][1][0], PMV[1][1][1] >> 1, bfld, avg);
            }
        }
        else if (motion_type == 1) {
            _getRef0(dec, mv_field_sel[0][1] ? dec->backBot : dec->backTop, 0, 0, 0, 16, x, y, PMV[0][1][0], PMV[0][1][1], 0, avg);
        }
        else if (motion_type == 2) {
            _getRef0(dec, mv_field_sel[0][1] ? dec->backBot : dec->backTop, 0, 0, 0, 8, x, y, PMV[0][1][0], PMV[0][1][1], 0, avg);
            _getRef0(dec, mv_field_sel[1][1] ? dec->backBot : dec->backTop, 0, 0, 8, 8, x, y, PMV[1][1][0], PMV[1][1][1], 0, avg);
        }
        else {
            _Error1(dec, "(c) invalid motion_type(%d)-2", motion_type);
        }
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _getAllRefs);
#endif

#ifdef NON_MATCHING
void _getRef0(MpegDecoder* dec, RefImage* img, int lineOff, int predIdx, int yoff, int h, int x, int y, int mvx, int mvy, int fld, int avg)
{
    int n = dec->mbcont[dec->mbcont_index].count;
    MCRefDesc* luma = &dec->mbcont[dec->mbcont_index].luma[n];
    MCRefDesc* chroma = &dec->mbcont[dec->mbcont_index].chroma[n];
    int dst;
    int lumaCmd, chromaCmd;
    int ix, rx, ry, px, py, fy, blk, t, xh, yh;
    int cmvx, cmvy, cpx, cpy, cyoff, ch;
    int base, idx, lrow, lrow2, cbase, crow, crow2;

    ix = mvx >> 1;
    dst = dec->refBlockp;
    rx = ix + x;
    if (fld) {
        ry = (mvy >> 1) * 2 + lineOff + yoff + y;
    }
    else {
        ry = (mvy >> 1) + lineOff + yoff + y;
    }
    px = rx >> 4;
    py = ry >> 4;
    blk = px * img->mbHeight + py;
    fy = ry - py * 16;
    xh = mvx & 1;
    yh = mvy & 1;
    luma->xoff = rx - px * 16;
    luma->dst = (void*)(dst + (predIdx + yoff) * 32);
    if (yh) {
        if (fy + (h << fld) >= 16) {
            t = (16 >> fld) - (fy >> fld) - 1;
            luma->rows0 = t;
            luma->rows1 = h - t;
        }
        else {
            luma->rows0 = h;
            luma->rows1 = 0;
        }
    }
    else {
        if (fy + (h << fld) >= 17) {
            t = (16 >> fld) - (fy >> fld);
            luma->rows0 = t;
            luma->rows1 = h - t;
        }
        else {
            luma->rows0 = h;
            luma->rows1 = 0;
        }
    }
    base = dec->mbcont[dec->mbcont_index].refBuf + n * 0x600;
    lrow = fy * 16;
    luma->src0 = (void*)(base + lrow);
    lrow2 = lrow + 0x300;
    luma->src1 = (void*)(base + lrow2);
    luma->stride = 16 << fld;
    lumaCmd = (avg << 2) | (xh << 1) | yh;

    cmvx = mvx / 2;
    cmvy = mvy / 2;
    rx = (cmvx >> 1) + (x >> 1);
    cyoff = yoff >> 1;
    ch = h >> 1;
    if (fld) {
        ry = (cmvy >> 1) * 2 + lineOff + cyoff + (y >> 1);
    }
    else {
        ry = (cmvy >> 1) + lineOff + cyoff + (y >> 1);
    }
    cpx = rx >> 3;
    cpy = ry >> 3;
    fy = ry - cpy * 8;
    xh = cmvx & 1;
    yh = cmvy & 1;
    chroma->xoff = rx - cpx * 8;
    chroma->dst = (void*)(dst + 0x200 + (predIdx + cyoff) * 16);
    if (yh) {
        if (fy + (ch << fld) >= 8) {
            t = (8 >> fld) - (fy >> fld) - 1;
            chroma->rows0 = t;
            chroma->rows1 = ch - t;
        }
        else {
            chroma->rows0 = ch;
            chroma->rows1 = 0;
        }
    }
    else {
        if (fy + (ch << fld) >= 9) {
            t = (8 >> fld) - (fy >> fld);
            chroma->rows0 = t;
            chroma->rows1 = ch - t;
        }
        else {
            chroma->rows0 = ch;
            chroma->rows1 = 0;
        }
    }
    cbase = ((cpx - px) * 2 + (cpy - py)) * 0x180 + base;
    crow = fy * 8 + 0x100;
    crow2 = fy * 8 + 0x400;
    chroma->src0 = (void*)(cbase + crow);
    chroma->src1 = (void*)(cbase + crow2);
    chroma->stride = 8 << fld;
    chromaCmd = (avg << 2) | (xh << 1) | yh;

    idx = dec->mbcont_index;
    dec->mbcont[idx].srcAddr[0][n] = (void*)(img->addr + blk * 0x180);
    dec->mbcont[idx].srcAddr[1][n] = (void*)(img->addr + (blk + img->mbHeight) * 0x180);
    dec->mbcont[idx].lumaFn[n] = _rix[lumaCmd];
    dec->mbcont[idx].chromaFn[n] = _ri0[chromaCmd];
    dec->mbcont[idx].count += 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _getRef0);
#endif

#ifdef NON_MATCHING
static void _doMC(MpegDecoder* dec, int idx)
{
    int i;

    if (dec->mbcont[idx].busy != 0) {
        for (i = 0; i < dec->mbcont[idx].count; i++) {
            dec->mbcont[idx].lumaFn[i](&dec->mbcont[idx].luma[i]);
            dec->mbcont[idx].chromaFn[i](&dec->mbcont[idx].chroma[i]);
        }
    }
    if (dec->mbcont[idx].intra != 0 && dec->mbcont[idx].skip != 0) {
        _Error(dec, "intra && skip MB");
    }
    if (dec->mbcont[idx].intra != 0) {
        _copyRefImage(dec->mbcont[idx].dst, (void*)dec->mbcont[idx].ipuBuf);
    }
    else if (dec->mbcont[idx].skip != 0) {
        _copyRefImage(dec->mbcont[idx].dst, (void*)dec->refBlockp);
    }
    else {
        _copyAddRefImage(dec->mbcont[idx].dst, (void*)dec->refBlockp, (void*)dec->mbcont[idx].ipuBuf);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _doMC);
#endif

// The sixteen interpolation kernels are hand-written noreorder MMI assembly: fixed registers, trapping addi row counters and
// delay slots filled by hand. Each is one assembly statement; the compiler supplies only the return.
// Reference rows cross a macroblock boundary after rows0. Luma skips chroma
// bytes; chroma skips the rest of the block and processes Cb and Cr separately.
void _rix_000(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "sll $11,$12,1\n\t"
        "addiu $15,$0,-0x1\n\t"
        "mtsab $13,0x0\n"
        "0:\n"
        "lq $8,0x0($5)\n\t"
        "addi $7,$7,-0x1\n\t"
        "lq $9,0x0($6)\n\t"
        "addu $5,$5,$12\n\t"
        "qfsrv $10,$9,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "pextub $9,$0,$10\n\t"
        "sq $8,0x0($14)\n\t"
        "addu $6,$6,$12\n\t"
        "sq $9,0x10($14)\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$11\n\t"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$15,$7\n\t"
        "bnez $10,0b\n\t"
        "daddu $15,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15"
    );
}

void _ri0_000(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "sll $11,$12,1\n\t"
        "mtsab $13,0x0\n\t"
        "addiu $24,$0,-0x1\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "addiu $15,$0,-0x1\n"
        "1:\n"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "qfsrv $9,$8,$8\n\t"
        "pextlb $8,$0,$9\n\t"
        "sq $8,0x0($14)\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$12\n\t"
        "addu $14,$14,$11\n\t"
        "bgtz $7,1b\n\t"
        "addu $6,$6,$12\n\t"
        "addiu $5,$5,0x140\n\t"
        "addiu $6,$6,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$15,$7\n\t"
        "bnez $10,1b\n\t"
        "daddu $15,$0,$0\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "bnez $24,0b\n\t"
        "daddu $24,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24"
    );
}

void _rix_001(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $24,0x10(%0)\n\t"
        "lq $8,0x0($5)\n\t"
        "sll $12,$24,1\n\t"
        "lq $9,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $10,$9,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "addiu $11,$0,-0x1\n\t"
        "beqz $7,1f\n\t"
        "pextub $9,$0,$10\n"
        "0:\n"
        "addu $5,$5,$24\n\t"
        "addu $6,$6,$24\n\t"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "qfsrv $2,$15,$10\n\t"
        "pextlb $10,$0,$2\n\t"
        "addi $7,$7,-0x1\n\t"
        "pextub $15,$0,$2\n\t"
        "paddh $2,$8,$10\n\t"
        "paddh $3,$9,$15\n\t"
        "por $8,$10,$0\n\t"
        "por $9,$15,$0\n\t"
        "paddh $2,$2,$25\n\t"
        "paddh $3,$3,$25\n\t"
        "psrlh $2,$2,1\n\t"
        "psrlh $3,$3,1\n\t"
        "sq $2,0x0($14)\n\t"
        "sq $3,0x10($14)\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$12\n"
        "1:\n"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _ri0_001(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "addiu $11,$0,0x1\n\t"
        "sll $24,$12,1\n\t"
        "mtsab $13,0x0\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "qfsrv $8,$8,$8\n\t"
        "ori $11,$11,0x8000\n\t"
        "beqz $7,2f\n\t"
        "pextlb $15,$0,$8\n"
        "1:\n"
        "addu $5,$5,$12\n\t"
        "addu $6,$6,$12\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $10,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "paddh $9,$10,$15\n\t"
        "por $15,$10,$0\n\t"
        "paddh $10,$9,$25\n\t"
        "psrlh $10,$10,1\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$24\n"
        "2:\n"
        "psrah $10,$11,15\n\t"
        "addiu $5,$5,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "addiu $6,$6,0x140\n\t"
        "and $10,$10,$7\n\t"
        "bnez $10,1b\n\t"
        "andi $11,$11,0x7FFF\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "andi $10,$11,0x1\n\t"
        "bnez $10,0b\n\t"
        "andi $11,$11,0xFFFE\n\t"
        ".set reorder"
        : : "r"(desc) : "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _rix_010(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "lw $9,0x10(%0)\n\t"
        "sll $8,$9,1\n\t"
        "addiu $11,$0,-0x1\n"
        "0:\n"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $2,$15,$10\n\t"
        "qfsrv $3,$10,$15\n\t"
        "pextlb $10,$0,$2\n\t"
        "addi $7,$7,-0x1\n\t"
        "pextub $15,$0,$2\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $3,$3,$2\n\t"
        "pextlb $2,$0,$3\n\t"
        "pextub $3,$0,$3\n\t"
        "paddh $10,$10,$2\n\t"
        "paddh $15,$15,$3\n\t"
        "paddh $2,$10,$25\n\t"
        "paddh $3,$15,$25\n\t"
        "psrlh $2,$2,1\n\t"
        "psrlh $3,$3,1\n\t"
        "sq $2,0x0($14)\n\t"
        "sq $3,0x10($14)\n\t"
        "addu $5,$5,$9\n\t"
        "addu $6,$6,$9\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$8\n\t"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $12,$11,$7\n\t"
        "bnez $12,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _ri0_010(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "addiu $12,$0,-0x1\n\t"
        "lw $3,0x10(%0)\n\t"
        "sll $2,$3,1\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "addiu $11,$0,-0x1\n"
        "1:\n"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$3\n\t"
        "addu $6,$6,$3\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $10,$0,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "paddh $10,$9,$8\n\t"
        "paddh $10,$10,$25\n\t"
        "psrlh $10,$10,1\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$2\n\t"
        "addiu $5,$5,0x140\n\t"
        "addiu $6,$6,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,1b\n\t"
        "daddu $11,$0,$0\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "bnez $12,0b\n\t"
        "daddu $12,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$24", "$25"
    );
}

void _rix_011(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "psllh $25,$25,1\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "lq $8,0x0($5)\n\t"
        "lq $9,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $10,$9,$8\n\t"
        "qfsrv $15,$8,$9\n\t"
        "pextlb $8,$0,$10\n\t"
        "pextub $9,$0,$10\n\t"
        "addiu $11,$0,-0x1\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $15,$15,$10\n\t"
        "pextlb $10,$0,$15\n\t"
        "pextub $15,$0,$15\n\t"
        "paddh $8,$8,$10\n\t"
        "beqz $7,1f\n\t"
        "paddh $9,$9,$15\n"
        "0:\n"
        "addu $5,$5,$12\n\t"
        "addu $6,$6,$12\n\t"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $2,$15,$10\n\t"
        "qfsrv $3,$10,$15\n\t"
        "pextlb $10,$0,$2\n\t"
        "addi $7,$7,-0x1\n\t"
        "pextub $15,$0,$2\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $3,$3,$2\n\t"
        "pextlb $2,$0,$3\n\t"
        "pextub $3,$0,$3\n\t"
        "paddh $10,$10,$2\n\t"
        "paddh $15,$15,$3\n\t"
        "paddh $2,$8,$10\n\t"
        "paddh $3,$9,$15\n\t"
        "por $8,$10,$0\n\t"
        "por $9,$15,$0\n\t"
        "paddh $2,$2,$25\n\t"
        "paddh $3,$3,$25\n\t"
        "psrlh $2,$2,2\n\t"
        "psrlh $3,$3,2\n\t"
        "sq $2,0x0($14)\n\t"
        "sll $10,$12,1\n\t"
        "sq $3,0x10($14)\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$10\n"
        "1:\n"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _ri0_011(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "psllh $25,$25,1\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "addiu $11,$0,0x1\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addu $5,$5,$12\n\t"
        "ori $11,$11,0x8000\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $10,$0,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "beqz $7,2f\n\t"
        "paddh $15,$9,$8\n"
        "1:\n"
        "addu $6,$6,$12\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$12\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $10,$0,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "paddh $10,$9,$8\n\t"
        "paddh $9,$10,$15\n\t"
        "por $15,$10,$0\n\t"
        "paddh $10,$9,$25\n\t"
        "sll $8,$12,1\n\t"
        "psrlh $10,$10,2\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$8\n"
        "2:\n"
        "psrah $10,$11,15\n\t"
        "addiu $5,$5,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "addiu $6,$6,0x140\n\t"
        "and $10,$10,$7\n\t"
        "bnez $10,1b\n\t"
        "andi $11,$11,0x7FFF\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "andi $10,$11,0x1\n\t"
        "bnez $10,0b\n\t"
        "andi $11,$11,0xFFFE\n\t"
        ".set reorder"
        : : "r"(desc) : "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _rix_100(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $9,0x10(%0)\n\t"
        "sll $8,$9,1\n\t"
        "addiu $11,$0,-0x1\n\t"
        "mtsab $13,0x0\n"
        "0:\n"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "qfsrv $2,$15,$10\n\t"
        "pextlb $10,$0,$2\n\t"
        "pextub $15,$0,$2\n\t"
        "lq $2,0x0($14)\n\t"
        "lq $3,0x10($14)\n\t"
        "paddh $2,$2,$10\n\t"
        "paddh $3,$3,$15\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "paddh $10,$2,$25\n\t"
        "psrlh $2,$10,1\n\t"
        "paddh $10,$3,$25\n\t"
        "psrlh $3,$10,1\n\t"
        "sq $2,0x0($14)\n\t"
        "sq $3,0x10($14)\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$9\n\t"
        "addu $14,$14,$8\n\t"
        "bgtz $7,0b\n\t"
        "addu $6,$6,$9\n\t"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $12,$11,$7\n\t"
        "bnez $12,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$25"
    );
}

void _ri0_100(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "addiu $12,$0,-0x1\n\t"
        "lw $3,0x10(%0)\n\t"
        "sll $2,$3,1\n\t"
        "mtsab $13,0x0\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "addiu $11,$0,-0x1\n"
        "1:\n"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$3\n\t"
        "addu $6,$6,$3\n\t"
        "lq $8,0x0($14)\n\t"
        "paddh $10,$9,$8\n\t"
        "pcgth $9,$10,$0\n\t"
        "psrlh $9,$9,15\n\t"
        "paddh $10,$10,$9\n\t"
        "psrlh $10,$10,1\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$2\n\t"
        "addiu $5,$5,0x140\n\t"
        "addiu $6,$6,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,1b\n\t"
        "daddu $11,$0,$0\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "bnez $12,0b\n\t"
        "daddu $12,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14"
    );
}

// This kernel always biases the low eight lanes; the high lanes use a
// signed-positive bias. The distinction is retained for packed halfwords.
void _rix_101(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "lq $8,0x0($5)\n\t"
        "lq $9,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $10,$9,$8\n\t"
        "sll $24,$12,1\n\t"
        "pextlb $8,$0,$10\n\t"
        "addiu $11,$0,-0x1\n\t"
        "beqz $7,1f\n\t"
        "pextub $9,$0,$10\n"
        "0:\n"
        "addu $5,$5,$12\n\t"
        "addu $6,$6,$12\n\t"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "qfsrv $2,$15,$10\n\t"
        "pextlb $10,$0,$2\n\t"
        "addi $7,$7,-0x1\n\t"
        "pextub $15,$0,$2\n\t"
        "paddh $2,$8,$10\n\t"
        "paddh $3,$9,$15\n\t"
        "por $8,$10,$0\n\t"
        "por $9,$15,$0\n\t"
        "paddh $2,$2,$25\n\t"
        "paddh $3,$3,$25\n\t"
        "psrlh $2,$2,1\n\t"
        "psrlh $3,$3,1\n\t"
        "lq $10,0x0($14)\n\t"
        "lq $15,0x10($14)\n\t"
        "paddh $2,$2,$10\n\t"
        "paddh $3,$3,$15\n\t"
        "paddh $10,$2,$25\n\t"
        "psrlh $2,$10,1\n\t"
        "pcgth $10,$3,$0\n\t"
        "psrlh $10,$10,15\n\t"
        "paddh $10,$3,$10\n\t"
        "psrlh $3,$10,1\n\t"
        "sq $2,0x0($14)\n\t"
        "sq $3,0x10($14)\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$24\n"
        "1:\n"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _ri0_101(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "addiu $11,$0,0x1\n\t"
        "sll $24,$12,1\n\t"
        "mtsab $13,0x0\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "qfsrv $8,$8,$8\n\t"
        "ori $11,$11,0x8000\n\t"
        "beqz $7,2f\n\t"
        "pextlb $15,$0,$8\n"
        "1:\n"
        "addu $5,$5,$12\n\t"
        "addu $6,$6,$12\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $10,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "paddh $9,$10,$15\n\t"
        "por $15,$10,$0\n\t"
        "paddh $10,$9,$25\n\t"
        "psrlh $10,$10,1\n\t"
        "lq $8,0x0($14)\n\t"
        "paddh $10,$10,$8\n\t"
        "pcgth $9,$10,$0\n\t"
        "psrlh $9,$9,15\n\t"
        "paddh $10,$10,$9\n\t"
        "psrlh $10,$10,1\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$24\n"
        "2:\n"
        "psrah $10,$11,15\n\t"
        "addiu $5,$5,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "addiu $6,$6,0x140\n\t"
        "and $10,$10,$7\n\t"
        "bnez $10,1b\n\t"
        "andi $11,$11,0x7FFF\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "andi $10,$11,0x1\n\t"
        "bnez $10,0b\n\t"
        "andi $11,$11,0xFFFE\n\t"
        ".set reorder"
        : : "r"(desc) : "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _rix_110(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "lw $9,0x10(%0)\n\t"
        "sll $8,$9,1\n\t"
        "addiu $11,$0,-0x1\n"
        "0:\n"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $2,$15,$10\n\t"
        "qfsrv $3,$10,$15\n\t"
        "pextlb $10,$0,$2\n\t"
        "addi $7,$7,-0x1\n\t"
        "pextub $15,$0,$2\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $3,$3,$2\n\t"
        "pextlb $2,$0,$3\n\t"
        "pextub $3,$0,$3\n\t"
        "paddh $10,$10,$2\n\t"
        "paddh $15,$15,$3\n\t"
        "paddh $2,$10,$25\n\t"
        "paddh $3,$15,$25\n\t"
        "psrlh $2,$2,1\n\t"
        "psrlh $3,$3,1\n\t"
        "lq $10,0x0($14)\n\t"
        "lq $15,0x10($14)\n\t"
        "paddh $2,$2,$10\n\t"
        "paddh $3,$3,$15\n\t"
        "paddh $10,$2,$25\n\t"
        "psrlh $2,$10,1\n\t"
        "pcgth $10,$3,$0\n\t"
        "psrlh $10,$10,15\n\t"
        "paddh $10,$3,$10\n\t"
        "psrlh $3,$10,1\n\t"
        "sq $2,0x0($14)\n\t"
        "sq $3,0x10($14)\n\t"
        "addu $5,$5,$9\n\t"
        "addu $6,$6,$9\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$8\n\t"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $12,$11,$7\n\t"
        "bnez $12,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _ri0_110(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "addiu $12,$0,-0x1\n\t"
        "lw $3,0x10(%0)\n\t"
        "sll $2,$3,1\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "addiu $11,$0,-0x1\n"
        "1:\n"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$3\n\t"
        "addu $6,$6,$3\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $10,$0,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "paddh $10,$9,$8\n\t"
        "paddh $10,$10,$25\n\t"
        "psrlh $10,$10,1\n\t"
        "lq $8,0x0($14)\n\t"
        "paddh $10,$10,$8\n\t"
        "pcgth $9,$10,$0\n\t"
        "psrlh $9,$9,15\n\t"
        "paddh $10,$10,$9\n\t"
        "psrlh $10,$10,1\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$2\n\t"
        "addiu $5,$5,0x140\n\t"
        "addiu $6,$6,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,1b\n\t"
        "daddu $11,$0,$0\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "bnez $12,0b\n\t"
        "daddu $12,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$24", "$25"
    );
}

void _rix_111(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "psllh $25,$25,1\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $7,0x8(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $24,0x10(%0)\n\t"
        "addiu $12,$0,0x1\n\t"
        "lq $8,0x0($5)\n\t"
        "lq $9,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $10,$9,$8\n\t"
        "qfsrv $15,$8,$9\n\t"
        "pextlb $8,$0,$10\n\t"
        "pextub $9,$0,$10\n\t"
        "addiu $11,$0,-0x1\n\t"
        "mtsab $12,0x0\n\t"
        "qfsrv $15,$15,$10\n\t"
        "pextlb $10,$0,$15\n\t"
        "pextub $15,$0,$15\n\t"
        "paddh $8,$8,$10\n\t"
        "beqz $7,1f\n\t"
        "paddh $9,$9,$15\n"
        "0:\n"
        "addu $5,$5,$24\n\t"
        "addu $6,$6,$24\n\t"
        "lq $10,0x0($5)\n\t"
        "lq $15,0x0($6)\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $2,$15,$10\n\t"
        "qfsrv $3,$10,$15\n\t"
        "pextlb $10,$0,$2\n\t"
        "addi $7,$7,-0x1\n\t"
        "pextub $15,$0,$2\n\t"
        "mtsab $12,0x0\n\t"
        "qfsrv $3,$3,$2\n\t"
        "pextlb $2,$0,$3\n\t"
        "pextub $3,$0,$3\n\t"
        "paddh $10,$10,$2\n\t"
        "paddh $15,$15,$3\n\t"
        "paddh $2,$8,$10\n\t"
        "paddh $3,$9,$15\n\t"
        "por $8,$10,$0\n\t"
        "por $9,$15,$0\n\t"
        "paddh $2,$2,$25\n\t"
        "paddh $3,$3,$25\n\t"
        "psrlh $2,$2,2\n\t"
        "psrlh $3,$3,2\n\t"
        "lq $10,0x0($14)\n\t"
        "lq $15,0x10($14)\n\t"
        "paddh $2,$2,$10\n\t"
        "paddh $3,$3,$15\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "paddh $10,$2,$25\n\t"
        "psrlh $2,$10,1\n\t"
        "paddh $10,$3,$25\n\t"
        "psrlh $3,$10,1\n\t"
        "sq $2,0x0($14)\n\t"
        "sll $10,$24,1\n\t"
        "sq $3,0x10($14)\n\t"
        "bgtz $7,0b\n\t"
        "addu $14,$14,$10\n"
        "1:\n"
        "addiu $5,$5,0x80\n\t"
        "addiu $6,$6,0x80\n\t"
        "lw $7,0xC(%0)\n\t"
        "and $10,$11,$7\n\t"
        "bnez $10,0b\n\t"
        "daddu $11,$0,$0\n\t"
        ".set reorder"
        : : "r"(desc) : "$2", "$3", "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

void _ri0_111(MCRefDesc* desc)
{
    __asm__ volatile(
        ".set noreorder\n\t"
        "pnor $25,$0,$0\n\t"
        "psrlh $25,$25,15\n\t"
        "psllh $25,$25,1\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "lw $13,0x4(%0)\n\t"
        "lw $12,0x10(%0)\n\t"
        "addiu $24,$0,0x1\n\t"
        "addiu $11,$0,0x1\n"
        "0:\n"
        "lw $7,0x8(%0)\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addu $5,$5,$12\n\t"
        "ori $11,$11,0x8000\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $10,$0,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "beqz $7,2f\n\t"
        "paddh $15,$9,$8\n"
        "1:\n"
        "addu $6,$6,$12\n\t"
        "ld $8,0x0($5)\n\t"
        "ld $9,0x0($6)\n\t"
        "pcpyld $8,$9,$8\n\t"
        "mtsab $13,0x0\n\t"
        "qfsrv $8,$8,$8\n\t"
        "pextlb $9,$0,$8\n\t"
        "addi $7,$7,-0x1\n\t"
        "addu $5,$5,$12\n\t"
        "mtsab $24,0x0\n\t"
        "qfsrv $10,$0,$8\n\t"
        "pextlb $8,$0,$10\n\t"
        "paddh $10,$9,$8\n\t"
        "paddh $9,$10,$15\n\t"
        "por $15,$10,$0\n\t"
        "paddh $10,$9,$25\n\t"
        "psrlh $10,$10,2\n\t"
        "lq $8,0x0($14)\n\t"
        "paddh $10,$10,$8\n\t"
        "pcgth $9,$10,$0\n\t"
        "psrlh $9,$9,15\n\t"
        "paddh $10,$10,$9\n\t"
        "sll $8,$12,1\n\t"
        "psrlh $10,$10,1\n\t"
        "sq $10,0x0($14)\n\t"
        "bgtz $7,1b\n\t"
        "addu $14,$14,$8\n"
        "2:\n"
        "psrah $10,$11,15\n\t"
        "addiu $5,$5,0x140\n\t"
        "lw $7,0xC(%0)\n\t"
        "addiu $6,$6,0x140\n\t"
        "and $10,$10,$7\n\t"
        "bnez $10,1b\n\t"
        "andi $11,$11,0x7FFF\n\t"
        "lw $5,0x14(%0)\n\t"
        "lw $6,0x18(%0)\n\t"
        "lw $14,0x0(%0)\n\t"
        "addiu $5,$5,0x40\n\t"
        "addiu $6,$6,0x40\n\t"
        "addiu $14,$14,0x80\n\t"
        "andi $10,$11,0x1\n\t"
        "bnez $10,0b\n\t"
        "andi $11,$11,0xFFFE\n\t"
        ".set reorder"
        : : "r"(desc) : "$5", "$6", "$7", "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "$24", "$25"
    );
}

#ifdef NON_MATCHING
void _copyAddRefImage(void* dst, void* ref, void* diff)
{
    u_long128* out = dst;
    const u_long128* prediction = ref;
    const u_long128* residual = diff;
    u_long128 maxval = *(const u_long128*)_maxval;
    u_long128 low, high;
    int n = 24;

    do {
        low = mc_clip(mc_addh(prediction[0], residual[0]), maxval);
        high = mc_clip(mc_addh(prediction[1], residual[1]), maxval);
        *out++ = mc_packb(high, low);
        prediction += 2;
        residual += 2;
    } while (--n);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _copyAddRefImage);
#endif

#ifdef NON_MATCHING
void _copyRefImage(void* dst, void* src)
{
    u_long128* out = dst;
    const u_long128* samples = src;
    u_long128 maxval = *(const u_long128*)_maxval;
    u_long128 low, high;
    int n = 24;

    do {
        low = mc_clip(samples[0], maxval);
        high = mc_clip(samples[1], maxval);
        *out++ = mc_packb(high, low);
        samples += 2;
    } while (--n);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _copyRefImage);
#endif

void _ipuSetMPEG1(int on)
{
    REG32(0x10002010) = (REG32(0x10002010) & 0xFF7FFFFF) | (on << 23);
}

#ifdef NON_MATCHING
int _waitBdecOut(MpegDecoder* dec)
{
    sceMpegCbData a, b;
    int ret = 1;
    int bp;
    long long top;

    _waitIpuIdle(dec);
    while (REG32(0x1000B020) != 0 && (REG32(0x10002010) & 0x4000) == 0) {
        if (REG32(0x1000B420) == 0 && (REG32(0x1000B400) & 0x100) == 0) {
            a.type = sceMpegCbNodata;
            _dispatchMpegCallback(dec->mpeg, &a);
        }
    }
    top = REG64(0x10002030);
    bp = REG32(0x10002020);
    dec->top32 = top;
    if (top < 0) {
        dec->top32len = (bp & 0x1F) != 0 ? 32 - (bp & 0x1F) : 0;
    }
    else {
        dec->top32len = 32;
    }
    if ((REG32(0x10002010) & 0x4000) != 0) {
        ret = 0;
        _Error(dec, "Error code detected(BDEC)");
        b.type = sceMpegCbStopDMA;
        _dispatchMpegCallback(dec->mpeg, &b);
        REG32(0x10002010) = 0x40000000;
        b.type = sceMpegCbRestartDMA;
        _dispatchMpegCallback(dec->mpeg, &b);
        DIntr();
        REG32(0x1000F590) = REG32(0x1000F520) | 0x10000;
        REG32(0x1000B000) = 0;
        REG32(0x1000F590) = REG32(0x1000F520) & 0xFFFEFFFF;
        EIntr();
        REG32(0x1000B020) = 0;
    }
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _waitBdecOut);
#endif

int _dmVector(MpegDecoder* dec)
{
    return _ipuVdec(dec, 3);
}

void _dualPrimeVector(MpegDecoder* dec, int* DMV, int* dmvector, int mvx, int mvy)
{
    int vec;
    int ps;

    if (dec->picture_structure == 3) {
        if (dec->top_field_first != 0) {
            DMV[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[2] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[3] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
        else {
            DMV[0] = ((3 * mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[1] = ((3 * mvy + (mvy > 0)) >> 1) + dmvector[1] - 1;
            DMV[2] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
            DMV[3] = ((mvy + (mvy > 0)) >> 1) + dmvector[1] + 1;
        }
    }
    else {
        DMV[0] = ((mvx + (mvx > 0)) >> 1) + dmvector[0];
        vec = ((mvy + (mvy > 0)) >> 1) + dmvector[1];
        DMV[1] = vec;
        ps = dec->picture_structure;
        if (ps == 1) {
            DMV[1] = vec - 1;
        }
        else {
            DMV[1] = vec + 1;
        }
    }
}

#ifdef NON_MATCHING
int _mbAddressIncrement(MpegDecoder* dec)
{
    int cont;
    int sum;
    unsigned int v;

    sum = 0;
    do {
        v = _ipuVdec(dec, 0);
        switch (v) {
        case 0x22:
            cont = 1;
            break;
        case 0x23:
            cont = 1;
            sum += 0x21;
            break;
        case 0: {
            int r = _peepBit(dec, 0xB);
            if ((dec->isMpeg2 != 0) && (r == 0xF)) {
                _flushBuf(dec, 0xB);
                cont = 1;
            }
            else {
                _Error1(dec, "Invalid macroblock_address_increment code(0x%08x)", v);
                dec->isError = 1;
                return 1;
            }
        } break;
        default:
            sum += v;
            cont = 0;
            break;
        }
    } while (cont);
    return sum;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _mbAddressIncrement);
#endif

#ifdef NON_MATCHING
int _pictureData0(MpegDecoder* dec)
{
    int n = dec->mbWidth * dec->mbHeight;
    int r;

    dec->mbcont_index = 0;
    dec->mbcont_aux = 0;
    if (dec->picture_structure != 3) {
        n = n >> 1;
    }
    do {
        r = _slice0(dec, n);
    } while (r == 1 || r == 3);
    _waitIpuIdle(dec);
    if (_waitBdecOut(dec) == 0) {
        r = 2;
    }
    while (((REG32(0x1000D400)) >> 8) & 1) {
    }
    if (r == 0) {
        _doMC(dec, dec->mbcont_index == 0);
    }
    if (r == 1 || r == 2) {
        _Error(dec, "= Skip to the next picture =");
    }
    return r == 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _pictureData0);
#endif

#ifdef NON_MATCHING
static int _sliceA0(MpegDecoder* dec, int total, int* mba, int* inc, int PMV[2][2][2])
{
    int id;
    int m;
    int n;

    dec->isError = 0;
    _nextStartCode(dec);
    id = _peepBit(dec, 0x20);
    if ((unsigned int)(id - 0x101) >= 0xAF) {
        _Error1(dec, "slice_start_code(0x%08x) out of range", id);
        return 2;
    }
    _flushBuf(dec, 0x20);
    m = _sliceB(dec);
    n = _mbAddressIncrement(dec);
    *inc = n;
    if (dec->isError != 0) {
        _Error(dec, "_sliceA0(): error happens");
        return 1;
    }
    *mba = ((((m << 7) + (id & 0xFF)) - 1) * dec->mbWidth + n) - 1;
    *inc = 1;
    dec->sp_dcr = 1;
    PMV[1][0][1] = 0;
    PMV[1][0][0] = 0;
    PMV[0][0][1] = 0;
    PMV[0][0][0] = 0;
    PMV[1][1][1] = 0;
    PMV[1][1][0] = 0;
    PMV[0][1][1] = 0;
    PMV[0][1][0] = 0;
    return 0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _sliceA0);
#endif

#ifdef NON_MATCHING
static int _slice0(MpegDecoder* dec, int total)
{
    int PMV[2][2][2];
    int mv_field_sel[2][2];
    int dmvector[4];
    int mba;
    int n;
    int mb_type;
    int motion_type;
    int dct_type;
    int r;

    mba = 0;
    n = 0;
    r = _sliceA0(dec, total, &mba, &n, PMV);
    if (r != 0) {
        return r;
    }
    dec->isError = 0;
    for (;;) {
        if (mba >= total) {
            return 0;
        }
        dec->mbcont[dec->mbcont_index].skip = 0;
        if (_waitBdecOut(dec) == 0) {
            return 2;
        }
        if (n == 0) {
            if (_peepBit(dec, 0x17) == 0 || dec->isError != 0) {
                dec->isError = 0;
                return 3;
            }
            n = _mbAddressIncrement(dec);
            if (dec->isError != 0) {
                dec->isError = 0;
                return 1;
            }
        }
        if (mba >= total) {
            _Error(dec, "Too many macroblocks in picture");
            return 2;
        }
        if (n == 1) {
            if (_decMB0(dec, &mb_type, &motion_type, &dct_type, PMV, mv_field_sel, dmvector) == 0) {
                dec->isError = 0;
                return 1;
            }
        }
        else {
            if (_skipMB0(dec, PMV, &motion_type, mv_field_sel, &mb_type) == 0) {
                dec->isError = 0;
                return 2;
            }
        }
        if (_motionComp0(dec, mba, n, mb_type, motion_type, PMV, mv_field_sel, dmvector) == 0) {
            dec->isError = 0;
            return 2;
        }
        if (mba != 0) {
            _doMC(dec, dec->mbcont_index ^ 1);
        }
        mba = mba + 1;
        n = n - 1;
        dec->mbcont_index = dec->mbcont_index ^ 1;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _slice0);
#endif

#ifdef NON_MATCHING
static int _skipMB0(MpegDecoder* dec, int PMV[2][2][2], int* motion_type, int mv_field_sel[2][2], int* mb_type)
{
    int ret = 1;
    MCRecord* p;

    dec->sp_dcr = 1;
    p = &dec->mbcont[dec->mbcont_index];
    p->skip = 1;
    if (dec->picture_coding_type == 2) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
    }
    if (dec->picture_structure == 3) {
        motion_type[0] = 2;
    }
    else {
        motion_type[0] = 1;
        mv_field_sel[0][0] = mv_field_sel[0][1] = dec->picture_structure == 2;
    }
    if (dec->picture_coding_type == 1) {
        _Error(dec, "skiped macroblock in I picure is not allowed");
        ret = 0;
    }
    mb_type[0] = mb_type[0] & ~1;
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _skipMB0);
#endif

#ifdef NON_MATCHING
static int _decMB0(MpegDecoder* dec, int* mb_type, int* motion_type, int* dct_type, int PMV[2][2][2], int mv_field_sel[2][2], int* dmvector)
{
    int mv_count;
    int mv_format;
    int dmv;
    int mvscale;
    MCRecord* p;
    int cmd;
    int cmd2;

    REG32(0x10002010) = (REG32(0x10002010) & 0xF8FFFFFF) | (dec->picture_coding_type << 24);
    mb_type[0] = _ipuVdec(dec, 1);
    if (mb_type[0] == 0) {
        _Error(dec, "Invalid macroblock_type code: 0");
        dec->isError = 1;
        return 0;
    }
    if (mb_type[0] & 0xC) {
        if (dec->picture_structure == 3 && dec->frame_pred_frame_dct != 0) {
            motion_type[0] = 2;
        }
        else {
            motion_type[0] = _nextBit(dec, 2);
        }
    }
    else if ((mb_type[0] & 1) && dec->concealment_motion_vectors != 0) {
        motion_type[0] = dec->picture_structure == 3 ? 2 : 1;
    }
    if (dec->picture_structure == 3) {
        mv_count = motion_type[0] == 1 ? 2 : 1;
        mv_format = motion_type[0] == 2;
    }
    else {
        mv_count = motion_type[0] == 2 ? 2 : 1;
        mv_format = 0;
    }
    dmv = motion_type[0] == 3;
    mvscale = 0;
    if (mv_format == 0) {
        mvscale = dec->picture_structure == 3;
    }
    dct_type[0] = dec->picture_structure == 3 && dec->frame_pred_frame_dct == 0 && (mb_type[0] & 3) != 0 ? _nextBit(dec, 1) : 0;
    if (mb_type[0] & 0x10) {
        dec->qscqsc = _nextBit(dec, 5);
    }
    if ((mb_type[0] & 8) || ((mb_type[0] & 1) && dec->concealment_motion_vectors != 0)) {
        if (dec->isMpeg2) {
            _motionVectors(dec, PMV, dmvector, mv_field_sel, 0, mv_count, mv_format, dec->f_code[0][0] - 1, dec->f_code[0][1] - 1, dmv, mvscale);
        }
        else {
            _motionVector(dec, PMV[0][0], dmvector, dec->forward_f_code - 1, dec->forward_f_code - 1, 0, 0, dec->full_pel_forward_vector);
        }
    }
    if (dec->isError) {
        return 0;
    }
    if (mb_type[0] & 4) {
        if (dec->isMpeg2) {
            _motionVectors(dec, PMV, dmvector, mv_field_sel, 1, mv_count, mv_format, dec->f_code[1][0] - 1, dec->f_code[1][1] - 1, 0, mvscale);
        }
        else {
            _motionVector(dec, PMV[0][1], dmvector, dec->backward_f_code - 1, dec->backward_f_code - 1, 0, 0, dec->full_pel_backward_vector);
        }
    }
    if (dec->isError) {
        return 0;
    }
    if ((mb_type[0] & 1) && dec->concealment_motion_vectors != 0) {
        _flushBuf(dec, 1);
    }
    if (mb_type[0] & 3) {
        p = &dec->mbcont[dec->mbcont_index];
        receiveDataFromIPU((void*)p->ipuBuf, 0x300);
        _waitIpuIdle(dec);
        cmd = ((mb_type[0] & 1) << 27) | (dec->qscqsc << 16);
        cmd2 = (dec->sp_dcr << 26) | 0x20000000;
        _sendIpuCommand(dec, cmd | cmd2 | (dct_type[0] << 25));
    }
    else {
        dec->mbcont[dec->mbcont_index].skip = 1;
    }
    dec->sp_dcr = 0;
    if (dec->isError) {
        return 0;
    }
    if ((mb_type[0] & 1) == 0) {
        dec->sp_dcr = 1;
    }
    if ((mb_type[0] & 1) && dec->concealment_motion_vectors == 0) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        PMV[0][1][0] = PMV[0][1][1] = PMV[1][1][0] = PMV[1][1][1] = 0;
    }
    if (dec->picture_coding_type == 2 && (mb_type[0] & 9) == 0) {
        PMV[0][0][0] = PMV[0][0][1] = PMV[1][0][0] = PMV[1][0][1] = 0;
        if (dec->picture_structure == 3) {
            motion_type[0] = 2;
        }
        else {
            motion_type[0] = 1;
            mv_field_sel[0][0] = dec->picture_structure == 2;
        }
    }
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _decMB0);
#endif

static void _decode_motion_vector(int* pred, int r_size, int motion_code, int motion_r, int full_pel)
{
    int lim = 16 << r_size;
    int vec = full_pel ? (*pred >> 1) : *pred;

    if (motion_code > 0) {
        vec += ((motion_code - 1) << r_size) + motion_r + 1;
        if (vec >= lim) {
            vec -= lim + lim;
        }
    }
    else if (motion_code < 0) {
        vec -= ((-motion_code - 1) << r_size) + motion_r + 1;
        if (vec < -lim) {
            vec += lim + lim;
        }
    }
    *pred = full_pel ? vec * 2 : vec;
}

void _motionVectors(
    MpegDecoder* dec,
    int PMV[2][2][2],
    int* dmvector,
    int mv_field_sel[2][2],
    int s,
    int mv_count,
    int mv_format,
    int h_r_size,
    int v_r_size,
    int dmv,
    int mvscale
)
{
    if (mv_count == 1) {
        if (mv_format == 0 && dmv == 0) {
            mv_field_sel[1][s] = mv_field_sel[0][s] = _nextBit(dec, 1);
        }
        _motionVector(dec, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        PMV[1][s][0] = PMV[0][s][0];
        PMV[1][s][1] = PMV[0][s][1];
    }
    else {
        mv_field_sel[0][s] = _nextBit(dec, 1);
        _motionVector(dec, PMV[0][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
        mv_field_sel[1][s] = _nextBit(dec, 1);
        _motionVector(dec, PMV[1][s], dmvector, h_r_size, v_r_size, dmv, mvscale, 0);
    }
}

#ifdef NON_MATCHING
void _motionVector(MpegDecoder* dec, int* PMV, int* dmvector, int h_r_size, int v_r_size, int dmv, int mvscale, int full_pel)
{
    int motion_code;
    int motion_r;

    motion_code = _ipuVdec(dec, 2);
    if (h_r_size == 0) {
        goto c1z;
    }
    if (motion_code == 0) {
        motion_r = 0;
        goto c1c;
    }
    motion_r = _nextBit(dec, h_r_size);
    goto c1c;
c1z:
    motion_r = 0;
c1c:
    _decode_motion_vector(&PMV[0], h_r_size, motion_code, motion_r, full_pel);
    if (dmv != 0) {
        dmvector[0] = _dmVector(dec);
    }
    motion_code = _ipuVdec(dec, 2);
    if (v_r_size == 0) {
        goto c2z;
    }
    if (motion_code == 0) {
        motion_r = 0;
        goto c2c;
    }
    motion_r = _nextBit(dec, v_r_size);
    goto c2c;
c2z:
    motion_r = 0;
c2c:
    if (mvscale != 0) {
        PMV[1] = PMV[1] >> 1;
    }
    _decode_motion_vector(&PMV[1], v_r_size, motion_code, motion_r, full_pel);
    if (mvscale != 0) {
        PMV[1] = PMV[1] * 2;
    }
    if (dmv != 0) {
        dmvector[1] = _dmVector(dec);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _motionVector);
#endif

void _sendIpuCommand(MpegDecoder* dec, unsigned int cmd)
{
    REG32(0x10002000) = cmd;
    dec->isTop32dirty = _isDirty[cmd >> 28];
}

void _waitIpuIdle(MpegDecoder* dec)
{
    int n = 0;

    while ((REG32(0x10002010) & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(dec->mpeg);
            n = 0;
        }
    }
}

long long _waitIpuIdle64(MpegDecoder* dec)
{
    long long v;
    int n = 0;

    while ((v = REG64(0x10002000)) < 0 && (REG32(0x10002010) & 0x4000) == 0) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(dec->mpeg);
            n = 0;
        }
    }
    return v;
}

#ifdef NON_MATCHING
int _ipuVdec(MpegDecoder* dec, int tbl)
{
    long long v;
    int cmd;
    int bp;
    long long top;
    int m = 0;
    int n = 0;

    while ((REG32(0x10002010) & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(dec->mpeg);
            n = 0;
        }
    }
    cmd = (tbl << 26) | 0x30000000;
    REG32(0x10002000) = cmd;
    dec->isTop32dirty = _isDirty[cmd >> 28];
    while ((v = REG64(0x10002000)) < 0) {
        if (m++ >= 5001) {
            _dispatchMpegCbNodata(dec->mpeg);
            m = 0;
        }
    }
    top = REG64(0x10002030);
    bp = REG32(0x10002020);
    dec->top32 = top;
    if (top < 0) {
        dec->top32len = (-(bp & 0x1F)) & 0x1F;
    }
    else {
        dec->top32len = 32;
    }
    dec->isError = ((int)v == 0);
    return (short)v;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _ipuVdec);
#endif

int _peepBit(MpegDecoder* dec, int bits)
{
    if (dec->isTop32dirty != 0 || dec->top32len < bits) {
        int n = 0;

        while ((REG32(0x10002010) & 0x80004000) == 0x80000000) {
            if (n++ >= 5001) {
                _dispatchMpegCbNodata(dec->mpeg);
                n = 0;
            }
        }
        REG32(0x10002000) = 0x40000000;
        dec->isTop32dirty = _isDirty[4];
        dec->top32 = _waitIpuIdle64(dec);
        dec->top32len = 32;
    }
    return (unsigned int)dec->top32 >> (32 - bits);
}

void _flushBuf(MpegDecoder* dec, int bits)
{
    int n = 0;
    int cmd;

    while ((REG32(0x10002010) & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(dec->mpeg);
            n = 0;
        }
    }
    cmd = bits | 0x40000000;
    REG32(0x10002000) = cmd;
    dec->isTop32dirty = _isDirty[(unsigned int)cmd >> 28];
    dec->top32 = _waitIpuIdle64(dec);
    dec->top32len = 32;
}

#ifdef NON_MATCHING
unsigned int _nextBit(MpegDecoder* dec, int bits)
{
    int n = 0;
    int cmd;
    unsigned int r;

    while ((REG32(0x10002010) & 0x80004000) == 0x80000000) {
        if (n++ >= 5001) {
            _dispatchMpegCbNodata(dec->mpeg);
            n = 0;
        }
    }
    if (dec->isTop32dirty != 0 || dec->top32len < bits) {
        REG32(0x10002000) = 0x40000000;
        dec->isTop32dirty = _isDirty[4];
        dec->top32 = _waitIpuIdle64(dec);
    }
    dec->top32len = 32;
    r = (unsigned int)dec->top32 >> (32 - bits);
    cmd = bits | 0x40000000;
    REG32(0x10002000) = cmd;
    dec->isTop32dirty = _isDirty[(unsigned int)cmd >> 28];
    dec->top32 = _waitIpuIdle64(dec);
    return r;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _nextBit);
#endif

void _nextStartCode(MpegDecoder* dec)
{
    int v;
    _waitIpuIdle(dec);
    v = (-(REG32(0x10002020) & 7)) & 7;
    if (v) {
        _flushBuf(dec, v);
    }
    while (_peepBit(dec, 0x18) != 1) {
        _flushBuf(dec, 8);
    }
}

int _sliceB(MpegDecoder* dec)
{
    dec->qscqsc = _nextBit(dec, 5);
    if (_nextBit(dec, 1) != 0) {
        _nextBit(dec, 1);
        _flushBuf(dec, 7);
        _extrainfo(dec);
    }
    return 0;
}

int _nextHeader(MpegDecoder* dec)
{
    sceMpegCbData buf;
    unsigned int code;

    for (;;) {
        _nextStartCode(dec);
        code = _nextBit(dec, 32);
        switch (code) {
        case 0x1B3:
            _sequenceHeader(dec);
            break;
        case 0x1B8:
            _groupOfPicturesHeader(dec);
            break;
        case 0x100:
            _pictureHeader(dec);
            buf.type = sceMpegCbTimeStamp;
            buf.ts.pts = -1;
            buf.ts.dts = -1;
            _dispatchMpegCallback(dec->mpeg, &buf);
            dec->headerPts = buf.ts.pts;
            dec->headerDts = buf.ts.dts;
            return dec->picture_coding_type;
        case 0x1B7:
            return 0;
        }
    }
}

void _pictureHeader(MpegDecoder* dec)
{
    int temporal_reference = _nextBit(dec, 10);
    dec->picture_coding_type = _nextBit(dec, 3);
    _nextBit(dec, 16);
    if (dec->picture_coding_type == 2 || dec->picture_coding_type == 3) {
        dec->full_pel_forward_vector = _nextBit(dec, 1);
        dec->forward_f_code = _nextBit(dec, 3);
    }
    if (dec->picture_coding_type == 3) {
        dec->full_pel_backward_vector = _nextBit(dec, 1);
        dec->backward_f_code = _nextBit(dec, 3);
    }
    _extrainfo(dec);
    _extensionAndUserData(dec);
    _updateTempTackData(dec, temporal_reference);
}

void _extensionAndUserData(MpegDecoder* dec)
{
    void (*extHandler[11])(MpegDecoder*) = { _unknown_extension,
                                             _sequenceExtension,
                                             _sequenceDisplayExtension,
                                             _quantMatrixExtension,
                                             _copyrightExtension,
                                             _sequenceScalableExtension,
                                             _unknown_extension,
                                             _pictureDisplayExtension,
                                             _pictureCodingExtension,
                                             _pictureSpatialScalableExtension,
                                             _pictureTemporalScalableExtension };
    int code;

    _nextStartCode(dec);
    while ((code = _peepBit(dec, 32)) == 0x1B5 || code == 0x1B2) {
        if (code == 0x1B5) {
            unsigned int id;

            _flushBuf(dec, 32);
            id = _nextBit(dec, 4);
            id = id > 10 ? 0 : id;
            extHandler[id](dec);
            _nextStartCode(dec);
        }
        else {
            _flushBuf(dec, 32);
            _nextStartCode(dec);
        }
    }
}

void _pictureCodingExtension(MpegDecoder* dec)
{
    int intra_dc_precision, q_scale_type, intra_vlc_format, alternate_scan;
    int composite_display_flag;

    dec->f_code[0][0] = _nextBit(dec, 4);
    dec->f_code[0][1] = _nextBit(dec, 4);
    dec->f_code[1][0] = _nextBit(dec, 4);
    dec->f_code[1][1] = _nextBit(dec, 4);
    intra_dc_precision = _nextBit(dec, 2);
    REG32(0x10002010) = (REG32(0x10002010) & 0xFFFCFFFF) | (intra_dc_precision << 16);
    dec->picture_structure = _nextBit(dec, 2);
    if (dec->picStructure == 0) {
        dec->picStructure = dec->picture_structure;
    }
    dec->top_field_first = _nextBit(dec, 1);
    dec->frame_pred_frame_dct = _nextBit(dec, 1);
    dec->concealment_motion_vectors = _nextBit(dec, 1);
    q_scale_type = _nextBit(dec, 1);
    REG32(0x10002010) = (REG32(0x10002010) & 0xFFBFFFFF) | (q_scale_type << 22);
    intra_vlc_format = _nextBit(dec, 1);
    REG32(0x10002010) = (REG32(0x10002010) & 0xFFDFFFFF) | (intra_vlc_format << 21);
    alternate_scan = _nextBit(dec, 1);
    REG32(0x10002010) = (REG32(0x10002010) & 0xFFEFFFFF) | (alternate_scan << 20);
    dec->repeat_first_field = _nextBit(dec, 1);
    _nextBit(dec, 1);
    dec->progressive_frame = _nextBit(dec, 1);
    composite_display_flag = _nextBit(dec, 1);
    if (composite_display_flag != 0) {
        _nextBit(dec, 1);
        _nextBit(dec, 3);
        _nextBit(dec, 1);
        _nextBit(dec, 7);
        _nextBit(dec, 8);
    }
}

void _extrainfo(MpegDecoder* dec)
{
    while (_nextBit(dec, 1) != 0) {
        _flushBuf(dec, 8);
    }
}

static void _updateTempTackData(MpegDecoder* dec, int temporal_reference)
{
    int wrapped = 0;
    int lastRef = 0;

    // This version initializes the tracking locals on each call.
    if (dec->picture_coding_type != 3 && temporal_reference != lastRef) {
        if (temporal_reference < lastRef && dec->tmpRefGOPreset == 0) {
            wrapped = 1;
        }
        dec->tmpRefGOPreset = 0;
        lastRef = temporal_reference;
    }
    dec->trFrameNumber = dec->tmpRefBase + temporal_reference;
    if (wrapped != 0 && lastRef >= temporal_reference) {
        dec->trFrameNumber = dec->tmpRefBase + temporal_reference + 0x400;
    }
    dec->trFrameNumberA = dec->trFrameNumberA < dec->trFrameNumber ? dec->trFrameNumber : dec->trFrameNumberA;
}

void _groupOfPicturesHeader(MpegDecoder* dec)
{
    dec->brokenLink = 0;
    dec->tmpRefBase = dec->trFrameNumberA + 1;
    dec->tmpRefGOPreset = 1;
    _nextBit(dec, 1);
    _nextBit(dec, 5);
    _nextBit(dec, 6);
    _nextBit(dec, 1);
    _nextBit(dec, 6);
    _nextBit(dec, 6);
    dec->closed_gop = _nextBit(dec, 1);
    dec->broken_link = _nextBit(dec, 1);
    _extensionAndUserData(dec);
}

void _quantMatrixExtension(MpegDecoder* dec)
{
    if ((dec->load_intra_quantiser_matrix = _nextBit(dec, 1)) != 0) {
        _waitIpuIdle(dec);
        _sendIpuCommand(dec, 0x50000000);
        _waitIpuIdle(dec);
    }
    if ((dec->load_non_intra_quantiser_matrix = _nextBit(dec, 1)) != 0) {
        _waitIpuIdle(dec);
        _sendIpuCommand(dec, 0x58000000);
        _waitIpuIdle(dec);
    }
    if (_nextBit(dec, 1) != 0) {
        _Error(dec, "load_chroma_intra_quantizer_matrix == 1");
    }
    if (_nextBit(dec, 1) != 0) {
        _Error(dec, "load_chroma_non_intra_quantizer_matrix == 1");
    }
}

void _pictureDisplayExtension(MpegDecoder* dec)
{
    int n;
    int i;

    if (dec->progressive_sequence != 0) {
        if (dec->repeat_first_field != 0) {
            n = dec->top_field_first != 0 ? 3 : 2;
        }
        else {
            n = 1;
        }
    }
    else {
        if (dec->picture_structure != 3) {
            n = 1;
        }
        else {
            n = dec->repeat_first_field != 0 ? 3 : 2;
        }
    }
    for (i = 0; i < n; i++) {
        dec->frame_center_horizontal_offset[i] = _nextBit(dec, 16);
        _nextBit(dec, 1);
        dec->frame_center_vertical_offset[i] = _nextBit(dec, 16);
        _nextBit(dec, 1);
    }
}

void _copyrightExtension(MpegDecoder* dec)
{
    _nextBit(dec, 1);
    _nextBit(dec, 8);
    _nextBit(dec, 1);

    _nextBit(dec, 7);
    _nextBit(dec, 1);
    _nextBit(dec, 20);
    _nextBit(dec, 1);
    _nextBit(dec, 22);
    _nextBit(dec, 1);
    _nextBit(dec, 22);
}

int _decPicture(MpegDecoder* dec)
{
    RefImage* p;
    int r;

    if (dec->picture_structure == 3 && dec->isSecondField != 0) {
        _Error(dec, "odd number of field pictures");
        dec->isSecondField = 0;
    }
    switch (dec->picture_structure) {
    case 3:
        p = dec->curFrame;
        break;
    case 1:
        p = dec->curTop;
        break;
    case 2:
        p = dec->curBot;
        break;
    default:
        p = dec->curFrame;
        _Error(dec, "unknown picture sutructure");
        break;
    }
    r = _pictureData0(dec);
    if (r != 0) {
        p->valid = 1;
    }
    return r;
}

void _outputFrame(MpegDecoder* dec, int frame, int refCount)
{
    MpegDecoder* p = dec;

    if (refCount != 0) {
        RefImage* top;
        RefImage* bot;

        if (dec->picture_structure == 3) {
            if (dec->picture_coding_type == 3) {
                top = dec->zFrame;
            }
            else {
                top = dec->forwFrame;
            }
            _dispRefImage(dec, top, frame - 1);
        }
        else {
            if (dec->picture_coding_type == 3) {
                top = dec->zTop;
                bot = dec->zBot;
            }
            else {
                top = dec->forwTop;
                bot = dec->forwBot;
            }
            _dispRefImageField(dec, top, bot, frame - 1);
        }
    }
    if (p->ptmState == 1) {
        p->ptmState = 2;
    }
}

#ifdef NON_MATCHING
int _updateRefImage(MpegDecoder* dec, int second)
{
    MpegDecoder* r = dec;
    RefImage* out = 0;
    int n = dec->picture_structure == 3 ? 2 : 4;
    int ret = 0;

    if (dec->picture_coding_type == 3) {
        dec->curFrame = dec->zFrame;
        dec->curTop = dec->zTop;
        dec->curBot = dec->zBot;
        if (r->iCount + r->pCount >= n) {
            r->brokenLink = 0;
            dec->broken_link = 0;
            dec->closed_gop = 0;
        }
        if ((r->brokenLink != 0 || dec->broken_link != 0) && dec->closed_gop == 0) {
            dec->forwFrame->valid = 0;
            dec->forwTop->valid = 0;
            dec->forwBot->valid = 0;
        }
        r->brokenLink = 0;
        dec->broken_link = 0;
        if (dec->picture_structure == 3) {
            if ((dec->forwFrame->valid == 1 || dec->closed_gop != 0) && dec->backFrame->valid == 1) {
                ret = 1;
            }
        }
        else {
            if (((dec->forwTop->valid == 1 && dec->forwBot->valid == 1) || dec->closed_gop != 0) && dec->backTop->valid == 1 && dec->backBot->valid == 1) {
                ret = 1;
            }
        }
    }
    else {
        if (second == 0) {
            RefImage* t;
            t = dec->forwFrame;
            dec->forwFrame = dec->backFrame;
            dec->backFrame = t;
            t = dec->forwTop;
            dec->forwTop = dec->backTop;
            dec->backTop = t;
            t = dec->forwBot;
            dec->forwBot = dec->backBot;
            dec->backBot = t;
        }
        dec->curFrame = dec->backFrame;
        dec->curTop = dec->backTop;
        dec->curBot = dec->backBot;
        if (dec->picture_structure == 3) {
            if (dec->picture_coding_type != 2 || dec->forwFrame->valid == 1) {
                ret = 1;
            }
        }
        else {
            RefImage* q = dec->picture_structure == 1 ? dec->backBot : dec->backTop;
            if (dec->picture_coding_type != 2 || (second != 0 && q->valid == 1) || (dec->forwTop->valid == 1 && dec->forwBot->valid == 1)) {
                ret = 1;
            }
        }
    }
    switch (dec->picture_structure) {
    case 3:
        out = dec->curFrame;
        break;
    case 1:
        out = dec->curTop;
        break;
    case 2:
        out = dec->curBot;
        break;
    }
    out->pts = dec->headerPts;
    out->dts = dec->headerDts;
    out->picture_coding_type = dec->picture_coding_type;
    out->picture_structure = dec->picture_structure;
    out->progressive_sequence = dec->progressive_sequence;
    out->progressive_frame = dec->progressive_frame;
    out->top_field_first = dec->top_field_first;
    out->repeat_first_field = dec->repeat_first_field;
    out->valid = 0;
    out->centerOffX[0] = dec->frame_center_horizontal_offset[0];
    out->centerOffX[1] = dec->frame_center_horizontal_offset[1];
    out->centerOffX[2] = dec->frame_center_horizontal_offset[2];
    out->centerOffY[0] = dec->frame_center_vertical_offset[0];
    out->centerOffY[1] = dec->frame_center_vertical_offset[1];
    out->centerOffY[2] = dec->frame_center_vertical_offset[2];
    out->display_horizontal_size = dec->display_horizontal_size;
    out->display_vertical_size = dec->display_vertical_size;
    return ret;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _updateRefImage);
#endif

static int _isOutSizeOK(MpegDecoder* dec, RefImage* p)
{
    MpegDecoder* c = dec;
    int h = c->buffHeight;
    int flag;
    if (h != 0) {
        flag = c->buffWidth >= p->width && h >= p->height;
    }
    else {
        flag = c->buffSize >= p->mbWidth * p->mbHeight;
    }
    if (flag == 0) {
        char buf[0x100];
        sprintf(buf, "Too small buffer size for %dx%d picture\n", p->width, p->height);
        _Error(dec, buf);
    }
    return flag;
}

#ifdef NON_MATCHING
void _cpr8(MpegDecoder* dec, RefImage* im)
{
    MpegDecoder* r = dec;
    int src = im->addr & 0x0FFFFFFF;
    int dst = r->imageBuff & 0x0FFFFFFF;
    int e;
    int sstride;
    int dstride;
    int qwc;
    int n;
    int i;
    int j;

    if (dec->picture_structure == 3 || r->buffHeight == 0) {
        e = r->buffHeight;
        sstride = im->mbHeight * 0x180;
        qwc = sstride >> 4;
        if (e != 0) {
            dstride = (e >> 4) * 0x180;
        }
        else {
            dstride = sstride;
        }
        n = 1;
    }
    else {
        e = r->buffHeight;
        sstride = (im->mbHeight >> 1) * 0x180;
        qwc = sstride >> 4;
        dstride = (e >> 4) * 0xC0;
        n = 2;
    }
    for (j = 0; j < n; j++) {
        int d = dst;

        for (i = 0; i < im->mbWidth; i++) {
            DIntr();
            REG32(0x1000D480) = 0;
            REG32(0x1000D410) = src;
            REG32(0x1000D420) = qwc;
            REG32(0x1000D400) = 0x101;
            EIntr();
            while (REG32(0x1000D400) & 0x100) {
            }
            DIntr();
            REG32(0x1000D080) = 0;
            REG32(0x1000D010) = d;
            REG32(0x1000D020) = qwc;
            REG32(0x1000D000) = 0x100;
            EIntr();
            while (REG32(0x1000D000) & 0x100) {
            }
            while (REG32(0x1000D020) != 0) {
            }
            d += dstride;
            src += sstride;
        }
        dst += r->buffSize * 0xC0;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", _cpr8);
#endif

static void _markOutput(MpegDecoder* dec)
{
    if (dec->outState != 2) {
        int v = dec->frame;
        dec->outState = 2;
        dec->frameBase = v;
    }
    dec->isOutputPicture = 1;
}

static void _getPtsDtsFlags(MpegDecoder* dec, RefImage* img, long* pts, long* dts, unsigned long* flags)
{
    MpegDecoder* s = dec;
    long t;
    int show;
    int last;
    int carry;

    if (s->usePtsGap != 0) {
        t = img->pts;
        if (t < 0 && (last = s->lastPts) >= 0) {
            show = (int)s->lastShow;
            carry = (int)((long long)(show & 1) * (s->ptsGap & 1) * (s->halfCount & 1));
            *pts = last + ((int)((s->ptsGap * show) >> 1) + carry);
            if ((long long)(show & 1) * (s->ptsGap & 1) != 0) {
                s->halfCount = s->halfCount + 1;
            }
        }
        else {
            *pts = t;
        }
    }
    else {
        *pts = img->pts;
    }
    if (s->ptmState == 2) {
        long v = s->ptm;

        if (v >= 0) {
            *pts = v;
            s->ptmState = 0;
            s->ptm = -1;
        }
    }
    *dts = img->dts;
    *flags = ((long long)img->progressive_sequence << 8) | ((long long)img->progressive_frame << 7) | ((long long)img->top_field_first << 6)
        | ((long long)img->repeat_first_field << 5) | ((long long)img->picture_structure << 3) | img->picture_coding_type;
}

void _dispRefImage(MpegDecoder* dec, RefImage* img, int frame)
{
    MpegDecoder* r = dec;

    _getPtsDtsFlags(dec, img, &dec->mpeg->pts, &dec->mpeg->dts, &dec->mpeg->flags);
    r->lastPts = dec->mpeg->pts;
    r->lastShow = _showCount[(int)(dec->mpeg->flags >> 5) & 0xF];
    r->dispWidth = img->display_horizontal_size;
    r->dispHeight = img->display_vertical_size;
    r->centerOffX[0] = img->centerOffX[0];
    r->centerOffX[1] = img->centerOffX[1];
    r->centerOffX[2] = img->centerOffX[2];
    r->centerOffY[0] = img->centerOffY[0];
    r->centerOffY[1] = img->centerOffY[1];
    r->centerOffY[2] = img->centerOffY[2];
    if (_isOutSizeOK(dec, img) != 0 && img->valid == 1) {
        if (r->csc != 0) {
            _csc_storeRefImage(dec, img);
        }
        else {
            _cpr8(dec, img);
        }
        _markOutput(dec);
    }
}

void _dispRefImageField(MpegDecoder* dec, RefImage* top, RefImage* bot, int frame)
{
    MpegDecoder* r = dec;
    RefImage* f;
    RefImage* s;
    int m = 0;

    if (dec->picture_structure == 2) {
        f = top;
        s = bot;
        m = 0x40;
    }
    else {
        f = bot;
        s = top;
    }
    _getPtsDtsFlags(dec, f, &dec->mpeg->pts, &dec->mpeg->dts, &dec->mpeg->flags);
    r->lastPts = dec->mpeg->pts;
    r->lastShow = 1;
    _getPtsDtsFlags(dec, s, &dec->mpeg->pts2nd, &dec->mpeg->dts2nd, &dec->mpeg->flags2nd);
    r->lastPts = dec->mpeg->pts2nd;
    r->lastShow = 1;
    dec->mpeg->flags |= m;
    dec->mpeg->flags2nd |= m;
    r->dispWidth = f->display_horizontal_size;
    r->dispHeight = f->display_vertical_size;
    r->centerOffX[0] = f->centerOffX[0];
    r->centerOffX[1] = s->centerOffX[1];
    r->centerOffY[0] = f->centerOffY[0];
    r->centerOffY[1] = s->centerOffY[1];
    if (_isOutSizeOK(dec, top) != 0 && top->valid == 1 && bot->valid == 1) {
        top->mbHeight = top->mbHeight * 2;
        if (r->csc != 0) {
            _csc_storeRefImage(dec, top);
        }
        else {
            _cpr8(dec, top);
        }
        top->mbHeight = top->mbHeight >> 1;
        _markOutput(dec);
    }
}

#ifdef NON_MATCHING
static void dmaRefImage(MpegDecoder* dec)
{
    static unsigned long long _sprtagdata[64] __attribute__((aligned(64)));
    unsigned long long* tag = (unsigned long long*)(((unsigned int)_sprtagdata & 0x0FFFFFFF) | 0x20000000);
    int cnt = dec->mbcont[dec->mbcont_index].count;
    int i;
    int id;

    for (i = 0; i < cnt; i++) {
        tag[0] = ((unsigned long long)((unsigned int)dec->mbcont[dec->mbcont_index].srcAddr[0][i] & 0x0FFFFFFF) << 32) | 0x30000030;
        id = i == cnt - 1 ? 0 : 3;
        tag[2] = ((unsigned long long)((unsigned int)dec->mbcont[dec->mbcont_index].srcAddr[1][i] & 0x0FFFFFFF) << 32) | ((unsigned long long)id << 28) | 0x30;
        tag += 4;
    }
    DIntr();
    __asm__ volatile("sync" : : : "memory");
    REG32(0x1000D480) = dec->mbcont[dec->mbcont_index].refBuf;
    REG32(0x1000D430) = (unsigned int)_sprtagdata;
    REG32(0x1000D420) = 0;
    REG32(0x1000D400) = 0x105;
    EIntr();
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/_motionComp0", dmaRefImage);
#endif

static void receiveDataFromIPU(void* dst, int size)
{
    DIntr();
    REG32(0x1000B010) = ((unsigned int)dst & 0x0FFFFFFF) | 0x80000000;
    REG32(0x1000B020) = size >> 4;
    REG32(0x1000B000) = 0x100;
    EIntr();
}
