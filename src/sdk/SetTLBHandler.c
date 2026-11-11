#include "eekernel.h"
#include "include_asm.h"

typedef struct {
    int syscall;
    void* handler;
} SyscallEntry;

typedef struct {
    /* 0x00 */ unsigned int PageMask;
    /* 0x04 */ unsigned int EntryHi;
    /* 0x08 */ unsigned int EntryLo0;
    /* 0x0C */ unsigned int EntryLo1;
} TLBEntry; /* size 0x10 */

typedef struct {
    /* 0x00 */ int NumKernelTLBEntries;
    /* 0x04 */ int NumDefaultTLBEntries;
    /* 0x08 */ int NumExtendedTLBEntries;
    /* 0x0C */ int NumWiredEntries;
    /* 0x10 */ const TLBEntry* kernelTLB;
    /* 0x14 */ const TLBEntry* defaultTLB;
    /* 0x18 */ const TLBEntry* extendedTLB;
} TLBParameters; /* size 0x1C */

extern void* _kTLBRefillHandler;
extern void* _kDebugHandler[16];
extern unsigned char tlbsrc[0x328];
extern TLBParameters TLBInfo;
extern void _kTLBException(void);
extern void _kDebugException(void);
extern void _kExitTLBHandler(void);
extern void SetVTLBRefillHandler(int cause, void* handler);
extern void SetVCommonHandler(int cause, void* handler);
extern int GetMemorySize(void);
extern int _InitTLB(void);
extern int kprintf(const char* format, ...);

static int Copy(void* dst, const void* src, unsigned int size);
static int kCopy(void* dst, const void* src, unsigned int size);
static void* GetEntryAddress(int syscall);
static void setup(int syscall, void* handler);
int _SetTLBEntry(unsigned int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1);
static int InitTLB32MB(void);

static SyscallEntry SysEntry[8] = {
    { 0x5A, kCopy },
    { 0x5B, (void*)0x80075000 },
    { 0x54, _kExitTLBHandler },
    { 0x55, 0 },
    { 0x56, 0 },
    { 0x57, 0 },
    { 0x58, 0 },
    { 0x59, 0 }
};

void* SetTLBHandler(void* handler)
{
    _kTLBRefillHandler = handler;
    SetVTLBRefillHandler(1, _kTLBException);
    SetVTLBRefillHandler(2, _kTLBException);
    SetVTLBRefillHandler(3, _kTLBException);
    return handler;
}

void* SetDebugHandler(int cause, void* handler)
{
    void* old;

    if ((unsigned int)(cause - 1) >= 13) {
        return (void*)0xFFFFFFFF;
    }
    old = _kDebugHandler[cause];
    _kDebugHandler[cause] = handler;
    if ((unsigned int)(cause - 1) < 3) {
        SetVTLBRefillHandler(cause, _kDebugException);
    }
    else {
        SetVCommonHandler(cause, _kDebugException);
    }
    return old;
}

