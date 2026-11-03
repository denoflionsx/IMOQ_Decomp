// D:\usr\RpgUS\prog\system\main.cpp
// Program entry: bring up the core systems, start the pad and mother threads,
// then drive the frame loop.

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

class ccHeap {
public:
    static void InitFirst();
};

class ccSystem {
public:
    void Ctrl();
};

void ccCdInit();
void InitCCSys();
void ccLoad_SndModules();
void ccSndInit();
void ccMcardInit();
void ccInitThread();
void ccStartThread(void (*func)(void*), int prio, int stackSize);
void ccPadThread(ccTscb* tscb);
void ccThMother(void* arg);
void ccAddPlayTime();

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
