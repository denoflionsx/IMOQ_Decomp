#include "eekernel.h"

typedef struct {
    int syscall;
    void* handler;
} SyscallEntry;

#define KERNEL_START ((void**)0x80000000)
#define KERNEL_END ((void**)0x80080000)

extern int __sce_sema_id;
extern int __sce_eh_sema_id;

extern void InitAlarm(void);
extern void InitExecPS2(void);
extern void InitTLBFunctions(void);

static void setup(int syscall, void* handler);

static void** _SyscallEntry = 0;

static void supplement_crt0(void)
{
    struct SemaParam sema;
    struct SemaParam eh_sema;

    sema.initCount = sema.maxCount = 1;
    eh_sema.initCount = eh_sema.maxCount = 1;
    __sce_sema_id = CreateSema(&sema);
    __sce_eh_sema_id = CreateSema(&eh_sema);
}

static int Copy(void* dst, const void* src, unsigned int size)
{
    register int result __asm__("$2");
    register void* destination __asm__("$4") = dst;
    register const void* source __asm__("$5") = src;
    register unsigned int count __asm__("$6") = size;

    __asm__ volatile("addiu $3, $0, 0x5A\n\tsyscall" : "=r"(result) : "r"(destination), "r"(source), "r"(count) : "$3", "memory");
    return result;
}

static int kCopy(void* dst, const void* src, unsigned int size)
{
    unsigned int* destination = dst;
    const unsigned int* source = src;
    unsigned int count = size >> 2;
    unsigned int i;

    for (i = 0; i < count; i++) {
        *destination++ = *source++;
    }

    return 0;
}

static void** kFindAddress(void** start, void** end, void* value)
{
    while (*start != value && start < end) {
        start++;
    }

    return start < end ? start : 0;
}

static SyscallEntry SysEntry[2] = {
    { 0x83, kFindAddress },
    { 0x5A, kCopy }
};

static void** FindAddress(void** start, void** end, void* value)
{
    register void** result __asm__("$2");
    register void** first __asm__("$4") = start;
    register void** last __asm__("$5") = end;
    register void* wanted __asm__("$6") = value;

    __asm__ volatile("addiu $3, $0, 0x83\n\tsyscall" : "=r"(result) : "r"(first), "r"(last), "r"(wanted) : "$3", "memory");
    return result;
}

void* GetSystemCallTableEntry(int syscall)
{
    void* handler;

    Copy(&handler, &_SyscallEntry[syscall], sizeof(handler));
    return handler;
}

// Two handlers installed at known numbers locate the table: their addresses must lie the right distance apart
static void FindSystemCallTable(void)
{
    void** find;
    void** copy;

    setup(SysEntry[0].syscall, SysEntry[0].handler);
    setup(SysEntry[1].syscall, SysEntry[1].handler);
    find = FindAddress(KERNEL_START, KERNEL_END, kFindAddress);
    copy = FindAddress(KERNEL_START, KERNEL_END, kCopy);
    while (find - 0x83 != copy - 0x5A) {
        if (find - 0x83 < copy - 0x5A) {
            find = FindAddress(find + 1, KERNEL_END, kFindAddress);
        }
        else {
            copy = FindAddress(copy + 1, KERNEL_END, kCopy);
        }
    }

    _SyscallEntry = find - 0x83;
}

static void setup(int syscall, void* handler)
{
    register int number __asm__("$4") = syscall;
    register void* entry __asm__("$5") = handler;

    __asm__ volatile("addiu $3, $0, 0x74\n\tsyscall" : : "r"(number), "r"(entry) : "$2", "$3", "memory");
}

void _InitSys(void)
{
    supplement_crt0();
    FindSystemCallTable();
    InitAlarm();
    InitThread();
    InitExecPS2();
    InitTLBFunctions();
}

int __sce_sema_id = 0;
int __sce_eh_sema_id = 0;
