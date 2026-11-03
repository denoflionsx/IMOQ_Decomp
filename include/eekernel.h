// EE kernel calls from the PS2 SDK's eekernel.h (only what the game's code
// uses so far).
#ifndef EEKERNEL_H
#define EEKERNEL_H

struct SemaParam {  // size 0x18
    /* 0x00 */ int currentCount;
    /* 0x04 */ int maxCount;
    /* 0x08 */ int initCount;
    /* 0x0C */ int numWaitThreads;
    /* 0x10 */ unsigned int attr;
    /* 0x14 */ unsigned int option;
};

#ifdef __cplusplus
extern "C" {
#endif
int CreateSema(struct SemaParam* param);
int DeleteSema(int sema);
int SignalSema(int sema);
int WaitSema(int sema);
int DIntr(void);
int EIntr(void);
void FlushCache(int operation);
#ifdef __cplusplus
}
#endif

#endif
