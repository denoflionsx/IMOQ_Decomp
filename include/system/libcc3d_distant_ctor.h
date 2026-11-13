#line 2 "D:\\usr\\RpgUS\\prog\\system\\libcc3d_distant_ctor.h"
#ifndef LIBCC3D_DISTANT_CTOR_H
#define LIBCC3D_DISTANT_CTOR_H

#include "system/libcc3d.h"

inline ccDistantLight::ccDistantLight()
    : ccLight(1, 0)
{
    Init(0);
}

#endif
