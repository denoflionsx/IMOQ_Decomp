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
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x54 */ sceCdlFILE fpStream[7];
#else
    /* 0x54 */ sceCdlFILE fpStream[6];
    /* 0x12C */ sceCdlFILE fpStreamP[6];
#endif
    /* 0x204, KR/PAL 0x150 */ sceCdCLOCK clock;

    ccCdvd();

    void SetSpindle(int spindl)
    {
        cdMode.spindlctrl = spindl;
    }

    int Read2(unsigned int lsn, unsigned int sectSize, void* buf);
    int ReadSt(unsigned int sectSize, void* buf);
    void StStart(unsigned int lsn);
    void StInit();
}; /* size 0x158, US 0x20c, JP 0x20C */
#if defined(VERSION_US) || defined(VERSION_JP)
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x20C ? 1 : -1];
#else
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x158 ? 1 : -1];
#endif

extern ccCdvd* ccCd;

void ccCdInit();
void ccLoadModule(char* name, int args, char* argp);
int ccCdStRead(unsigned int sectSize, void* buf, unsigned int breath, unsigned int& readlsn, sceCdRMode& cdMode);

#endif
