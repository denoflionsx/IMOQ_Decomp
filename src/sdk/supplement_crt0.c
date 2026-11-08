#include "eekernel.h"

typedef unsigned int* (*KernelSearch)(unsigned int value);

typedef struct {
    int syscall;
    KernelSearch handler;
    int unused;
} SysEntry;

unsigned int* kFindAddress(unsigned int value);
void setup(int syscall, KernelSearch handler);

static SysEntry SysEntry_2F8688 = { 0x83, kFindAddress, 0 };
int __sce_sema_id = 0;
int __sce_eh_sema_id = 0;
void** _SyscallEntry = 0;

extern void InitAlarm(void);
extern void InitThread(void);
extern void InitExecPS2(void);
extern void InitTLBFunctions(void);

void supplement_crt0(void)
{
    struct SemaParam sema;
    struct SemaParam eh_sema;

    sema.initCount = sema.maxCount = eh_sema.maxCount = eh_sema.initCount = 1;
    __sce_sema_id = CreateSema(&sema);
    __sce_eh_sema_id = CreateSema(&eh_sema);
}

unsigned int* kFindAddress(unsigned int value)
{
    unsigned int* address = (unsigned int*)0x80000000;

    while (*address != value) {
        address++;
    }
    return address;
}

unsigned int* FindAddress(KernelSearch handler)
{
    register unsigned int* result __asm__("$2");
    register KernelSearch arg __asm__("$4") = handler;

    __asm__ volatile("addiu $3, $0, 0x83\n\tsyscall" : "=r"(result) : "r"(arg) : "$3", "memory");
    return result;
}

void** GetSystemCallTableEntry(void)
{
    setup(SysEntry_2F8688.syscall, SysEntry_2F8688.handler);
    return (void**)(FindAddress(kFindAddress) - 0x83);
}

void setup(int syscall, KernelSearch handler)
{
    register int number __asm__("$4") = syscall;
    register KernelSearch entry __asm__("$5") = handler;

    __asm__ volatile("addiu $3, $0, 0x74\n\tsyscall" : : "r"(number), "r"(entry) : "$2", "$3", "memory");
}

void** _setup(int syscall, KernelSearch handler)
{
    register int number __asm__("$4") = syscall;
    register KernelSearch entry __asm__("$5") = handler;

    __asm__ volatile("addiu $3, $0, 0x74\n\tsyscall" : "+r"(number) : "r"(entry) : "$2", "$3", "memory");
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
