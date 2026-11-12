#ifndef EETYPES_H
#define EETYPES_H

typedef unsigned long u_long;
#if __GNUC__ >= 3
// Current GCC aligns 128-bit integers to 8 bytes in the EABI; the EE aligns them to 16
typedef unsigned int u_long128 __attribute__((mode(TI), aligned(16)));
#else
typedef unsigned int u_long128 __attribute__((mode(TI)));
#endif

#endif
