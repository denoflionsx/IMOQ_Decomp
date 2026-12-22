#line 2 "D:\\usr\\RpgUS\\prog\\system\\thread.cpp"
#include "eekernel.h"
#include "string.h"
#include "system/system.h"
#include "system/thread.h"

ccTscb* tscbCtrl;
static ccTscb* tscbEnd;
int mainTid;

char* noname = "NO NAME";
// Unused
char* errString;

#ifdef VERSION_PAL
ulong nowLoadingFlag;
static int nowLoadingX = 500;
static int nowLoadingAlpha = 64;
static int nowLoadingStep = 2;
#endif

ccTscb::ccTscb(int s)
{
    mask = 0;
    sleep = 0;
    sr = 0;
    del = 0;
    link = 0;
    func = 0;
    tmng = 0;
    funcI = 0;
    tmngI = 0;
    name = noname;

    t0count = 0;
    stackOverFlag = 0;

    if (s < 0x800) {
        s = 0x800;
    }

    size = s + 0x400;
    stack = (char*)ccMalloc(s + 0x400);
}

void ccTscb::GoThread(void (*func)(void*), int pri)
{
    ThreadParam* t;
    t = (ThreadParam*)ccSpadAlloc(sizeof(ThreadParam));

    entry = func;
    priority = pri;

    t->entry = reinterpret_cast<void*>(func);
    t->initPriority = pri;
    t->stackSize = size;
    t->stack = stack;
    t->gpReg = &_gp;
    tid = CreateThread(t);

    ReferThreadStatus(GetThreadId(), t);
    if (t->currentPriority <= pri) {
        StartThread(tid, this);
    }
    else {
        sr = 1;
    }

    ccSys->spadAdrs = (upointer)t;
}

void ccTscb::Breath(int cnt)
{
    while (cnt--) {
        mask |= 0x20;
        SleepThread();
        mask &= ~0x20;
    }

    while (sleep || del) {
        mask |= 0x20;
        SleepThread();
        mask &= ~0x20;
    }
}

