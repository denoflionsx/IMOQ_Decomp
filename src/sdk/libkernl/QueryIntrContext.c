#include "eekernel.h"

#define T3_MODE ((volatile unsigned int*)0x10001810)

typedef struct {
    int syscall;
    void* handler;
} SyscallEntry;

static int kCopy(void* dst, const void* src, unsigned int size);

static SyscallEntry SysEntry[8] = {
    { 0x5A, kCopy },
    { 0x5B, (void*)0x80076000 },
    { 0xFC, 0 },
    { 0xFE, 0 },
    { 0xFD, 0 },
    { 0xFF, 0 },
    { 0x12C, 0 },
    { 8, 0 }
};

extern unsigned char srcfile[0x740];
extern unsigned char eenull[0x28];

extern int _DisableIntc(int cause);
extern int _EnableIntc(int cause);
extern int _DisableDmac(int channel);
extern int _EnableDmac(int channel);
extern int _iEnableIntc(int cause);
extern int _iDisableIntc(int cause);
extern int _iEnableDmac(int channel);
extern int _iDisableDmac(int channel);

int QueryIntrContext(void)
{
    int status;

    __asm__ volatile("mfc0 %0,$12" : "=r"(status));
    return (status ^ 1) & 1;
}

int DisableIntc(int cause)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _DisableIntc(cause);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int EnableIntc(int cause)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _EnableIntc(cause);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int DisableDmac(int channel)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _DisableDmac(channel);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int EnableDmac(int channel)
{
    int enabled;
    int result;

    __asm__ volatile("mfc0 %0,$12" : "=r"(enabled));
    enabled &= 0x10000;
    if (enabled) {
        DIntr();
    }

    result = _EnableDmac(channel);
    __asm__ volatile("sync" : : : "memory");
    if (enabled) {
        EIntr();
    }

    return result;
}

int iEnableIntc(int cause)
{
    int result = _iEnableIntc(cause);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

int iDisableIntc(int cause)
{
    int result = _iDisableIntc(cause);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

int iEnableDmac(int channel)
{
    int result = _iEnableDmac(channel);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

int iDisableDmac(int channel)
{
    int result = _iDisableDmac(channel);

    __asm__ volatile("sync" : : : "memory");
    return result;
}

static void setup(int syscall, void* handler)
{
    register int number __asm__("$4") = syscall;
    register void* entry __asm__("$5") = handler;

    __asm__ volatile("addiu $3, $0, 0x74\n\tsyscall" : : "r"(number), "r"(entry) : "$2", "$3", "memory");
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

static void* GetEntryAddress(int syscall)
{
    register void* result __asm__("$2");
    register int number __asm__("$4") = syscall;

    __asm__ volatile("addiu $3, $0, 0x5B\n\tsyscall" : "=r"(result) : "r"(number) : "$3", "memory");
    return result;
}

void InitAlarm(void)
{
    unsigned int i;

    if (!(*T3_MODE & 0x100)) {
        setup(SysEntry[0].syscall, SysEntry[0].handler);
        Copy((void*)0x80076000, srcfile, sizeof(srcfile));
        Copy((void*)0x82000, eenull, sizeof(eenull));
        FlushCache(0);
        FlushCache(2);
        setup(SysEntry[1].syscall, SysEntry[1].handler);
        for (i = 2; i < 8; i++) {
            setup(SysEntry[i].syscall, GetEntryAddress(SysEntry[i].syscall));
        }
    }
}