static int Copy(void* dst, const void* src, unsigned int size)
{
    register int result __asm__("$2");
    register void* arg0 __asm__("$4") = dst;
    register const void* arg1 __asm__("$5") = src;
    register unsigned int arg2 __asm__("$6") = size;

    __asm__ volatile(
        "addiu $3, $0, 90\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2)
        : "$3", "memory"
    );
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

static void* GetEntryAddress(int syscall)
{
    register void* result __asm__("$2");
    register int arg0 __asm__("$4") = syscall;

    __asm__ volatile(
        "addiu $3, $0, 91\n\tsyscall"
        : "=r"(result)
        : "r"(arg0)
        : "$3", "memory"
    );
    return result;
}

static void setup(int syscall, void* handler)
{
    register int arg0 __asm__("$4") = syscall;
    register void* arg1 __asm__("$5") = handler;

    __asm__ volatile(
        "addiu $3, $0, 116\n\tsyscall"
        :
        : "r"(arg0), "r"(arg1)
        : "$2", "$3", "memory"
    );
}

void InitTLBFunctions(void)
{
    unsigned int i;

    setup(SysEntry[0].syscall, SysEntry[0].handler);
    Copy((void*)0x80075000, tlbsrc, sizeof(tlbsrc));
    FlushCache(0);
    FlushCache(2);
    setup(SysEntry[1].syscall, SysEntry[1].handler);
    setup(SysEntry[2].syscall, SysEntry[2].handler);
    for (i = 3; i < 8; i++) {
        setup(SysEntry[i].syscall, GetEntryAddress(SysEntry[i].syscall));
    }
}

int PutTLBEntry(unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = mask;
    register unsigned int arg1 __asm__("$5") = hi;
    register unsigned int arg2 __asm__("$6") = lo0;
    register unsigned int arg3 __asm__("$7") = lo1;

    __asm__ volatile(
        "addiu $3, $0, 85\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3)
        : "$3", "memory"
    );
    return result;
}

int iPutTLBEntry(unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = mask;
    register unsigned int arg1 __asm__("$5") = hi;
    register unsigned int arg2 __asm__("$6") = lo0;
    register unsigned int arg3 __asm__("$7") = lo1;

    __asm__ volatile(
        "addiu $3, $0, -85\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3)
        : "$3", "memory"
    );
    return result;
}

int _SetTLBEntry(unsigned int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = index;
    register unsigned int arg1 __asm__("$5") = mask;
    register unsigned int arg2 __asm__("$6") = hi;
    register unsigned int arg3 __asm__("$7") = lo0;
    register unsigned int arg4 __asm__("$8") = lo1;

    __asm__ volatile(
        "addiu $3, $0, 86\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3), "r"(arg4)
        : "$3", "memory"
    );
    return result;
}

int SetTLBEntry(unsigned int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    if (index - 13 >= 35) {
        return -1;
    }
    return _SetTLBEntry(index, mask, hi, lo0, lo1);
}

int iSetTLBEntry(unsigned int index, unsigned int mask, unsigned int hi, unsigned int lo0, unsigned int lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = index;
    register unsigned int arg1 __asm__("$5") = mask;
    register unsigned int arg2 __asm__("$6") = hi;
    register unsigned int arg3 __asm__("$7") = lo0;
    register unsigned int arg4 __asm__("$8") = lo1;

    __asm__ volatile(
        "addiu $3, $0, -86\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3), "r"(arg4)
        : "$3", "memory"
    );
    return result;
}

int GetTLBEntry(unsigned int index, unsigned int* mask, unsigned int* hi, unsigned int* lo0, unsigned int* lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = index;
    register unsigned int* arg1 __asm__("$5") = mask;
    register unsigned int* arg2 __asm__("$6") = hi;
    register unsigned int* arg3 __asm__("$7") = lo0;
    register unsigned int* arg4 __asm__("$8") = lo1;

    __asm__ volatile(
        "addiu $3, $0, 87\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3), "r"(arg4)
        : "$3", "memory"
    );
    return result;
}

int iGetTLBEntry(unsigned int index, unsigned int* mask, unsigned int* hi, unsigned int* lo0, unsigned int* lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = index;
    register unsigned int* arg1 __asm__("$5") = mask;
    register unsigned int* arg2 __asm__("$6") = hi;
    register unsigned int* arg3 __asm__("$7") = lo0;
    register unsigned int* arg4 __asm__("$8") = lo1;

    __asm__ volatile(
        "addiu $3, $0, -87\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3), "r"(arg4)
        : "$3", "memory"
    );
    return result;
}

int ProbeTLBEntry(unsigned int hi, unsigned int* mask, unsigned int* lo0, unsigned int* lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = hi;
    register unsigned int* arg1 __asm__("$5") = mask;
    register unsigned int* arg2 __asm__("$6") = lo0;
    register unsigned int* arg3 __asm__("$7") = lo1;

    __asm__ volatile(
        "addiu $3, $0, 88\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3)
        : "$3", "memory"
    );
    return result;
}

int iProbeTLBEntry(unsigned int hi, unsigned int* mask, unsigned int* lo0, unsigned int* lo1)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = hi;
    register unsigned int* arg1 __asm__("$5") = mask;
    register unsigned int* arg2 __asm__("$6") = lo0;
    register unsigned int* arg3 __asm__("$7") = lo1;

    __asm__ volatile(
        "addiu $3, $0, -88\n\tsyscall"
        : "=r"(result)
        : "r"(arg0), "r"(arg1), "r"(arg2), "r"(arg3)
        : "$3", "memory"
    );
    return result;
}

