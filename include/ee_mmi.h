#ifndef EE_MMI_H
#define EE_MMI_H

#include "eetypes.h"

static inline u_long128 ee_pcpyld(unsigned long a, unsigned long b)
{
    u_long128 result;

    __asm__("pcpyld %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline u_long128 ee_psubb(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("psubb %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline u_long128 ee_psubw(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("psubw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline u_long128 ee_pnot(u_long128 a)
{
    u_long128 result;

    __asm__("pnor %0,$0,%1" : "=r"(result) : "r"(a));
    return result;
}

static inline u_long128 ee_pand(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("pand %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline u_long128 ee_pxor(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("pxor %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static inline unsigned long ee_reduce_or(u_long128 a)
{
    unsigned long upper;
    unsigned long result;

    __asm__("pcpyud %0,%2,%2\n\tor %1,%2,%0" : "=&r"(upper), "=r"(result) : "r"(a));
    return result;
}

#endif
