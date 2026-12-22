#line 2 "D:\\usr\\RpgUS\\prog\\system\\syspcm.h"
#ifndef SYSPCM_H
#define SYSPCM_H

#include "types.h"

class ccTscb;

// Ring of 256 1 KB blocks for the sound thread
class ccPcmSound {
public:
    /* 0x00 */ char* pcmBuff;
    /* 0x04 */ int pcmSema;
    /* 0x08 */ ccTscb* tscb;
    /* 0x0C */ signed short pcmBuffCnt; // Filled blocks
    /* 0x0E */ signed short pcmBuffWNum; // Next block to write
    /* 0x10 */ signed short pcmBuffRNum; // Next block to send
#ifndef VERSION_JP
    /* 0x12 */ volatile signed short pcmBuffCntNext; // Shared; written under DIntr/EIntr
#endif
    /* 0x14, JP 0x12 */ signed short pcmBuffMax;
    /* 0x16, JP 0x14 */ signed short thPri;
    /* 0x18 */ int pcmErr0; // Writes refused (ring full)
#if defined(VERSION_KR) || defined(VERSION_PAL)
    /* 0x1C */ int readID; // Save data voice setting given to Open
#endif

    ccPcmSound()
    {
        pcmBuff = 0;
        pcmBuffCnt = 0;
        pcmBuffWNum = 0;
        pcmBuffRNum = 0;
#ifndef VERSION_JP
        pcmBuffCntNext = -1;
#endif
        thPri = 5;
        pcmSema = -1;
        tscb = 0;
#if defined(VERSION_KR) || defined(VERSION_PAL)
        readID = 0;
#endif
    }

    ~ccPcmSound();
#if defined(VERSION_KR) || defined(VERSION_PAL)
    void Open(int rn);
#else
    void Open();
#endif
    void StartPlay();
#ifndef VERSION_JP
    void NextData();
#endif
    void EndPlay();
    void Close();
    char* GetWriteBlock();
    void SetWriteBlock();
    void PlayThread(ccTscb* tsm);

    static ccPcmSound* GetActive()
    {
        return active;
    }

    static ccPcmSound* active;
#ifndef VERSION_JP
    static unsigned char pcmFlag;
#endif
    static int sbuff[16];
}; /* size 0x1c, KR/PAL 0x20 */

void ccPsmSoundPlayTh(ccTscb* tsm);

extern ccPcmSound sysPcmSound;

#endif
