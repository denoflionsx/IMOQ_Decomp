// ccClump's inline chunk constructor. It lives apart from libcc3d.h because
// defining it in that class changes other files' code (a compiler bug: see
// MQCompiler_Decomp/answers.md, round 2, 1c). Include it only where used.
#ifndef LIBCC3D_CLUMP_H
#define LIBCC3D_CLUMP_H

#include "system/libcc3d.h"

inline ccClump::ccClump(ccClumpChunk* chunk)
{
    Init(chunk);
}

#endif
