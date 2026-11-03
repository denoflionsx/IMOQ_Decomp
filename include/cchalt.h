// Fatal-error halt shared by the system code.
#ifndef CCHALT_H
#define CCHALT_H

#include "types.h"

// Halt by writing to address 0. The original has a nop after the store;
// __I_nop() (the compiler's nop intrinsic) reproduces it.
inline void ccHalt()
{
    *reinterpret_cast<s32*>(0) = 0;
    __I_nop();
}

#endif
