#line 2 "include/ccinterrupt.h"
#ifndef CCINTERRUPT_H
#define CCINTERRUPT_H

#include "eekernel.h"

static inline void RestoreInterrupts(int enabled)
{
    if (enabled) {
        EIntr();
    }
}

#endif
