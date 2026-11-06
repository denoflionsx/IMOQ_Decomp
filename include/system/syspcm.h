#ifndef SYSPCM_H
#define SYSPCM_H

#include "types.h"

class ccTscb;

// Ring of 256 one-kilobyte blocks shared with the sound-driver thread.
class ccPcmSound {
public:
    /* 0x00 */ char* pcmBuff;
    /* 0x04 */ int pcmSema;
    /* 0x08 */ ccTscb* tscb;
    /* 0x0C */ signed short pcmBuffCnt; // filled blocks
    /* 0x0E */ signed short pcmBuffWNum; // next block to write
    /* 0x10 */ signed short pcmBuffRNum; // next block to send
    /* 0x12 */ volatile signed short pcmBuffCntNext; // shared with interrupt-time code under DIntr/EIntr
    /* 0x14 */ signed short pcmBuffMax;
    /* 0x16 */ signed short thPri;
    /* 0x18 */ int pcmErr0; // writes refused (ring full)

    ccPcmSound()
    {
        pcmBuff = 0;
        pcmBuffCnt = 0;
        pcmBuffWNum = 0;
        pcmBuffRNum = 0;
        pcmBuffCntNext = -1;
        thPri = 5;
        pcmSema = -1;
        tscb = 0;
    }
    ~ccPcmSound();
    void Open();
    void StartPlay();
    void NextData();
    void EndPlay();
    void Close();
    char* GetWriteBlock();
    void SetWriteBlock();
    void PlayThread(ccTscb* tsm);

    static ccPcmSound* active; // system/system.cpp
    static int sbuff[16]; // system/system.cpp

    static void operator delete(void* p);
}; /* size 0x1c */

void ccPsmSoundPlayTh(ccTscb* tsm);

#endif
