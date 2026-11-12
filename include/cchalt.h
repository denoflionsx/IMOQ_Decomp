#ifndef CCHALT_H
#define CCHALT_H

#include "types.h"

// Halts with a null store
inline void ccHalt()
{
    *reinterpret_cast<s32*>(0) = 0;
    __I_nop();
}

#endif
