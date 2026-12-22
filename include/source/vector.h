#line 2 "D:\\usr\\RpgUS\\prog\\source\\vector.h"
#ifndef VECTOR_H
#define VECTOR_H

#include "types.h"

// Stores vf0: (0, 0, 0, 1)
#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

inline void sceVu0UnitVector(float* v)
{
    ZERO_VECTOR(v);
}

// VU0 float to fixed point, 12 fraction bits
#if defined(VERSION_KR) || defined(VERSION_PAL)
inline int Ftoi12(float f)
#else
inline slong Ftoi12(float f)
#endif
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int fixed_point = 0;
#else
    slong fixed_point;
#endif

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi12.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0" : "=r"(fixed_point) : "r"(f));
    return fixed_point;
}

inline void ZeroVector(float* v)
{
    __asm__ volatile("sq $0, 0x0(%0)" : : "r"(v));
}

inline int Ftoi0(float f)
{
#if defined(VERSION_KR) || defined(VERSION_PAL)
    int i = 0;
#else
    int i;
#endif

    __asm__ volatile("qmtc2.ni %1, $vf1; vftoi0.x $vf1, $vf1; qmfc2.ni %0, $vf1; dsll32 %0, %0, 0; dsra32 %0, %0, 0" : "=r"(i) : "r"(f));
    return i;
}

#endif
