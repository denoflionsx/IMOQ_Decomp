#include "eekernel.h"
#if defined(VERSION_KR) || defined(VERSION_PAL)
#include "string.h"

typedef struct {
    int syscall;
    void* handler;
} SyscallEntry;
#endif

extern int _ExecPS2(void* entry, void* gp, int argc, char* argv[]);
extern void _LoadExecPS2(const char* filename, int argc, char* argv[]);
extern void _Exit(int status);
extern void _ExecOSD(int argc, char* argv[]);

#if defined(VERSION_KR) || defined(VERSION_PAL)
// Kernel memory that holds the arguments of the next program: pointers first, then the text
extern char** _kExecArg;

static int Copy(void* dst, const void* src, unsigned int size)
{
    register int result __asm__("$2");
    register void* destination __asm__("$4") = dst;
    register const void* source __asm__("$5") = src;
    register unsigned int count __asm__("$6") = size;

    __asm__ volatile("addiu $3, $0, 0x5A\n\tsyscall" : "=r"(result) : "r"(destination), "r"(source), "r"(count) : "$3", "memory");
    return result;
}

static int kCopyBytes(void* dst, const void* src, unsigned int size)
{
    unsigned char* destination = dst;
    const unsigned char* source = src;
    unsigned int i;

    for (i = 0; i < size; i++) {
        *destination++ = *source++;
    }

    return 0;
}

static SyscallEntry SysEntry = { 0x5A, kCopyBytes };

static void setup(int syscall, void* handler)
{
    register int number __asm__("$4") = syscall;
    register void* entry __asm__("$5") = handler;

    __asm__ volatile("addiu $3, $0, 0x74\n\tsyscall" : : "r"(number), "r"(entry) : "$2", "$3", "memory");
}

static char* CopyArguments(const char* filename, int argc, char* argv[])
{
    char** entry = _kExecArg;
    char* text = (char*)(entry + 16);
    char* start = text;
    unsigned int size;
    int i;

    setup(SysEntry.syscall, SysEntry.handler);
    if (argc > 15) {
        argc = 15;
    }

    Copy(entry, &text, sizeof(text));
    entry++;
    size = strlen(filename) + 1;
    Copy(text, filename, size);
    text += size;
    for (i = 0; i < argc; i++) {
        Copy(entry, &text, sizeof(text));
        entry++;
        size = strlen(argv[i]) + 1;
        Copy(text, argv[i], size);
        text += size;
    }

    return start;
}
#endif

static void TerminateLibrary(void)
{
    InitTLB();
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
int ExecPS2(void* entry, void* gp, int argc, char* argv[])
{
    CopyArguments("", argc, argv);
    TerminateLibrary();
    return _ExecPS2(entry, gp, argc, _kExecArg + 1);
}

void LoadExecPS2(const char* filename, int argc, char* argv[])
{
    char* name = CopyArguments(filename, argc, argv);

    TerminateLibrary();
    _LoadExecPS2(name, argc, _kExecArg + 1);
}
#else
int ExecPS2(void* entry, void* gp, int argc, char* argv[])
{
    TerminateLibrary();
    return _ExecPS2(entry, gp, argc, argv);
}

void LoadExecPS2(const char* filename, int argc, char* argv[])
{
    TerminateLibrary();
    _LoadExecPS2(filename, argc, argv);
}
#endif

void Exit(int status)
{
    TerminateLibrary();
    _Exit(status);
}

#if defined(VERSION_KR) || defined(VERSION_PAL)
void ExecOSD(int argc, char* argv[])
{
    CopyArguments("", argc, argv);
    TerminateLibrary();
    _ExecOSD(argc, _kExecArg + 1);
}
#else
void ExecOSD(int argc, char* argv[])
{
    TerminateLibrary();
    _ExecOSD(argc, argv);
}
#endif
