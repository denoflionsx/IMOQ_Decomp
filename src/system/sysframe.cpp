// D:\usr\RpgUS\prog\system\sysframe.cpp
// GS local memory: texture buffer sizes and block/page addresses per pixel
// format, and the frame buffer's page table.

#include "cchalt.h"
#include "system/system.h"

// Pixel storage formats (the GS's PSM codes).
enum {
    PSMCT32 = 0x00,
    PSMCT24 = 0x01,
    PSMCT16 = 0x02,
    PSMCT16S = 0x0A,
    PSMT8 = 0x13,
    PSMT4 = 0x14,
    PSMT8H = 0x1B,
    PSMT4HL = 0x24,
    PSMT4HH = 0x2C,
    PSMZ32 = 0x30,
    PSMZ24 = 0x31,
    PSMZ16 = 0x32,
    PSMZ16S = 0x3A,
};

static short psmct32Tbl[4][8] = {
    { 0, 1, -1, 5, -1, -1, -1, 21 },
    { 2, 3, -1, 7, -1, -1, -1, 23 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { 10, 11, -1, 15, -1, -1, -1, 31 },
};

static short psmct16Tbl[8][4] = {
    { 0, 2, -1, 10 },
    { 1, 3, -1, 11 },
    { -1, -1, -1, -1 },
    { 5, 7, -1, 15 },
    { -1, -1, -1, -1 },
    { -1, -1, -1, -1 },
    { -1, -1, -1, -1 },
    { 21, 23, -1, 31 },
};

static short psmct16sTbl[8][4] = {
    { 0, 2, -1, 18 },
    { 1, 3, -1, 19 },
    { -1, -1, -1, -1 },
    { 9, 11, -1, 27 },
    { -1, -1, -1, -1 },
    { -1, -1, -1, -1 },
    { -1, -1, -1, -1 },
    { 13, 15, -1, 31 },
};

static short psmt8Tbl[4][8] = {
    { 0, 1, -1, 5, -1, -1, -1, 21 },
    { 2, 3, -1, 7, -1, -1, -1, 23 },
    { -1, -1, -1, -1, -1, -1, -1, -1 },
    { 10, 11, -1, 15, -1, -1, -1, 31 },
};

static short psmt4Tbl[8][4] = {
    { 0, 2, -1, 10 },
    { 1, 3, -1, 11 },
    { -1, -1, -1, -1 },
    { 5, 7, -1, 15 },
    { -1, -1, -1, -1 },
    { -1, -1, -1, -1 },
    { -1, -1, -1, -1 },
    { 21, 23, -1, 31 },
};

static const signed char BlockTbl_32[32] = {
    0x00, 0x01, 0x04, 0x05, 0x10, 0x11, 0x14, 0x15,
    0x02, 0x03, 0x06, 0x07, 0x12, 0x13, 0x16, 0x17,
    0x08, 0x09, 0x0C, 0x0D, 0x18, 0x19, 0x1C, 0x1D,
    0x0A, 0x0B, 0x0E, 0x0F, 0x1A, 0x1B, 0x1E, 0x1F,
};

static const signed char BlockTbl_z32[32] = {
    0x18, 0x19, 0x1C, 0x1D, 0x08, 0x09, 0x0C, 0x0D,
    0x1A, 0x1B, 0x1E, 0x1F, 0x0A, 0x0B, 0x0E, 0x0F,
    0x10, 0x11, 0x14, 0x15, 0x00, 0x01, 0x04, 0x05,
    0x13, 0x13, 0x16, 0x17, 0x02, 0x03, 0x06, 0x07,
};

static const signed char BlockTbl_16[32] = {
    0x00, 0x02, 0x08, 0x0A, 0x01, 0x03, 0x09, 0x0B,
    0x04, 0x06, 0x0C, 0x0E, 0x05, 0x07, 0x0D, 0x0F,
    0x10, 0x12, 0x18, 0x1A, 0x11, 0x13, 0x19, 0x1B,
    0x14, 0x16, 0x1C, 0x1E, 0x15, 0x17, 0x1D, 0x1F,
};

static const signed char BlockTbl_16S[32] = {
    0x00, 0x02, 0x10, 0x12, 0x01, 0x03, 0x11, 0x13,
    0x08, 0x0A, 0x18, 0x1A, 0x09, 0x0B, 0x19, 0x1B,
    0x04, 0x06, 0x14, 0x16, 0x05, 0x07, 0x15, 0x17,
    0x0C, 0x0E, 0x1C, 0x1E, 0x0D, 0x0F, 0x1D, 0x1F,
};

// The size of a w x h texture in 256-byte blocks.
int ccGetTexBuffSizeSub(unsigned char psm, unsigned short w, unsigned short h)
{
    int s;
    int p;

    switch (psm) {
    default:
        ccHalt();
    case PSMCT32:
        p = psmct32Tbl[((h - 1) & 31) / 8][((w - 1) & 63) / 8];
        s = ((w + 63) / 64) * ((h + 31) / 32);
        break;
    case PSMCT16:
        p = psmct16Tbl[((h - 1) & 63) / 8][((w - 1) & 63) / 16];
        s = ((w + 63) / 64) * ((h + 63) / 64);
        break;
    case PSMCT16S:
        p = psmct16sTbl[((h - 1) & 63) / 8][((w - 1) & 63) / 16];
        s = ((w + 63) / 64) * ((h + 63) / 64);
        break;
    case PSMT8:
        p = psmt8Tbl[((h - 1) & 63) / 16][((w - 1) & 127) / 16];
        s = ((w + 127) / 128) * ((h + 63) / 64);
        break;
    case PSMT4:
        p = psmt4Tbl[((h - 1) & 127) / 16][((w - 1) & 127) / 32];
        s = ((w + 127) / 128) * ((h + 127) / 128);
        break;
    }
    return p - 31 + s * 32;
}

// The size of a texture transfer in quadwords.
unsigned int ccGetTexTransSize(unsigned char psm, unsigned short w, unsigned short h)
{
    unsigned int bsize;

    switch (psm) {
    default:
        bsize = 32;
        break;
    case PSMCT16:
    case PSMCT16S:
    case PSMZ16:
    case PSMZ16S:
        bsize = 16;
        break;
    case PSMT8:
    case PSMT8H:
        bsize = 8;
        break;
    case PSMT4:
    case PSMT4HL:
    case PSMT4HH:
        bsize = 4;
        break;
    }
    return (w * h * bsize + 127) >> 7;
}

// A texture's buffer width in 64-pixel units.
unsigned short ccGetTexTransW(unsigned char psm, unsigned short w)
{
    switch (psm) {
    default:
        return (w + 63) >> 6;
    case PSMT8:
    case PSMT4:
        return ((w + 127) >> 7) * 2;
    }
}

ccFrameBuffer::ccFrameBuffer()
{
    int i;

    root.next = &free;
    root.back = 0;
    root.adrs = 0;
    root.size = 0;
    root.type = 1;
    free.next = 0;
    free.back = &root;
    free.adrs = 0;
    free.size = 0x4000;
    free.type = 0;
    page.next = 0;
    page.back = 0;
    page.adrs = 0;
    page.size = 0;
    page.type = 7;
    swapTblRoot = 0;
    bltGrpNum = 0;
    bltGrpTbl = 0;
    bltGrpChunkRoot = 0;
    for (i = 0; i < 0x200; i++) {
        fbPage[i].adrs = -1;
        fbPage[i].count = 0;
    }
}

// The block address of pixel (fx, fy) within its page.
signed short ccGetBuffAdrs(unsigned char type, short fx, short fy)
{
    const signed char* btbl;
    unsigned int dx;
    unsigned int dy;

    switch (type) {
    case PSMCT32:
    case PSMCT24:
        btbl = BlockTbl_32;
        dx = 8;
        dy = 8;
        break;
    case PSMZ32:
    case PSMZ24:
        btbl = BlockTbl_z32;
        dx = 8;
        dy = 8;
        break;
    case PSMCT16:
        btbl = BlockTbl_16;
        dx = 16;
        dy = 4;
        break;
    case PSMCT16S:
        btbl = BlockTbl_16S;
        dx = 16;
        dy = 4;
        break;
    case PSMT8:
        btbl = BlockTbl_32;
        dx = 8;
        dy = 8;
        break;
    case PSMT4:
        btbl = BlockTbl_16;
        dx = 16;
        dy = 4;
        break;
    default:
        ccHalt();
        break;
    }
    return (fy / 32 + fx / 64 * 32) * 32 + btbl[(fy % 32) / dy * (64 / dx) + (fx % 64) / dx];
}

// The page address of pixel (fx, fy).
signed short ccGetPageAdrs(unsigned char type, short fx, short fy)
{
    switch (type) {
    default:
        ccHalt();
        break;
    case PSMCT32:
    case PSMCT24:
    case PSMZ32:
    case PSMZ24:
    case PSMCT16:
    case PSMCT16S:
    case PSMT8:
    case PSMT4:
        break;
    }
    return fy / 32 + fx / 64 * 32;
}
