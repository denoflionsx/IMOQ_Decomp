#include "stdlib.h"

#define SIGABRT 6

extern int raise(int sig);
extern void _exit(int status) __attribute__((noreturn));

void abort(void)
{
    raise(SIGABRT);
    _exit(1);
}
