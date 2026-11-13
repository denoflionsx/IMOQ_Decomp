#line 2 "D:\\usr\\RpgUS\\prog\\system\\main.cpp"
#include "system/sysmem.h"
#include "system/system.h"
#include "system/thread.h"
#include "source/mcard.h"
#include "source/mother.h"
#include "source/sndSYS.h"
#include "system/cdvd.h"

extern "C" void mwInit(void);

void ccPadThread(ccTscb* tscb);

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
