#line 2 "D:\\usr\\RpgUS\\prog\\system\\libcc3d_clump.h"
// Separate from libcc3d.h to keep MWCC literal order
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
