#line 2 "D:\\usr\\RpgUS\\prog\\system\\syspcm.cpp"
#include "system/syspcm.h"
#include "system/thread.h"
#include "source/sndSYS.h"
#include "ccinterrupt.h"
#include "system/libccs2.h"

class ccStream;

ccPcmSound sysPcmSound;
ccPcmSound* ccPcmSound::active = &sysPcmSound;
#ifdef VERSION_JP
int ccPcmSound::sbuff[16];
#else
// Unused
unsigned char ccPcmSound::pcmFlag;
#ifdef VERSION_US
int ccPcmSound::sbuff[16];
#else
int ccPcmSound::sbuff[16] __attribute__((aligned(64)));
#endif

static int pcmSetData;

static inline void ResetPcmWriteCount()
{
    if (pcmSetData) {
        pcmSetData = 0;
    }
}
#endif

// Thread flags in tscb->param[1]
enum {
    PCM_START = 1,
    PCM_END = 2,
    PCM_CLOSE = 4,
};

#if defined(VERSION_KR) || defined(VERSION_PAL)
void ccPcmSound::Open(int rn)
#else
void ccPcmSound::Open()
#endif
{
    SemaParam semaParam;
#ifndef VERSION_JP
    pcmSetData = 0;

    pcmTransStream = 0;
#endif
    pcmBuffCnt = 0;
    pcmBuffWNum = 0;
    pcmBuffRNum = 0;
#ifndef VERSION_JP
    pcmBuffCntNext = -1;
#endif
    pcmErr0 = 0;
    pcmBuff = (char*)ccMemalign(0x80, 0x40000);
#if defined(VERSION_KR) || defined(VERSION_PAL)
    this->readID = rn;
#endif

    semaParam.initCount = 0;
    semaParam.maxCount = 0;
    pcmSema = CreateSema(&semaParam);

    tscb = ccStartThread(ccPsmSoundPlayTh, thPri, 0x800);
    tscb->name = "PCM";
    tscb->param[0] = (spointer)this;
    tscb->param[1] = 0;
    tscb->param[2] = 0;
    tscb->mask |= 0x40;
}

void ccPcmSound::StartPlay()
{
#ifndef VERSION_JP
    ResetPcmWriteCount();
#endif

    if (tscb) {
        tscb->param[1] |= PCM_START;
        SignalSema(pcmSema);
    }
}

#ifndef VERSION_JP
void ccPcmSound::NextData()
{
    int f;
    ResetPcmWriteCount();

    if (tscb) {
        f = DIntr();
        if (pcmBuffCntNext < 0) {
            pcmBuffCntNext = pcmBuffCnt;
        }
        RestoreInterrupts(f);
    }
}
#endif

void ccPcmSound::EndPlay()
{
#ifndef VERSION_JP
    ResetPcmWriteCount();
#endif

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
#ifndef VERSION_JP
    pcmTransStream = 0;
#endif
    if (tscb) {
        tscb->param[1] |= PCM_CLOSE;
        tscb = 0;
        SignalSema(pcmSema);
    }
}

// Returns 0 when the ring is full (counted in pcmErr0)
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

// Marks GetWriteBlock's block as filled
void ccPcmSound::SetWriteBlock()
{
    int f;
    if (tscb) {
#ifndef VERSION_JP
        pcmSetData++;
#endif

        f = DIntr();
        pcmBuffWNum = (pcmBuffWNum + 1) % 256;
        pcmBuffCnt++;
        RestoreInterrupts(f);
        SignalSema(pcmSema);
    }
}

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
        f = tsm->GetParamValue(1);
        tsm->param[1] = 0;
        data = (void*)tsm->param[2];
        if (data) {
            tsm->param[2] = 0;
            sewordCmd2a(0x250, (spointer)data);
        }

        if (playflag) {
#ifdef VERSION_JP
            if (f & (PCM_END | PCM_CLOSE)) {
                playflag = 0;
                sewordCmd2(0x240, sbuff, 0x40);
                pcmBuffWNum = 0;
                pcmBuffRNum = 0;
                pcmBuffCnt = 0;
                if (f & PCM_CLOSE) {
                    break;
                }
            }
#else
            if (f & PCM_END) {
                playflag = 0;
                sewordCmd2(0x240, sbuff, 0x40);
            }
            else if (f & PCM_CLOSE) {
                pcmBuffWNum = 0;
                pcmBuffRNum = 0;
                pcmBuffCnt = 0;
                sewordCmd2(0x240, sbuff, 0x40);
                break;
            }
#endif
        }
        else {
            if (f & PCM_CLOSE) {
                break;
            }

            if (f & PCM_START) {
                playflag = 1;
                sewordCmd2(0x230, sbuff, 0x40);
            }
        }

        while (pcmBuffCnt) {
#ifndef VERSION_JP
            if (pcmBuffCntNext == 0) {
                sewordCmd2a(0x260, 0);
            }
#endif

            sewordCmd2(0x220, pcmBuff + pcmBuffRNum * 1024, 0x400);
            f = DIntr();
            pcmBuffRNum = (pcmBuffRNum + 1) % 256;
            pcmBuffCnt--;
#ifndef VERSION_JP
            if (pcmBuffCntNext >= 0) {
                pcmBuffCntNext--;
            }
#endif

            RestoreInterrupts(f);
        }
    }

    sewordCmd2a(0x210, 0);
    DeleteSema(pcmSema);
    pcmSema = -1;
    ccFree(pcmBuff);
    pcmBuff = 0;
    ccDeleteThread(tsm);
    tsm->Breath(1);
}

void ccPsmSoundPlayTh(ccTscb* tsm)
{
    ((ccPcmSound*)tsm->param[0])->PlayThread(tsm);
}
