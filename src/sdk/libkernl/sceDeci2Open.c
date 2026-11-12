/*
 * PS2DEV Open Source Project.
 * Licenced under Academic Free License version 2.0.
 * See licenses/AFL-2.0.txt.
 */
#include "deci2.h"

static char userarea[48];

extern int Deci2Call(int call, void* args);

int sceDeci2Open(unsigned short protocol, void* opt, void (*handler)(int event, int param, void* opt))
{
    unsigned int args[4];

    args[0] = protocol & 0xFFFF;
    args[1] = (unsigned int)opt;
    args[2] = (unsigned int)handler;
    args[3] = (unsigned int)userarea | 0x20000000;
    return Deci2Call(1, args);
}

int sceDeci2Close(int s)
{
    unsigned int args[4];

    args[0] = s;
    return Deci2Call(2, args);
}

int sceDeci2ReqSend(int s, char dest)
{
    unsigned int args[4];

    args[0] = s;
    args[1] = dest;
    return Deci2Call(3, args);
}

void sceDeci2Poll(int s)
{
    unsigned int args[4];

    args[0] = s;
    Deci2Call(4, args);
}

int sceDeci2ExRecv(int s, void* buf, unsigned short len)
{
    unsigned int args[4];

    args[0] = s;
    args[1] = (unsigned int)buf;
    args[2] = len & 0xFFFF;
    return Deci2Call(-5, args);
}

int sceDeci2ExSend(int s, void* buf, unsigned short len)
{
    unsigned int args[4];

    args[0] = s;
    args[1] = (unsigned int)buf;
    args[2] = len & 0xFFFF;
    return Deci2Call(-6, args);
}

int sceDeci2ExReqSend(int s, char dest)
{
    unsigned int args[4];

    args[0] = s;
    args[1] = dest;
    return Deci2Call(-7, args);
}

int sceDeci2ExLock(int s)
{
    unsigned int args[4];

    args[0] = s;
    return Deci2Call(-8, args);
}

int sceDeci2ExUnLock(int s)
{
    unsigned int args[4];

    args[0] = s;
    return Deci2Call(-9, args);
}

int kputs(char* s)
{
    unsigned int args[4];

    args[0] = (unsigned int)s;
    return Deci2Call(16, args);
}
