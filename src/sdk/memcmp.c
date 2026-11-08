#include "string.h"
typedef int quadword_vector __attribute__((mode(V2DI)));

typedef union {
    quadword_vector vector;
    unsigned long halves[2];
} quadword_difference;

int memcmp(const void* a, const void* b, unsigned int n)
{
    const unsigned char* s1 = a;
    const unsigned char* s2 = b;
    const quadword_vector* aligned1;
    const quadword_vector* aligned2;

    if (n >= sizeof(quadword_vector) && !(((unsigned int)s1 | (unsigned int)s2) & (sizeof(quadword_vector) - 1))) {
        aligned1 = (const quadword_vector*)s1;
        aligned2 = (const quadword_vector*)s2;
        while (n >= sizeof(quadword_vector)) {
            quadword_difference difference;

            difference.vector = __builtin_mips5900_pxor(*aligned1, *aligned2);
            if (difference.halves[0] | difference.halves[1]) {
                break;
            }
            aligned1++;
            aligned2++;
            n -= sizeof(quadword_vector);
        }
        s1 = (const unsigned char*)aligned1;
        s2 = (const unsigned char*)aligned2;
    }
    while (n--) {
        if (*s1++ != *s2++) {
            return s1[-1] - s2[-1];
        }
    }
    return 0;
}
