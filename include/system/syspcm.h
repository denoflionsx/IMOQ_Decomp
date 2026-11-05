// PCM streaming to the IOP sound driver (system/syspcm.cpp). Layouts from the
// game's DWARF info (docs/dwarf/system/syspcm.h).
#ifndef SYSPCM_H
#define SYSPCM_H

#include "types.h"

class ccTscb;

// A ring of 256 blocks of 1 KB, filled by the game and sent to the sound
// driver by a thread.
class ccPcmSound {  // size 0x1c
public:
    /* 0x00 */ char* pcmBuff;
    /* 0x04 */ int pcmSema;
    /* 0x08 */ ccTscb* tscb;
    /* 0x0C */ signed short pcmBuffCnt;      // filled blocks
    /* 0x0E */ signed short pcmBuffWNum;     // next block to write
    /* 0x10 */ signed short pcmBuffRNum;     // next block to send
    // volatile: shared with interrupt-time code (updated under DIntr/EIntr);
    // the game re-reads it after testing it. The debug info drops qualifiers.
    /* 0x12 */ volatile signed short pcmBuffCntNext;
    /* 0x14 */ signed short pcmBuffMax;
    /* 0x16 */ signed short thPri;
    /* 0x18 */ int pcmErr0;                  // writes refused (ring full)

    // Inline: the game builds sysPcmSound in system.cpp's __sinit and has no
    // out-of-line copy.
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

    static ccPcmSound* active;  // system/system.cpp
    static int sbuff[16];  // system/system.cpp

    // The game calls sysmem's allocator directly from here.
    static void operator delete(void* p);
};

void ccPsmSoundPlayTh(ccTscb* tsm);

#endif
