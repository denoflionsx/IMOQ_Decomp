#include "eekernel.h"

extern int _ExecPS2(void* entry, void* gp, int argc, char* argv[]);
extern void _LoadExecPS2(const char* filename, int argc, char* argv[]);
extern void _Exit(int status);
extern void _ExecOSD(int argc, char* argv[]);

static void TerminateLibrary(void)
{
    InitTLB();
}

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

void Exit(int status)
{
    TerminateLibrary();
    _Exit(status);
}

void ExecOSD(int argc, char* argv[])
{
    TerminateLibrary();
    _ExecOSD(argc, argv);
}
