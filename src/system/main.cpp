#line 2 "D:\\usr\\RpgUS\\prog\\system\\main.cpp"
#include "system/sysmem.h"
#include "system/system.h"
#include "source/mcard.h"
#include "source/mother.h"
#include "system/cdvd.h"

extern "C" {
void mwInit(void);
int GetThreadId(void);
int WakeupThread(int tid);
int SleepThread(void);
}

struct ccTscb {
    int unk0;
    short tid;
};

void ccLoad_SndModules();
void ccSndInit();
void ccInitThread();
void ccStartThread(void (*func)(void*), int prio, int stackSize);
void ccPadThread(ccTscb* tscb);

extern ccTscb* tscbCtrl;
extern ccSystem* ccSys;
extern int mainTid;

int main()
{
    ccHeap::InitFirst();
    mwInit();
    ccCdInit();
    InitCCSys();
    ccLoad_SndModules();
    ccSndInit();
    ccMcardInit();
    ccInitThread();
    ccStartThread((void (*)(void*))ccPadThread, 100, 0x800);
    ccStartThread(ccThMother, 2, 0x1000);
    mainTid = GetThreadId();

    while (1) {
        WakeupThread(tscbCtrl->tid);
        SleepThread();
        ccSys->Ctrl();
        ccAddPlayTime();
    }
}
