#include "eekernel.h"
#include "osd_config.h"

typedef struct {
    int syscall;
    void* handler;
} SysEntry;

static int kCopy(void* dst, const void* src, unsigned int size);

static SysEntry SysExecPS2Entry[3] = {
    { 0x5A, kCopy },
    { 0x5B, (void*)0x80074000 },
    { (int)0xFFFFC402, 0 }
};
static char __ps2_libinfo___2F8E60[16] = "PsIIlibsdr  2400";

extern unsigned char osdsrc[0x7A8];

static void setup(int syscall, void* handler);
static int Copy(void* dst, const void* src, unsigned int size);
static void* GetEntryAddress(int syscall);
int PatchIsNeeded(void);
void InitExecPS2(void);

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

int PatchIsNeeded(void)
{
    ConfigParam old_config;
    ConfigParam config;

    GetOsdConfigParam(&old_config);
    config = old_config;
    config.version = 1;
    SetOsdConfigParam(&config);
    GetOsdConfigParam(&config);
    SetOsdConfigParam(&old_config);
    return config.version == 0;
}

void InitExecPS2(void)
{
    unsigned int i;

    if (PatchIsNeeded()) {
        setup(SysExecPS2Entry[0].syscall, SysExecPS2Entry[0].handler);
        Copy((void*)0x80074000, osdsrc, sizeof(osdsrc));
        FlushCache(0);
        FlushCache(2);
        setup(SysExecPS2Entry[1].syscall, SysExecPS2Entry[1].handler);
        for (i = 2; i < 3; i++) {
            setup(SysExecPS2Entry[i].syscall, GetEntryAddress(SysExecPS2Entry[i].syscall));
        }
    }
}