ccTscb* ccStartThread(void (*func)(void*), int pri, int size)
{
    ccTscb* tscb;
    ccTscb* start;

    tscb = new ccTscb(size);

    start = tscbEnd->link;
    start->link = tscb;
    tscbEnd->link = tscb;
    tscb->GoThread(func, pri);

    return tscb;
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
#pragma optimization_level 1
#endif

void ccDeleteThread(ccTscb* tscb)
{
    if (!(tscb->mask & 1)) {
        if (!tscb->del) {
            tscb->del = 1;
        }
    }

    if (tscb->tid == GetThreadId()) {
        if (!(tscb->mask & 1)) {
            tscb->mask |= 0x20;
            SleepThread();
            tscb->mask &= ~0x20;
        }
    }
}

void ccDeleteAllThread()
{
    ccTscb* tscb;

    tscb = tscbCtrl;
    for (;;) {
        if ((tscb = tscb->GetLink()) == 0) {
            break;
        }
        if (!(tscb->mask & 1)) {
            if (!tscb->del) {
                tscb->del = 1;
            }
        }
    }

    tscb = ccCheckThreadMoving(GetThreadId());
    if (!(tscb->mask & 1)) {
        tscb->mask |= 0x20;
        SleepThread();
        tscb->mask &= ~0x20;
    }
}

void ccSleepThread(ccTscb* tscb)
{
    if (!(tscb->mask & 2)) {
        tscb->sleep++;
    }
    if (tscb->tid == GetThreadId()) {
        if (!(tscb->mask & 2)) {
            tscb->mask |= 0x20;
            SleepThread();
            tscb->mask &= ~0x20;
        }
    }
}

void ccSleepAllThread()
{
    ccTscb* tscb;

    tscb = tscbCtrl;
    for (;;) {
        tscb = tscb->GetLink();
        if (!tscb) {
            break;
        }
        if (!(tscb->mask & 2)) {
            tscb->sleep++;
        }
    }
    tscb = ccCheckThreadMoving(GetThreadId());
    if (!(tscb->mask & 2)) {
        tscb->mask |= 0x20;
        SleepThread();
        tscb->mask &= ~0x20;
    }
}

#ifdef VERSION_JP
void ccSleepNoSleepThread(int mask)
#else
void ccSleepNoSleepThread(int mask, int compel)
#endif
{
    ccTscb* tscb;

    tscb = tscbCtrl;
    for (;;) {
        tscb = tscb->GetLink();
        if (!tscb) {
            break;
        }
        if (!(mask & tscb->mask)) {
#ifdef VERSION_JP
            if (!tscb->sleep) {
                tscb->sleep++;
            }
#else
            if (!tscb->sleep || compel) {
                tscb->sleep++;
            }
#endif
        }
    }
    tscb = ccCheckThreadMoving(GetThreadId());
    if (!(tscb->mask & 2)) {
        tscb->mask |= 0x20;
        SleepThread();
        tscb->mask &= ~0x20;
    }
}

#ifndef VERSION_US
#pragma optimization_level reset
#endif

void ccWakeThread(ccTscb* tscb)
{
    if (tscb->sleep) {
        tscb->sleep--;
    }
}

void ccWakeAllThread()
{
    ccTscb* tscb;

    tscb = tscbCtrl;
    for (;;) {
        if ((tscb = tscb->GetLink()) == 0) {
            break;
        }
        if (tscb->sleep) {
            tscb->sleep--;
        }
    }
}

void ccBreathThread(int cnt)
{
    int tid;
    ccTscb* tscb;

    tid = GetThreadId();
    tscb = tscbCtrl;

    while ((tscb = tscb->GetLink()) != 0) {
        if (tid == tscb->tid) {
            tscb->Breath(cnt);
            return;
        }
    }

    tscb->mask |= 0x20;
    SleepThread();
    tscb->mask &= ~0x20;
}

ccTscb* ccCheckThreadMoving(int tid)
{
    ccTscb* ret;
    ccTscb* tscb;

    ret = 0;
    tscb = tscbCtrl;
    if (tscb != 0) {
        while ((tscb = tscb->GetLink()) != 0) {
            if (tid == tscb->tid) {
                ret = tscb;
                break;
            }
        }
    }
    return ret;
}

ccTscb* ccCheckThreadMovingName(char* n)
{
    ccTscb* ret;
    ccTscb* tscb;
    ret = 0;
    tscb = tscbCtrl;
    if (tscb != 0) {
        while ((tscb = tscb->GetLink()) != 0) {
            if (strcmp(tscb->name, n) == 0) {
                ret = tscb;
                break;
            }
        }
    }
    return ret;
}

void ccInitThread()
{
    tscbCtrl = new ccTscb(0x800);
    tscbCtrl->GoThread(ccThControl, 1);

    tscbEnd = new ccTscb(0x800);
    tscbEnd->GoThread(ccThEndProcess, 0x7F);

    tscbEnd->SetLink(tscbCtrl);
}

// Advances a deleting thread to its next stage and returns the stage.
static inline int AdvanceDelete(ccTscb* tscb)
{
    if (tscb->del) {
        tscb->del++;
    }

    return tscb->del;
}

#ifndef VERSION_US
static inline void FixTscbEnd(ccTscb* t, ccTscb* p)
{
    ccTscb* e = tscbEnd;
    if (t == e->GetLink()) {
        e->SetLink(p);
    }
}
#endif

void ccThControl(void*)
{
    ccTscb* tscb;
    ccTscb* prev;
    for (;;) {
        SleepThread();

        prev = tscbCtrl;
        tscb = prev;
        for (;;) {
            prev = tscb;
            if ((tscb = tscb->GetLink()) == 0) {
                break;
            }

            if (tscb->sr) {
                tscb->sr = 0;
                StartThread(tscb->tid, tscb);
            }
            else {
                if (AdvanceDelete(tscb) != 0) {
                    if (tscb->del == 2) {
                        if (tscb->funcI) {
                            tscb->funcI(tscb->tmngI);
                        }
                    }
                    else if (tscb->del >= 3) {
                        prev->link = tscb->link;
#if defined(VERSION_KR) || defined(VERSION_PAL)
                        FixTscbEnd(tscb, prev);
#else
                        if (tscb == tscbEnd->link) {
                            tscbEnd->link = prev;
                        }
#endif
                        if (tscb->func) {
                            tscb->func(tscb->tmng);
                        }

                        delete tscb;

                        tscb = prev;
                    }
                    continue;
                }

                if (tscb->mask & 8) {
#if defined(VERSION_KR) || defined(VERSION_PAL)
                    tscb->mask = *(volatile int*)&tscb->mask & ~8;
#else
                    tscb->mask &= ~8;
#endif
                    ResumeThread(tscb->tid);

                    continue;
                }

                if (tscb->sleep == 0 && (tscb->mask & 0x20)) {
                    WakeupThread(tscb->tid);
                }
            }
        }
    }
}

void ccThEndProcess(void*)
{
    for (;;) {
        WakeupThread(mainTid);
    }
}

#ifdef VERSION_PAL
void ccSetNowLoading(ulong flag)
{
    nowLoadingFlag = flag;
}

void ccDispNowLoading()
{
    font->SetLocate(22.0f, 26.0f);
    font->SetAlpha(nowLoadingAlpha);

    nowLoadingAlpha += nowLoadingStep;
    if (nowLoadingAlpha < 40) {
        nowLoadingAlpha = 40;
        nowLoadingStep = -nowLoadingStep;
    }
    if (nowLoadingAlpha > 128) {
        nowLoadingAlpha = 128;
        nowLoadingStep = -nowLoadingStep;
    }

    font->SetColor(12);
    font->MakePacketStr(LOCALIZED("N O W   L O A D I N G",
                                  "C H A R G E M E N T . . .",
                                  "L A D E V O R G A N G . . .",
                                  "C A R I C A M E N T O",
                                  "C A R G A N D O"), 0);
    font->SetAlpha(128);

    nowLoadingX--;
    if (nowLoadingX < -50) {
        nowLoadingX = 512;
    }
}
#endif
