#include "string.h"
typedef int halfword_vector __attribute__((mode(V8HI)));
typedef int quadword_vector __attribute__((mode(V2DI)));
typedef union {
    halfword_vector halfwords;
    quadword_vector quadword;
    unsigned long words[2];
} fill_buffer;

void* memset(void* dst, int c, unsigned int n)
{
    unsigned char* bytes_dst = dst;
    unsigned long* words_dst;
    quadword_vector* quads_dst;
    fill_buffer buffer;
    quadword_vector wide_buffer;
    unsigned long byte;

    if (n >= sizeof(unsigned long) && !((unsigned int)bytes_dst & (sizeof(quadword_vector) - 1))) {
        words_dst = (unsigned long*)bytes_dst;
        byte = (unsigned char)c;
        buffer.words[0] = (byte << 8) | byte;
        buffer.words[1] = 0;
        buffer.halfwords = __builtin_mips5900_pcpyh(buffer.halfwords);
        if (n >= 2 * sizeof(quadword_vector)) {
            wide_buffer = __builtin_mips5900_pcpyld(buffer.quadword, buffer.quadword);
            quads_dst = (quadword_vector*)words_dst;
            do {
                *quads_dst++ = wide_buffer;
                n -= 2 * sizeof(quadword_vector);
                *quads_dst++ = wide_buffer;
            } while (n >= 2 * sizeof(quadword_vector));
            words_dst = (unsigned long*)quads_dst;
        }
        while (n >= sizeof(unsigned long)) {
            *words_dst++ = buffer.words[0];
            n -= sizeof(unsigned long);
        }
        bytes_dst = (unsigned char*)words_dst;
    }
    while (n--) {
        *bytes_dst++ = c;
    }
    return dst;
}
