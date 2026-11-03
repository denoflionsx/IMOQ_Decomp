// Game threads (system/thread.cpp). Layouts from the game's DWARF info
// (docs/dwarf/system/thread.h).
#ifndef THREAD_H
#define THREAD_H

class ccTscb {  // size 0x54
public:
    /* 0x00 */ void (*entry)(void*);
    /* 0x04 */ signed short tid;
    /* 0x06 */ signed short priority;
    /* 0x08 */ signed short sleep;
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

    void Breath(int cnt);
};

ccTscb* ccStartThread(void (*func)(void*), int pri, int size);
void ccDeleteThread(ccTscb* tscb);
void ccBreathThread(int cnt);

#endif
