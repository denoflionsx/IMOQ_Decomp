#line 2 "include/eekernel.h"
#ifndef EEKERNEL_H
#define EEKERNEL_H

struct SemaParam {
    /* 0x00 */ int currentCount;
    /* 0x04 */ int maxCount;
    /* 0x08 */ int initCount;
    /* 0x0C */ int numWaitThreads;
    /* 0x10 */ unsigned int attr;
    /* 0x14 */ unsigned int option;
}; /* size 0x18 */

struct ThreadParam {
    /* 0x00 */ int status;
#ifdef __MWERKS__
    // The function-pointer spelling changes MWCC's code for ccMenuCtrl::InuMenu.
    /* 0x04 */ void* entry;
#else
    /* 0x04 */ void (*entry)(void*);
#endif
    /* 0x08 */ void* stack;
    /* 0x0C */ int stackSize;
    /* 0x10 */ void* gpReg;
    /* 0x14 */ int initPriority;
    /* 0x18 */ int currentPriority;
    /* 0x1C */ unsigned int attr;
    /* 0x20 */ unsigned int option;
    /* 0x24 */ int waitType;
    /* 0x28 */ int waitId;
    /* 0x2C */ int wakeupCount;
}; /* size 0x30 */

#ifdef __cplusplus
extern "C" {
#endif
int CreateThread(struct ThreadParam* param);
int DeleteThread(int tid);
int StartThread(int tid, void* arg);
int TerminateThread(int tid);
int GetThreadId(void);
int ReferThreadStatus(int tid, struct ThreadParam* info);
int SleepThread(void);
int WakeupThread(int tid);
int ResumeThread(int tid);
int CreateSema(struct SemaParam* param);
int DeleteSema(int sema);
int SignalSema(int sema);
int WaitSema(int sema);
int DIntr(void);
int EIntr(void);
void SyncDCache(void* start, void* end);
void iSyncDCache(void* start, void* end);
void InvalidDCache(void* start, void* end);
void iInvalidDCache(void* start, void* end);
void FlushCache(int operation);
int SuspendThread(int tid);
int iSuspendThread(int tid);
int RotateThreadReadyQueue(int prio);
int AddDmacHandler(int channel, int (*handler)(int), int next);
int RemoveDmacHandler(int channel, int hid);
int EnableDmac(int channel);
int DisableDmac(int channel);
int iEnableDmac(int channel);
int iDisableDmac(int channel);
void iFlushCache(int operation);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int AddIntcHandler(int cause, int (*handler)(int), int next);
int RemoveIntcHandler(int cause, int id);
int EnableIntc(int cause);
int DisableIntc(int cause);
void InitTLB(void);
void TerminateLibrary(void);
int ExecPS2(void* entry, void* gp, int argc, char* argv[]);
void LoadExecPS2(const char* filename, int argc, char* argv[]);
void Exit(int status);
void ExecOSD(int argc, char* argv[]);
#ifdef __cplusplus
}
#endif

#endif
