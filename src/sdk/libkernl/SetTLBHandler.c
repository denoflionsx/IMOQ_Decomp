#include "eekernel.h"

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

extern unsigned char tlbsrc[0x328];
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

void* _kTLBRefillHandler = 0;
void* _kDebugHandler[16] = { 0 };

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

static TLBEntry kernelTLB[13] = {
    { 0x00000000, 0x70000000, 0x80000007, 0x00000007 },
    { 0x00006000, 0xFFFF8000, 0x00001E1F, 0x00001F1F },
    { 0x00000000, 0x10000000, 0x00400017, 0x00400053 },
    { 0x00000000, 0x10002000, 0x00400097, 0x004000D7 },
    { 0x00000000, 0x10004000, 0x00400117, 0x00400157 },
    { 0x00000000, 0x10006000, 0x00400197, 0x004001D7 },
    { 0x00000000, 0x10008000, 0x00400217, 0x00400257 },
    { 0x00000000, 0x1000A000, 0x00400297, 0x004002D7 },
    { 0x00000000, 0x1000C000, 0x00400313, 0x00400357 },
    { 0x00000000, 0x1000E000, 0x00400397, 0x004003D7 },
    { 0x0001E000, 0x11000000, 0x00440017, 0x00440415 },
    { 0x0001E000, 0x12000000, 0x00480017, 0x00480415 },
    { 0x01FFE000, 0x1E000000, 0x00780017, 0x007C0017 }
};

static TLBEntry defaultTLB[18] = {
    { 0x0007E000, 0x00080000, 0x0000201F, 0x0000301F },
    { 0x0007E000, 0x00100000, 0x0000401F, 0x0000501F },
    { 0x0007E000, 0x00180000, 0x0000601F, 0x0000701F },
    { 0x001FE000, 0x00200000, 0x0000801F, 0x0000C01F },
    { 0x001FE000, 0x00400000, 0x0001001F, 0x0001401F },
    { 0x001FE000, 0x00600000, 0x0001801F, 0x0001C01F },
    { 0x007FE000, 0x00800000, 0x0002001F, 0x0003001F },
    { 0x007FE000, 0x01000000, 0x0004001F, 0x0005001F },
    { 0x007FE000, 0x01800000, 0x0006001F, 0x0007001F },
    { 0x0007E000, 0x20080000, 0x00002017, 0x00003017 },
    { 0x0007E000, 0x20100000, 0x00004017, 0x00005017 },
    { 0x0007E000, 0x20180000, 0x00006017, 0x00007017 },
    { 0x001FE000, 0x20200000, 0x00008017, 0x0000C017 },
    { 0x001FE000, 0x20400000, 0x00010017, 0x00014017 },
    { 0x001FE000, 0x20600000, 0x00018017, 0x0001C017 },
    { 0x007FE000, 0x20800000, 0x00020017, 0x00030017 },
    { 0x007FE000, 0x21000000, 0x00040017, 0x00050017 },
    { 0x007FE000, 0x21800000, 0x00060017, 0x00070017 }
};

static TLBEntry extendTLB[8] = {
    { 0x0007E000, 0x30100000, 0x0000403F, 0x0000503F },
    { 0x0007E000, 0x30180000, 0x0000603F, 0x0000703F },
    { 0x001FE000, 0x30200000, 0x0000803F, 0x0000C03F },
    { 0x001FE000, 0x30400000, 0x0001003F, 0x0001403F },
    { 0x001FE000, 0x30600000, 0x0001803F, 0x0001C03F },
    { 0x007FE000, 0x30800000, 0x0002003F, 0x0003003F },
    { 0x007FE000, 0x31000000, 0x0004003F, 0x0005003F },
    { 0x007FE000, 0x31800000, 0x0006003F, 0x0007003F }
};

TLBParameters TLBInfo = { 13, 18, 8, 0, kernelTLB, defaultTLB, extendTLB };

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

void InitTLB(void)
{
    if (GetMemorySize() == 0x02000000) {
        InitTLB32MB();
    }
    else {
        _InitTLB();
    }
}

static int InitTLB32MB(void)
{
    // FAKEMATCH: pinned register
    register int i __asm__("$25");
    int n;
    int j;
    const TLBEntry* entry;

    kprintf(
        "# TLB spad=0 kernel=1:%d default=%d:%d extended=%d:%d\n",
        TLBInfo.NumKernelTLBEntries - 1,
        TLBInfo.NumKernelTLBEntries,
        TLBInfo.NumKernelTLBEntries + TLBInfo.NumDefaultTLBEntries - 1,
        TLBInfo.NumKernelTLBEntries + TLBInfo.NumDefaultTLBEntries,
        TLBInfo.NumKernelTLBEntries + TLBInfo.NumDefaultTLBEntries + TLBInfo.NumExtendedTLBEntries - 1
    );

    // Clear CP0 Wired
    __asm__ volatile("mtc0 $0, $6\n\tsync.p" : : : "memory");
    n = TLBInfo.NumKernelTLBEntries;
    i = 0;
    if (n >= 49) {
        kprintf("# TLB over flow (1)");
        Exit(1);
    }

    for (entry = TLBInfo.kernelTLB; i < n; i++, entry++) {
        _SetTLBEntry(i, entry->PageMask, entry->EntryHi, entry->EntryLo0, entry->EntryLo1);
    }

    n = i + TLBInfo.NumDefaultTLBEntries;
    if (n >= 49) {
        kprintf("# TLB over flow (2)");
        Exit(1);
    }

    for (entry = TLBInfo.defaultTLB; i < n; i++, entry++) {
        _SetTLBEntry(i, entry->PageMask, entry->EntryHi, entry->EntryLo0, entry->EntryLo1);
    }

    TLBInfo.NumWiredEntries = i;
    __asm__ volatile("mtc0 %0, $6\n\tsync.p" : : "r"(i) : "memory");
    if (TLBInfo.NumExtendedTLBEntries > 0) {
        n = i + TLBInfo.NumExtendedTLBEntries;
        if (n >= 49) {
            kprintf("# TLB over flow (3)");
            Exit(1);
        }

        for (entry = TLBInfo.extendedTLB; i < n; i++, entry++) {
            _SetTLBEntry(i, entry->PageMask, entry->EntryHi, entry->EntryLo0, entry->EntryLo1);
        }
    }

    for (j = i; j < 48; j++) {
        _SetTLBEntry(j, 0, 0xE0000000 + (j << 13), 0, 0);
    }

    return i;
}
