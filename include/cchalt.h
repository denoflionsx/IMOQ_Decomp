#ifndef CCHALT_H
#define CCHALT_H

#include "types.h"

// Intentional null store followed by nop.
inline void ccHalt()
{
    *reinterpret_cast<s32*>(0) = 0;
    __I_nop();
}

#endif
