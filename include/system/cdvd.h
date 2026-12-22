#line 2 "D:\\usr\\RpgUS\\prog\\system\\cdvd.h"
#ifndef CDVD_H
#define CDVD_H

#include "libcdvd.h"

class ccCdvd {
public:
    /* 0x00 */ sceCdRMode cdMode;
    /* 0x04 */ unsigned int sectNum;
    /* 0x08 */ unsigned int readlsn;
    /* 0x0C */ sceCdlFILE fpData;
    /* 0x30 */ sceCdlFILE fpSound;
#ifdef VERSION_KR
    /* 0x54 */ sceCdlFILE fpStream[7];
    /* 0x150 */ sceCdlFILE fpStreamP[7];
    /* 0x24C */ sceCdCLOCK clock;
#elif defined(VERSION_PAL)
    /* 0x54 */ sceCdlFILE fpStream[7];
    /* 0x150 */ sceCdCLOCK clock;
#else
    /* 0x54 */ sceCdlFILE fpStream[5];
    /* 0x108 */ sceCdlFILE fpStreamP[5];
    /* 0x1BC */ sceCdCLOCK clock;
#endif

    ccCdvd();

    void SetSpindle(int spindl)
    {
        cdMode.spindlctrl = spindl;
    }

    int Read2(unsigned int lsn, unsigned int sectSize, void* buf);
    int ReadSt(unsigned int sectSize, void* buf);
    void StStart(unsigned int lsn);
    void StInit();
}; /* size 0x1c4, JP 0x1C4, KR 0x254, PAL 0x158 */
#ifdef VERSION_KR
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x254 ? 1 : -1];
#elif defined(VERSION_PAL)
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x158 ? 1 : -1];
#else
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x1C4 ? 1 : -1];
#endif

extern ccCdvd* ccCd;

void ccCdInit();
void ccLoadModule(char* name, int args, char* argp);
int ccCdStRead(unsigned int sectSize, void* buf, unsigned int breath, unsigned int& readlsn, sceCdRMode& cdMode);

#endif
