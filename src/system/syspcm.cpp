// D:\usr\RpgUS\prog\system\syspcm.cpp
// PCM streaming: the game fills 1 KB blocks, a thread sends them to the sound
// driver on the IOP.
// Status: 9 of 10 functions match (PlayThread is NONMATCHING), so the file is
// not linked from C++ yet.

#include "system/syspcm.h"
#include "system/thread.h"
#include "source/sndSYS.h"
#include "eekernel.h"

class ccStream;
extern ccStream* pcmTransStream;  // system/libccs2.cpp

// sysmem.cpp's allocator, called directly.
void* _ccMalloc(unsigned int align, unsigned int size, unsigned int, int flag);
void _ccFree(void* adrs);

static int pcmSetData;

inline void ccPcmSound::operator delete(void* p)
{
    _ccFree(p);
}

// Thread flags in tscb->param[1].
enum {
    PCM_START = 1,
    PCM_END = 2,
    PCM_CLOSE = 4,
};

void ccPcmSound::Open()
{
    SemaParam semaParam;

    pcmSetData = 0;
    pcmTransStream = 0;
    pcmBuffCnt = 0;
    pcmBuffWNum = 0;
    pcmBuffRNum = 0;
    pcmBuffCntNext = -1;
    pcmErr0 = 0;
    pcmBuff = (char*)_ccMalloc(0x80, 0x40000, 0, 0);
    semaParam.initCount = 0;
    semaParam.maxCount = 0;
    pcmSema = CreateSema(&semaParam);
    tscb = ccStartThread((void (*)(void*))ccPsmSoundPlayTh, thPri, 0x800);
    tscb->name = "PCM";
    tscb->param[0] = (int)this;
    tscb->param[1] = 0;
    tscb->param[2] = 0;
    tscb->mask |= 0x40;
}

void ccPcmSound::StartPlay()
{
    if (pcmSetData) {
        pcmSetData = 0;
    }
    if (tscb) {
        tscb->param[1] |= PCM_START;
        SignalSema(pcmSema);
    }
}

void ccPcmSound::NextData()
{
    int f;

    if (pcmSetData) {
        pcmSetData = 0;
    }
    if (tscb) {
        f = DIntr();
        if (pcmBuffCntNext < 0) {
            pcmBuffCntNext = pcmBuffCnt;
        }
        if (f) {
            EIntr();
        }
    }
}

void ccPcmSound::EndPlay()
{
    if (pcmSetData) {
        pcmSetData = 0;
    }
    if (tscb) {
        tscb->param[1] |= PCM_END;
        SignalSema(pcmSema);
    }
}

ccPcmSound::~ccPcmSound()
{
    Close();
}

void ccPcmSound::Close()
{
    pcmTransStream = 0;
    if (tscb) {
        tscb->param[1] |= PCM_CLOSE;
        tscb = 0;
        SignalSema(pcmSema);
    }
}

// The next block to fill, or 0 when the ring is full (counted in pcmErr0).
char* ccPcmSound::GetWriteBlock()
{
    if (tscb == 0) {
        return 0;
    }
    if (pcmBuff == 0 || pcmBuffCnt == 256) {
        pcmErr0++;
        return 0;
    }
    return pcmBuff + pcmBuffWNum * 1024;
}

// Mark the block from GetWriteBlock as filled.
void ccPcmSound::SetWriteBlock()
{
    int f;

    if (tscb) {
        pcmSetData++;
        f = DIntr();
        pcmBuffWNum = (pcmBuffWNum + 1) % 256;
        pcmBuffCnt++;
        if (f) {
            EIntr();
        }
        SignalSema(pcmSema);
    }
}

// Thread body: on start (PCM_START) tell the driver to play, then send each
// filled block; PCM_END stops playing, PCM_CLOSE ends the thread.
// NONMATCHING: 4 instructions differ. The game reads pcmBuffCntNext again
// after testing it (`if (pcmBuffCntNext >= 0) pcmBuffCntNext--;`), where ours
// reuses the first read. Declaring it volatile matches, but is unlikely to be
// the original; other spellings and inline helpers don't change it.
void ccPcmSound::PlayThread(ccTscb* tsm)
{
    int playflag;
    void* data;
    int f;

    while (rpc3called == 1) {
        tsm->Breath(1);
    }
    sewordCmd(0x120, 0);
    sbuff[0] = 0x100;
    sbuff[1] = 8;
    sewordCmd2(0x200, sbuff, 0x40);
    playflag = 0;
    for (;;) {
        WaitSema(pcmSema);
        f = tsm->param[1];
        tsm->param[1] = 0;
        if ((data = (void*)tsm->param[2]) != 0) {
            tsm->param[2] = 0;
            sewordCmd2a(0x250, (int)data);
        }
        if (playflag) {
            if (f & PCM_END) {
                playflag = 0;
                sewordCmd2(0x240, sbuff, 0x40);
            } else if (f & PCM_CLOSE) {
                pcmBuffWNum = 0;
                pcmBuffRNum = 0;
                pcmBuffCnt = 0;
                sewordCmd2(0x240, sbuff, 0x40);
                break;
            }
        } else {
            if (f & PCM_CLOSE) {
                break;
            }
            if (f & PCM_START) {
                playflag = 1;
                sewordCmd2(0x230, sbuff, 0x40);
            }
        }
        while (pcmBuffCnt) {
            if (pcmBuffCntNext == 0) {
                sewordCmd2a(0x260, 0);
            }
            sewordCmd2(0x220, pcmBuff + pcmBuffRNum * 1024, 0x400);
            f = DIntr();
            pcmBuffRNum = (pcmBuffRNum + 1) % 256;
            pcmBuffCnt--;
            if (pcmBuffCntNext >= 0) {
                pcmBuffCntNext--;
            }
            if (f) {
                EIntr();
            }
        }
    }
    sewordCmd2a(0x210, 0);
    DeleteSema(pcmSema);
    pcmSema = -1;
    _ccFree(pcmBuff);
    pcmBuff = 0;
    ccDeleteThread(tsm);
    tsm->Breath(1);
}

void ccPsmSoundPlayTh(ccTscb* tsm)
{
    ((ccPcmSound*)tsm->param[0])->PlayThread(tsm);
}
