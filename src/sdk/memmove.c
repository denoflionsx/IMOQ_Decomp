#include "string.h"
#include "eetypes.h"

void* memmove(void* dst, const void* src, unsigned int n)
{
    unsigned char* bytes_dst = dst;
    const unsigned char* bytes_src = src;
    u_long128* quads_dst;
    const u_long128* quads_src;
    unsigned long* words_dst;
    const unsigned long* words_src;
    int len = n;

    if (bytes_src < bytes_dst && bytes_dst < bytes_src + len) {
        bytes_dst += len;
        bytes_src += len;
        while (len--) {
            *--bytes_dst = *--bytes_src;
        }
    }
    else {
        if (len >= 2 * sizeof(u_long128) && !(((unsigned int)bytes_src | (unsigned int)bytes_dst) & (sizeof(u_long128) - 1))) {
            quads_dst = (u_long128*)bytes_dst;
            quads_src = (const u_long128*)bytes_src;
            do {
                len -= 2 * sizeof(u_long128);
                *quads_dst++ = *quads_src++;
                *quads_dst++ = *quads_src++;
            } while (len >= 2 * sizeof(u_long128));
            words_dst = (unsigned long*)quads_dst;
            words_src = (const unsigned long*)quads_src;
            if (len >= sizeof(unsigned long)) {
                do {
                    len -= sizeof(unsigned long);
                    *words_dst++ = *words_src++;
                } while (len >= sizeof(unsigned long));
            }
            bytes_dst = (unsigned char*)words_dst;
            bytes_src = (const unsigned char*)words_src;
        }
        while (len--) {
            *bytes_dst++ = *bytes_src++;
        }
    }
    return dst;
}
