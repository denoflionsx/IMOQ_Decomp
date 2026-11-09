#include "eekernel.h"

typedef struct {
    /* 0x00 */ unsigned char operation;
    /* 0x01 */ unsigned char argument;
} TopRequest; /* size 0x2 */

// Interrupt handlers enqueue byte-sized requests for the worker thread.
typedef struct {
    /* 0x000 */ int read;
    /* 0x004 */ int write;
    /* 0x008 */ TopRequest requests[512];
} TopArgs; /* size 0x408 */

extern char _gp[];

static int topId __attribute__((section(".data"))) = 0;
static int topSema __attribute__((section(".bss")));
static TopArgs topArg __attribute__((section(".bss"), aligned(8)));

extern int _iWakeupThread(int tid);
extern int _iSuspendThread(int tid);
extern int ChangeThreadPriority(int tid, int priority);
extern int iSignalSema(int sema);
extern int kprintf(const char* format, ...);

static __inline__ int iGetThreadId(void)
{
    register int result __asm__("$2");

    __asm__ volatile("addiu $3, $0, -0x2F\n\tsyscall" : "=r"(result) : : "$3", "memory");
    return result;
}

static void topThread(TopArgs* arg)
{
    int index;

    for (;;) {
        WaitSema(topSema);
        index = arg->read & 0x1FF;
        arg->read = index + 1;
        switch (arg->requests[index].operation) {
        case 0:
            WakeupThread(arg->requests[index].argument);
            break;
        case 1:
            RotateThreadReadyQueue(arg->requests[index].argument);
            break;
        case 2:
            SuspendThread(arg->requests[index].argument);
            break;
        default:
            kprintf("## internel error in libkernl.a!\n");
            break;
        }
    }
}

int InitThread(void)
{
    static unsigned char stack[1024] __attribute__((section(".bss"), aligned(16)));
    struct ThreadParam thread;
    struct SemaParam sema;

    if (topId > 0) {
        return -1;
    }
    sema.initCount = 0;
    sema.maxCount = 255;
    topSema = CreateSema(&sema);
    if (topSema < 0) {
        return -1;
    }
    thread.entry = topThread;
    thread.stack = stack;
    thread.stackSize = 1024;
    thread.gpReg = _gp;
    thread.initPriority = 0;
    topId = CreateThread(&thread);
    if (topId < 0) {
        DeleteSema(topSema);
        return -1;
    }
    topArg.read = 0;
    topArg.write = 0;
    StartThread(topId, &topArg);
    ChangeThreadPriority(GetThreadId(), 1);
    return topId;
}

int iWakeupThread(int tid)
{
    int current = iGetThreadId();
    int index;

    if (current != tid) {
        return _iWakeupThread(tid);
    }
    if ((unsigned int)current >= 256 || !topId) {
        return -1;
    }
    index = topArg.write & 0x1FF;
    topArg.write = index + 1;
    topArg.requests[index].operation = 0;
    topArg.requests[index].argument = current;
    iSignalSema(topSema);
    return current;
}

int iRotateThreadReadyQueue(int priority)
{
    int index;

    if ((unsigned int)priority >= 128 || !topId) {
        return -1;
    }
    index = topArg.write & 0x1FF;
    topArg.write = index + 1;
    topArg.requests[index].operation = 1;
    topArg.requests[index].argument = priority;
    iSignalSema(topSema);
    return priority;
}

int iSuspendThread(int tid)
{
    int current = iGetThreadId();
    int index;

    if (current != tid) {
        return _iSuspendThread(tid);
    }
    if ((unsigned int)current >= 256 || !topId) {
        return -1;
    }
    index = topArg.write & 0x1FF;
    topArg.write = index + 1;
    topArg.requests[index].operation = 2;
    topArg.requests[index].argument = current;
    iSignalSema(topSema);
    return current;
}
