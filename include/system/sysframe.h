// GS local memory sizes and addresses (system/sysframe.cpp). The two
// transfer-size helpers are inline here for files compiled on their own
// (sysblt.cpp inlines them). sysframe.cpp defines SYSFRAME_OUT_OF_LINE and has
// the out-of-line definitions; in system.cpp's combined compile the files after
// it inline those.
#ifndef SYSFRAME_H
#define SYSFRAME_H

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

#ifdef SYSFRAME_OUT_OF_LINE
// sysframe.cpp's own out-of-line definitions.
unsigned int ccGetTexTransSize(unsigned char psm, unsigned short w, unsigned short h);
unsigned short ccGetTexTransW(unsigned char psm, unsigned short w);
#else
// The size of a texture transfer in quadwords.
inline unsigned int ccGetTexTransSize(unsigned char psm, unsigned short w, unsigned short h)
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
inline unsigned short ccGetTexTransW(unsigned char psm, unsigned short w)
{
    switch (psm) {
    default:
        return (w + 63) >> 6;
    case PSMT8:
    case PSMT4:
        return ((w + 127) >> 7) * 2;
    }
}
#endif

#endif
