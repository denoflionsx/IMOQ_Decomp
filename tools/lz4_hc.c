// Thread-safe Standard LZ4 Frame (magic 0x184D2204, FLG=0x60, BD=0x40) compressor
// and reference verifier for the .hack//IMOQ 4-in-1 Super-ROM build pipeline.
//
// Emits standard independent blocks capped at 32 KiB (0x8000 bytes) so the PS2
// ccRingBufferTh (32 KiB blocks) can decompress every block zero-copy directly
// into its ring buffer slots with zero extra heap allocation or memcpy.

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define LZ4_BLOCK_SIZE 32768
#define HASH_BITS 15
#define HASH_SIZE (1 << HASH_BITS)
#define MIN_MATCH 4
#define MAX_DIST 32767
#define MFLIMIT 12
#define LASTLITERALS 5

static inline uint32_t read32(const uint8_t* p)
{
    uint32_t v;
    memcpy(&v, p, 4);
    return v;
}

static inline uint32_t hash4(uint32_t v)
{
    return (v * 2654435761U) >> (32 - HASH_BITS);
}

static inline uint8_t* emit_len(uint8_t* op, uint32_t len)
{
    while (len >= 255U) {
        *op++ = 255;
        len -= 255U;
    }
    *op++ = (uint8_t)len;
    return op;
}

static int lz4_compress_hc_block(
    const uint8_t* src,
    int src_len,
    uint8_t* dst,
    int dst_cap,
    int max_chain,
    int32_t* head,
    int32_t* chain
)
{
    memset(head, -1, sizeof(int32_t) * HASH_SIZE);

    uint8_t* op = dst;
    uint8_t* const oend = dst + dst_cap;
    int anchor = 0;
    int ip = 0;
    const int mflimit = src_len - MFLIMIT;
    const int matchlimit = src_len - LASTLITERALS;

    if (src_len < MFLIMIT + 1) {
        goto emit_last;
    }

    while (ip <= mflimit) {
        uint32_t h = hash4(read32(src + ip));
        int cur = head[h];
        chain[ip] = cur;
        head[h] = ip;

        int best_len = 0;
        int best_off = 0;
        int steps = max_chain;
        while (cur >= 0 && (ip - cur) <= MAX_DIST && steps-- > 0) {
            if (best_len == 0 || src[cur + best_len] == src[ip + best_len]) {
                if (read32(src + cur) == read32(src + ip)) {
                    int ml = MIN_MATCH;
                    while (ip + ml < matchlimit && src[cur + ml] == src[ip + ml]) {
                        ml++;
                    }
                    if (ml > best_len) {
                        best_len = ml;
                        best_off = ip - cur;
                        if (ip + ml >= matchlimit) {
                            break;
                        }
                    }
                }
            }
            cur = chain[cur];
        }

        if (best_len >= MIN_MATCH) {
            // Lazy evaluation: check ip+1 for a strictly better match (+2 bytes)
            if (ip + 1 <= mflimit) {
                uint32_t h1 = hash4(read32(src + ip + 1));
                int cur1 = head[h1];
                int best1 = 0;
                int s1 = max_chain >> 1;
                if (s1 < 4) {
                    s1 = 4;
                }
                while (cur1 >= 0 && (ip + 1 - cur1) <= MAX_DIST && s1-- > 0) {
                    if (src[cur1 + best_len] == src[ip + 1 + best_len] && read32(src + cur1) == read32(src + ip + 1)) {
                        int ml = MIN_MATCH;
                        while (ip + 1 + ml < matchlimit && src[cur1 + ml] == src[ip + 1 + ml]) {
                            ml++;
                        }
                        if (ml > best1) {
                            best1 = ml;
                            if (ml >= best_len + 2) {
                                break;
                            }
                        }
                    }
                    cur1 = chain[cur1];
                }
                if (best1 >= best_len + 2) {
                    ip++;
                    continue;
                }
            }

            int lit_len = ip - anchor;
            int ml_code = best_len - MIN_MATCH;
            if (op + 1 + lit_len + (lit_len / 255) + 2 + (ml_code / 255) + 16 > oend) {
                return 0;
            }

            uint8_t* token = op++;
            if (lit_len >= 15) {
                *token = 0xF0;
                op = emit_len(op, (uint32_t)(lit_len - 15));
            }
            else {
                *token = (uint8_t)(lit_len << 4);
            }
            if (lit_len > 0) {
                memcpy(op, src + anchor, (size_t)lit_len);
                op += lit_len;
            }
            *op++ = (uint8_t)(best_off & 0xFF);
            *op++ = (uint8_t)((best_off >> 8) & 0xFF);
            if (ml_code >= 15) {
                *token |= 0x0F;
                op = emit_len(op, (uint32_t)(ml_code - 15));
            }
            else {
                *token |= (uint8_t)ml_code;
            }

            int next_ip = ip + best_len;
            anchor = next_ip;
            if (next_ip > mflimit) {
                ip = next_ip;
                break;
            }
            for (int k = ip + 1; k < next_ip; k++) {
                uint32_t hk = hash4(read32(src + k));
                chain[k] = head[hk];
                head[hk] = k;
            }
            ip = next_ip;
        }
        else {
            ip++;
        }
    }

emit_last:
    {
        int lit_len = src_len - anchor;
        if (op + 1 + lit_len + (lit_len / 255) + 2 > oend) {
            return 0;
        }
        if (lit_len >= 15) {
            *op++ = 0xF0;
            op = emit_len(op, (uint32_t)(lit_len - 15));
        }
        else {
            *op++ = (uint8_t)(lit_len << 4);
        }
        if (lit_len > 0) {
            memcpy(op, src + anchor, (size_t)lit_len);
            op += lit_len;
        }
    }
    return (int)(op - dst);
}

