#include "eekernel.h"

typedef unsigned int* (*KernelSearch)(unsigned int value);

typedef struct {
    int syscall;
    KernelSearch handler;
    int unused;
} SysEntryData;

static void setup(int syscall, KernelSearch handler);

extern int __sce_sema_id;
extern int __sce_eh_sema_id;
extern void** _SyscallEntry;

extern void InitAlarm(void);
extern void InitExecPS2(void);
extern void InitTLBFunctions(void);

static void supplement_crt0(void)
{
    struct SemaParam sema;
    struct SemaParam eh_sema;

    sema.initCount = sema.maxCount = 1;
    eh_sema.initCount = eh_sema.maxCount = 1;
    __sce_sema_id = CreateSema(&sema);
    __sce_eh_sema_id = CreateSema(&eh_sema);
}

static unsigned int* kFindAddress(unsigned int value)
{
    unsigned int* address = (unsigned int*)0x80000000;

    while (*address != value) {
        address++;
    }

    return address;
}

static SysEntryData SysEntry = { 0x83, kFindAddress, 0 };

static unsigned int* FindAddress(KernelSearch handler)
{
    register unsigned int* result __asm__("$2");
    register KernelSearch arg __asm__("$4") = handler;

    __asm__ volatile("addiu $3, $0, 0x83\n\tsyscall" : "=r"(result) : "r"(arg) : "$3", "memory");
    return result;
}

static void** GetSystemCallTableEntry(void)
{
    setup(SysEntry.syscall, SysEntry.handler);
    return (void**)(FindAddress(kFindAddress) - 0x83);
}

static void setup(int syscall, KernelSearch handler)
{
    register int number __asm__("$4") = syscall;
    register KernelSearch entry __asm__("$5") = handler;

    __asm__ volatile("addiu $3, $0, 0x74\n\tsyscall" : : "r"(number), "r"(entry) : "$2", "$3", "memory");
}

void** _setup(int syscall, KernelSearch handler)
{
    register int call __asm__("$3") = 0x74;
    register int number __asm__("$4") = syscall;
    register KernelSearch entry __asm__("$5") = handler;

    __asm__ volatile("syscall" : "+r"(number) : "r"(call), "r"(entry) : "$2", "memory");
    return &_SyscallEntry[number];
}

void _InitSys(void)
{
    supplement_crt0();
    GetSystemCallTableEntry();
    InitAlarm();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
}

int __sce_sema_id = 0;
int __sce_eh_sema_id = 0;
void** _SyscallEntry = 0;
