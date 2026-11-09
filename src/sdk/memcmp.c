#include "string.h"
#include "ee_mmi.h"

int memcmp(const void* a, const void* b, unsigned int n)
{
    const unsigned char* s1 = a;
    const unsigned char* s2 = b;

    if (n >= sizeof(u_long128) && !(((unsigned int)s1 | (unsigned int)s2) & (sizeof(u_long128) - 1))) {
        do {
            u_long128 difference = ee_pxor(*(const u_long128*)s1, *(const u_long128*)s2);

            s1 += sizeof(u_long128);
            if (ee_reduce_or(difference)) {
                s1 -= sizeof(u_long128);
                break;
            }
            s2 += sizeof(u_long128);
            n -= sizeof(u_long128);
        } while (n >= sizeof(u_long128));
    }
    while (n--) {
        if (*s1 != *s2) {
            return *s1 - *s2;
        }
        s1++;
        s2++;
    }
    return 0;
}
