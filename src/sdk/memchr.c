#include "string.h"

typedef int quadword_vector __attribute__((mode(V2DI)));
typedef int byte_vector __attribute__((mode(V16QI)));
typedef int halfword_vector __attribute__((mode(V8HI)));

typedef union {
    quadword_vector quadword;
    byte_vector bytes;
    halfword_vector halfwords;
    unsigned long words[2];
} search_buffer;

void* memchr(const void* s, int c, unsigned int n)
{
    const unsigned char* bytes = s;
    const quadword_vector* aligned;
    search_buffer mask;
    search_buffer ones;
    search_buffer high_bits;
    search_buffer difference;
    quadword_vector inverse;

    c = (unsigned char)c;
    if (n >= sizeof(quadword_vector) && !((unsigned int)bytes & (sizeof(quadword_vector) - 1))) {
        aligned = (const quadword_vector*)bytes;
        mask.words[0] = ((unsigned long)c << 8) + c;
        mask.words[1] = 0;
        mask.halfwords = __builtin_mips5900_pcpyh(mask.halfwords);
        mask.quadword = __builtin_mips5900_pcpyld(mask.quadword, mask.quadword);
        ones.words[0] = ones.words[1] = 0x0101010101010101UL;
        high_bits.words[0] = high_bits.words[1] = 0x8080808080808080UL;
        while (n >= sizeof(quadword_vector)) {
            difference.quadword = __builtin_mips5900_pxor(*aligned, mask.quadword);
            inverse = __builtin_mips5900_pnor(difference.quadword, difference.quadword);
            difference.bytes = __builtin_mips5900_psubb(difference.bytes, ones.bytes);
            difference.quadword = __builtin_mips5900_pand(difference.quadword, inverse);
            difference.quadword = __builtin_mips5900_pand(difference.quadword, high_bits.quadword);
            if (difference.words[0] | difference.words[1]) {
                break;
            }
            n -= sizeof(quadword_vector);
            aligned++;
        }
        bytes = (const unsigned char*)aligned;
    }
    while (n--) {
        if (*bytes == c) {
            return (void*)bytes;
        }
        bytes++;
    }
    return 0;
}