// Standard LZ4 Frame header checksum: (XXH32(FLG+BD, seed=0) >> 8) & 0xFF
static uint8_t lz4_header_checksum(uint8_t flg, uint8_t bd)
{
    const uint8_t b[2] = { flg, bd };
    uint32_t h = 374761393U + 2U;
    for (int i = 0; i < 2; i++) {
        h += b[i] * 374761393U;
        h = ((h << 11) | (h >> 21)) * 2654435761U;
    }
    h ^= h >> 15;
    h *= 2246822519U;
    h ^= h >> 13;
    h *= 3266489917U;
    h ^= h >> 16;
    return (uint8_t)((h >> 8) & 0xFF);
}

#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT __attribute__((visibility("default")))
#endif

// Thread-safe Standard LZ4 Frame compressor (32 KiB independent blocks, no checksums).
EXPORT int lz4_frame_compress(const uint8_t* src, int src_len, uint8_t* dst, int dst_cap, int max_chain)
{
    if (dst_cap < 15) {
        return -1;
    }

    int32_t* work = (int32_t*)malloc(sizeof(int32_t) * (HASH_SIZE + LZ4_BLOCK_SIZE) + LZ4_BLOCK_SIZE + 1024);
    if (!work) {
        return -1;
    }
    int32_t* head = work;
    int32_t* chain = head + HASH_SIZE;
    uint8_t* blk_buf = (uint8_t*)(chain + LZ4_BLOCK_SIZE);

    uint8_t* op = dst;
    uint8_t* const oend = dst + dst_cap;

    // 7-byte Standard LZ4 Frame header: Magic + FLG(0x60: v01, B.Indep=1) + BD(0x40: max 64KiB) + HC
    *op++ = 0x04;
    *op++ = 0x22;
    *op++ = 0x4D;
    *op++ = 0x18;
    const uint8_t flg = 0x60;
    const uint8_t bd = 0x40;
    *op++ = flg;
    *op++ = bd;
    *op++ = lz4_header_checksum(flg, bd);

    int pos = 0;
    while (pos < src_len) {
        int chunk = src_len - pos;
        if (chunk > LZ4_BLOCK_SIZE) {
            chunk = LZ4_BLOCK_SIZE;
        }
        int csz = lz4_compress_hc_block(src + pos, chunk, blk_buf, chunk - 1, max_chain, head, chain);
        if (csz > 0 && csz < chunk) {
            if (op + 4 + csz + 4 > oend) {
                free(work);
                return -1;
            }
            uint32_t hdr = (uint32_t)csz;
            memcpy(op, &hdr, 4);
            op += 4;
            memcpy(op, blk_buf, (size_t)csz);
            op += csz;
        }
        else {
            // Uncompressed block (flag 0x80000000): zero CPU overhead for ADPCM blocks on PS2
            if (op + 4 + chunk + 4 > oend) {
                free(work);
                return -1;
            }
            uint32_t hdr = 0x80000000U | (uint32_t)chunk;
            memcpy(op, &hdr, 4);
            op += 4;
            memcpy(op, src + pos, (size_t)chunk);
            op += chunk;
        }
        pos += chunk;
    }

    // EndMark = 0x00000000
    uint32_t zero = 0;
    memcpy(op, &zero, 4);
    op += 4;

    free(work);
    return (int)(op - dst);
}