int ExpandScratchPad(unsigned int page)
{
    register int result __asm__("$2");
    register unsigned int arg0 __asm__("$4") = page;

    __asm__ volatile(
        "addiu $3, $0, 89\n\tsyscall"
        : "=r"(result)
        : "r"(arg0)
        : "$3", "memory"
    );
    return result;
}

#ifdef NON_MATCHING
void InitTLB(void)
{
    if (GetMemorySize() == 0x02000000) {
        InitTLB32MB();
    }
    else {
        _InitTLB();
    }
}

#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/SetTLBHandler", InitTLB);
#endif

#ifdef NON_MATCHING
static int InitTLB32MB(void)
{
    int i;
    int end;
    int first_free;
    unsigned int invalid;
    const TLBEntry* entry;

    kprintf(
        "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n",
        TLBInfo.NumKernelTLBEntries - 1,
        TLBInfo.NumKernelTLBEntries,
        TLBInfo.NumKernelTLBEntries + TLBInfo.NumDefaultTLBEntries - 1,
        TLBInfo.NumKernelTLBEntries + TLBInfo.NumDefaultTLBEntries,
        TLBInfo.NumKernelTLBEntries + TLBInfo.NumDefaultTLBEntries + TLBInfo.NumExtendedTLBEntries - 1
    );
    // CP0 Wired is cleared before installing the kernel and default mappings.
    __asm__ volatile("mtc0 $0, $6\n\tsync.p" : : : "memory");
    if (TLBInfo.NumKernelTLBEntries >= 49) {
        kprintf("# TLB over flow (1)");
        Exit(1);
    }
    entry = TLBInfo.kernelTLB;
    for (i = 0; i < TLBInfo.NumKernelTLBEntries; i++, entry++) {
        _SetTLBEntry(i, entry->PageMask, entry->EntryHi, entry->EntryLo0, entry->EntryLo1);
    }
    end = i + TLBInfo.NumDefaultTLBEntries;
    if (end >= 49) {
        kprintf("# TLB over flow (2)");
        Exit(1);
    }
    entry = TLBInfo.defaultTLB;
    for (; i < end; i++, entry++) {
        _SetTLBEntry(i, entry->PageMask, entry->EntryHi, entry->EntryLo0, entry->EntryLo1);
    }
    TLBInfo.NumWiredEntries = i;
    __asm__ volatile("mtc0 %0, $6\n\tsync.p" : : "r"(i) : "memory");
    if (TLBInfo.NumExtendedTLBEntries > 0) {
        end = i + TLBInfo.NumExtendedTLBEntries;
        if (end >= 49) {
            kprintf("# TLB over flow (3)");
            Exit(1);
        }
        entry = TLBInfo.extendedTLB;
        for (; i < end; i++, entry++) {
            _SetTLBEntry(i, entry->PageMask, entry->EntryHi, entry->EntryLo0, entry->EntryLo1);
        }
    }
    first_free = i;
    invalid = 0xE0000000 + ((unsigned int)i << 13);
    for (; i < 48; i++, invalid += 0x2000) {
        _SetTLBEntry(i, 0, invalid, 0, 0);
    }
    // Retail returns the first unused slot scaled to an 8 KiB offset.
    return first_free << 13;
}

#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/SetTLBHandler", InitTLB32MB);
#endif
