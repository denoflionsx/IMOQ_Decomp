#line 2 "include/cchalt.h"
#ifndef CCHALT_H
#define CCHALT_H

#include "types.h"

#ifndef __MWERKS__
// MWCC's nop intrinsic
inline void __I_nop()
{
}
#endif

// Halts with a null store
inline void ccHalt()
{
    *reinterpret_cast<s32*>(0) = 0;
    __I_nop();
}

// The same halt as one statement; Metrowerks code spells it in assembly
#ifdef __MWERKS__
#define CC_HALT() asm { sw zero, 0(zero); nop }
#else
#define CC_HALT() ccHalt();
#endif

#endif
