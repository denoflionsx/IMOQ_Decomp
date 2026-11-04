// Inline members of ccClump and ccModel. They live apart from libcc3d.h
// because defining them in those classes changes other files' code (a compiler
// bug: see MQCompiler_Decomp/answers.md, round 2, 1c). Include this only where
// they are used. SetHitMatrix's name is ours.
#ifndef LIBCC3D_CLUMP_H
#define LIBCC3D_CLUMP_H

#include "libvu0.h"
#include "system/libcc3d.h"
#include "system/libhit.h"

inline ccClump::ccClump(ccClumpChunk* chunk)
{
    Init(chunk);
}

inline ccModel::ccModel(ccModelChunk* chunk)
{
    Init(chunk, 0, 0);
}

inline void ccModel::SetHitMatrix(float m[4][4])
{
    if (hit) {
        sceVu0CopyMatrix(hit->rm, m);
        sceVu0InversMatrix(hit->im, m);
    }
}

#endif
