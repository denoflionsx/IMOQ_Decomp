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
#ifdef VERSION_JP
    /* 0x54 */ sceCdlFILE fpStream[6];
    /* 0x12C */ sceCdlFILE fpStreamP[6];
    /* 0x204 */ sceCdCLOCK clock;
#elif defined(VERSION_US)
    // One more stream file per language; it only searches the English ones.
    /* 0x54 */ sceCdlFILE fpStream[7];
    /* 0x150 */ sceCdlFILE fpStreamP[8];
    /* 0x270 */ sceCdCLOCK clock;
#else
    /* 0x54 */ sceCdlFILE fpStream[7];
    /* 0x150 */ sceCdCLOCK clock;
#endif

    ccCdvd();

    void SetSpindle(int spindl)
    {
        cdMode.spindlctrl = spindl;
    }

    int Read2(unsigned int lsn, unsigned int sectSize, void* buf);
#ifdef VERSION_JP
    void* Read(char* fname, void* buf);
#else
    void* Read(char* fname, int);
#endif
    int ReadSt(unsigned int sectSize, void* buf);
    void StStart(unsigned int lsn);
    void StInit();
}; /* size 0x158, US 0x278, JP 0x20C */
#ifdef VERSION_JP
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x20C ? 1 : -1];
#elif defined(VERSION_US)
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x278 ? 1 : -1];
#else
typedef char check_size_ccCdvd[sizeof(ccCdvd) == 0x158 ? 1 : -1];
#endif

extern ccCdvd* ccCd;

void ccCdInit();
void ccLoadModule(char* name, int args, char* argp);
int ccCdStRead(unsigned int sectSize, void* buf, unsigned int breath, unsigned int& readlsn, sceCdRMode& cdMode);

#endif