// Reference Standard LZ4 Frame decompressor (matches src/system/ungzip.cpp semantics).
EXPORT int lz4_frame_decompress(const uint8_t* src, int src_len, uint8_t* dst, int dst_cap)
{
    if (src_len < 11) {
        return -1;
    }
    if (src[0] != 0x04 || src[1] != 0x22 || src[2] != 0x4D || src[3] != 0x18) {
        return -1;
    }
    const uint8_t flg = src[4];
    int ip = 7;
    if (flg & 0x08) {
        ip += 8; // Content Size
    }
    if (flg & 0x01) {
        ip += 4; // Dict ID
    }
    const int has_bchk = (flg & 0x10) != 0;

    int op = 0;
    while (ip + 4 <= src_len) {
        uint32_t bhdr;
        memcpy(&bhdr, src + ip, 4);
        ip += 4;
        if (bhdr == 0) {
            return op;
        }
        const int uncomp = (bhdr & 0x80000000U) != 0;
        const int bsz = (int)(bhdr & 0x7FFFFFFFU);
        if (ip + bsz > src_len) {
            return -1;
        }
        if (uncomp) {
            if (op + bsz > dst_cap) {
                return -1;
            }
            memcpy(dst + op, src + ip, (size_t)bsz);
            ip += bsz;
            op += bsz;
        }
        else {
            const int bend = ip + bsz;
            const int blk_start = op;
            while (ip < bend) {
                const uint8_t tok = src[ip++];
                int lit = tok >> 4;
                if (lit == 15) {
                    uint8_t s;
                    do {
                        if (ip >= bend) {
                            return -1;
                        }
                        s = src[ip++];
                        lit += s;
                    } while (s == 255);
                }
                if (ip + lit > bend || op + lit > dst_cap) {
                    return -1;
                }
                if (lit > 0) {
                    memcpy(dst + op, src + ip, (size_t)lit);
                    ip += lit;
                    op += lit;
                }
                if (ip >= bend) {
                    break;
                }
                if (ip + 2 > bend) {
                    return -1;
                }
                const int off = src[ip] | (src[ip + 1] << 8);
                ip += 2;
                if (off <= 0 || op - off < blk_start) {
                    return -1;
                }
                int ml = (tok & 0x0F) + 4;
                if ((tok & 0x0F) == 15) {
                    uint8_t s;
                    do {
                        if (ip >= bend) {
                            return -1;
                        }
                        s = src[ip++];
                        ml += s;
                    } while (s == 255);
                }
                if (op + ml > dst_cap) {
                    return -1;
                }
                if (off >= ml) {
                    memcpy(dst + op, dst + op - off, (size_t)ml);
                    op += ml;
                }
                else {
                    int mpos = op - off;
                    for (int k = 0; k < ml; k++) {
                        dst[op++] = dst[mpos++];
                    }
                }
            }
        }
        if (has_bchk) {
            ip += 4;
        }
    }
    return -1;
}
