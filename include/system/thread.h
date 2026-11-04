// Game threads (system/thread.cpp). Layouts from the game's DWARF info
// (docs/dwarf/system/thread.h).
#ifndef THREAD_H
#define THREAD_H

#include "eekernel.h"
#include "system/sysmem.h"

class ccTscb {  // size 0x54
public:
    /* 0x00 */ void (*entry)(void*);
    /* 0x04 */ signed short tid;
    /* 0x06 */ signed short priority;
    /* 0x08 */ volatile signed short sleep;  // the game reloads it every time
    /* 0x0A */ char sr;
    /* 0x0B */ char del;
    /* 0x0C */ int size;
    /* 0x10 */ int mask;
    /* 0x14 */ int param[8];  // free for the thread's owner
    /* 0x34 */ ccTscb* link;
    /* 0x38 */ char* name;
    /* 0x3C */ void* tmng;
    /* 0x40 */ void (*func)(void*);
    /* 0x44 */ void* tmngI;
    /* 0x48 */ void (*funcI)(void*);
    /* 0x4C */ char* stack;
    /* 0x50 */ signed short t0count;
    /* 0x52 */ unsigned char stackOverFlag;

    ccTscb(int s);
    // Inline: stops, deletes and frees the thread (the game has no
    // out-of-line copy).
    ~ccTscb()
    {
        TerminateThread(tid);
        DeleteThread(tid);
        ccFree(stack);
    }
    void GoThread(void (*func)(void*), int pri);
    // Inline: ccInitThread loads the new link before the block, as an inline
    // call does. The name is ours.
    void SetLink(ccTscb* l) { link = l; }
    void Breath(int cnt);
    // Inline: flags the thread as sleeping while it sleeps. The game has no
    // out-of-line copy; the name is ours.
    void Sleep()
    {
        mask |= 0x20;
        SleepThread();
        mask &= ~0x20;
    }
};

extern char* noname;
extern ccTscb* tscbCtrl;
extern int mainTid;

ccTscb* ccStartThread(void (*func)(void*), int pri, int size);
void ccDeleteThread(ccTscb* tscb);
void ccDeleteAllThread();
void ccSleepThread(ccTscb* tscb);
void ccSleepAllThread();
void ccSleepNoSleepThread(int mask, int compel);
void ccWakeThread(ccTscb* tscb);
void ccWakeAllThread();
void ccBreathThread(int cnt);
ccTscb* ccCheckThreadMoving(int tid);
ccTscb* ccCheckThreadMovingName(char* n);
void ccInitThread();

#endif
