#line 2 "D:\\usr\\RpgUS\\prog\\source\\vector.h"
#ifndef VECTOR_H
#define VECTOR_H

// Stores vf0: (0, 0, 0, 1)
#define ZERO_VECTOR(v) __asm__ volatile("sqc2 $vf0, 0x0(%0)" : : "r"(v))

inline void ClearVector(float* v)
{
    ZERO_VECTOR(v);
}

#endif
