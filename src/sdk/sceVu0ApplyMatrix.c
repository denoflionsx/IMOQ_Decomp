#include "include_asm.h"
#include "libvu0.h"
#include "eetypes.h"
#include "ieee_words.h"

// VU macro-mode arithmetic uses caller-saved VF4..VF12, ACC, Q, and status flags.
#define VU_OP(op) __asm__ volatile(op)
#define VU_LOAD(reg, ptr, offset) __asm__ volatile("lqc2 $vf" #reg "," #offset "(%0)" : : "r"(ptr) : "memory")
#define VU_STORE(reg, ptr, offset) __asm__ volatile("sqc2 $vf" #reg "," #offset "(%0)" : : "r"(ptr) : "memory")
// The scalar bridge uses the native library's caller-saved t0 scratch register.
#define VU_SET_FLOAT(reg, value) __asm__ volatile("mfc1 $8,%0\n\tqmtc2 $8,$vf" #reg : : "f"(value) : "$8")
#define VU_SET(reg, value) __asm__ volatile("qmtc2 %0,$vf" #reg : : "r"(value))

#define VIF0_MARK ((volatile unsigned int*)0x10003830)
#define VIF0_ERR ((volatile unsigned int*)0x10003820)
#define VIF0_FBRST ((volatile unsigned int*)0x10003810)
#define VIF0_FIFO ((volatile u_long128*)0x10004000)

static float S5432[4] __attribute__((aligned(16))) = {
    0.0000026018869903055019676685333251953125f,
    -0.000198074136278592050075531005859375f,
    0.00833302550017833709716796875f,
    -0.166666567325592041015625f,
};

void sceVu0DivVectorXYZ(float v0[4], float v1[4], float q);
void sceVu0InterVector(float v0[4], float v1[4], float v2[4], float r);
void sceVu0MulVector(float v0[4], float v1[4], float v2[4]);
void sceVu0ITOF4Vector(float v0[4], int v1[4]);
void sceVu0ClampVector(float v0[4], float v1[4], float min, float max);
void sceVu0CameraMatrix(float m[4][4], float p[4], float zd[4], float yd[4]);
void sceVu0ViewScreenMatrix(float m[4][4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);
void sceVu0DropShadowMatrix(float m[4][4], float lp[4], float a, float b, float c, int mode);
// Counts are positive; retail executes the first vector before decrementing n.
void sceVu0RotTransPersN(int v0[][4], float m0[4][4], float v1[][4], int n, int mode);
void sceVu0CopyVectorXYZ(float v0[4], float v1[4]);
// XYZ interpolation retains v1.w.
void sceVu0InterVectorXYZ(float v0[4], float v1[4], float v2[4], float r);
void sceVu0ScaleVectorXYZ(float v0[4], float v1[4], float s);
int sceVu0ClipScreen(float v0[4]);
int sceVu0ClipScreen3(float v0[4], float v1[4], float v2[4]);
int sceVu0ClipAll(float minv[4], float maxv[4], float ms[4][4], float vm[][4], int n);
void sceVpu0Reset(void);

static __inline__ u_long128 vu_pextlw(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("pextlw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static __inline__ u_long128 vu_pextuw(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("pextuw %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static __inline__ u_long128 vu_pcpyld(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("pcpyld %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static __inline__ u_long128 vu_pcpyud(u_long128 a, u_long128 b)
{
    u_long128 result;

    __asm__("pcpyud %0,%1,%2" : "=r"(result) : "r"(a), "r"(b));
    return result;
}

static __inline__ unsigned int vu_float_word(float value)
{
    unsigned int word;

    GET_FLOAT_WORD(word, value);
    return word;
}

void sceVu0ApplyMatrix(float v0[4], float m0[4][4], float v1[4])
{
    VU_LOAD(4, m0, 0);
    VU_LOAD(5, m0, 16);
    VU_LOAD(6, m0, 32);
    VU_LOAD(7, m0, 48);
    VU_LOAD(8, v1, 0);
    VU_OP("vmulax.xyzw ACC,$vf4,$vf8x");
    VU_OP("vmadday.xyzw ACC,$vf5,$vf8y");
    VU_OP("vmaddaz.xyzw ACC,$vf6,$vf8z");
    VU_OP("vmaddw.xyzw $vf9,$vf7,$vf8w");
    VU_STORE(9, v0, 0);
}

#ifdef NON_MATCHING
void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4])
{
    int i;

    VU_LOAD(4, m1, 0);
    VU_LOAD(5, m1, 16);
    VU_LOAD(6, m1, 32);
    VU_LOAD(7, m1, 48);
    for (i = 0; i < 4; i++) {
        VU_LOAD(8, m2[i], 0);
        VU_OP("vmulax.xyzw ACC,$vf4,$vf8x");
        VU_OP("vmadday.xyzw ACC,$vf5,$vf8y");
        VU_OP("vmaddaz.xyzw ACC,$vf6,$vf8z");
        VU_OP("vmaddw.xyzw $vf9,$vf7,$vf8w");
        VU_STORE(9, m0[i], 0);
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0MulMatrix);
#endif

void sceVu0OuterProduct(float v0[4], float v1[4], float v2[4])
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_OP("vopmula.xyz ACC,$vf4,$vf5");
    VU_OP("vopmsub.xyz $vf6,$vf5,$vf4");
    VU_OP("vsub.w $vf6,$vf6,$vf6");
    VU_STORE(6, v0, 0);
}

float sceVu0InnerProduct(float v0[4], float v1[4])
{
    float result;

    VU_LOAD(4, v0, 0);
    VU_LOAD(5, v1, 0);
    VU_OP("vmul.xyz $vf5,$vf4,$vf5");
    VU_OP("vaddy.x $vf5,$vf5,$vf5y");
    VU_OP("vaddz.x $vf5,$vf5,$vf5z");
    __asm__ volatile("qmfc2 $2,$vf5\n\tmtc1 $2,%0" : "=f"(result) : : "$2");
    return result;
}

#ifdef NON_MATCHING
void sceVu0Normalize(float v0[4], float v1[4])
{
    VU_LOAD(4, v1, 0);
    VU_OP("vmul.xyz $vf5,$vf4,$vf4");
    VU_OP("vaddy.x $vf5,$vf5,$vf5y");
    VU_OP("vaddz.x $vf5,$vf5,$vf5z");
    VU_OP("vsqrt Q,$vf5x");
    VU_OP("vwaitq");
    VU_OP("vaddq.x $vf5,$vf0,Q");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vdiv Q,$vf0w,$vf5x");
    VU_OP("vsub.xyzw $vf6,$vf0,$vf0");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyz $vf6,$vf4,Q");
    VU_STORE(6, v0, 0);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0Normalize);
#endif

#ifdef NON_MATCHING
void sceVu0TransposeMatrix(float m0[4][4], float m1[4][4])
{
    u_long128* out = (u_long128*)m0;
    const u_long128* in = (const u_long128*)m1;
    u_long128 a = in[0];
    u_long128 b = in[1];
    u_long128 c = in[2];
    u_long128 d = in[3];
    u_long128 low0 = vu_pextlw(b, a);
    u_long128 high0 = vu_pextuw(b, a);
    u_long128 low1 = vu_pextlw(d, c);
    u_long128 high1 = vu_pextuw(d, c);

    out[0] = vu_pcpyld(low1, low0);
    out[1] = vu_pcpyud(low0, low1);
    out[2] = vu_pcpyld(high1, high0);
    out[3] = vu_pcpyud(high0, high1);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0TransposeMatrix);
#endif

#ifdef NON_MATCHING
// Rigid affine inverse: transpose the orthonormal basis and negate its translation.
void sceVu0InversMatrix(float m0[4][4], float m1[4][4])
{
    u_long128* out = (u_long128*)m0;
    const u_long128* in = (const u_long128*)m1;
    u_long128 a = in[0];
    u_long128 b = in[1];
    u_long128 c = in[2];
    u_long128 d;
    u_long128 low0, high0, low1, high1;

    VU_LOAD(4, m1, 48);
    VU_OP("vmove.xyzw $vf5,$vf4");
    VU_OP("vsub.xyz $vf4,$vf4,$vf4");
    VU_OP("vmove.xyzw $vf9,$vf4");
    __asm__ volatile("qmfc2 %0,$vf4" : "=r"(d));
    low0 = vu_pextlw(b, a);
    high0 = vu_pextuw(b, a);
    low1 = vu_pextlw(d, c);
    high1 = vu_pextuw(d, c);
    a = vu_pcpyld(low1, low0);
    b = vu_pcpyud(low0, low1);
    c = vu_pcpyld(high1, high0);
    VU_SET(6, a);
    VU_SET(7, b);
    VU_SET(8, c);
    VU_OP("vmulax.xyz ACC,$vf6,$vf5x");
    VU_OP("vmadday.xyz ACC,$vf7,$vf5y");
    VU_OP("vmaddz.xyz $vf4,$vf8,$vf5z");
    VU_OP("vsub.xyz $vf4,$vf9,$vf4");
    out[0] = a;
    out[1] = b;
    out[2] = c;
    VU_STORE(4, m0, 48);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0InversMatrix);
#endif

void sceVu0DivVector(float v0[4], float v1[4], float q)
{
    VU_LOAD(4, v1, 0);
    VU_SET_FLOAT(5, q);
    VU_OP("vdiv Q,$vf0w,$vf5x");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyzw $vf4,$vf4,Q");
    VU_STORE(4, v0, 0);
}

void sceVu0DivVectorXYZ(float v0[4], float v1[4], float q)
{
    VU_LOAD(4, v1, 0);
    VU_SET_FLOAT(5, q);
    VU_OP("vdiv Q,$vf0w,$vf5x");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyz $vf4,$vf4,Q");
    VU_STORE(4, v0, 0);
}

void sceVu0InterVector(float v0[4], float v1[4], float v2[4], float r)
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_SET_FLOAT(6, r);
    VU_OP("vaddw.x $vf7,$vf0,$vf0w");
    VU_OP("vsub.x $vf8,$vf7,$vf6");
    VU_OP("vmulax.xyzw ACC,$vf4,$vf6x");
    VU_OP("vmaddx.xyzw $vf9,$vf5,$vf8x");
    VU_STORE(9, v0, 0);
}

void sceVu0AddVector(float v0[4], float v1[4], float v2[4])
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_OP("vadd.xyzw $vf6,$vf4,$vf5");
    VU_STORE(6, v0, 0);
}

void sceVu0SubVector(float v0[4], float v1[4], float v2[4])
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_OP("vsub.xyzw $vf6,$vf4,$vf5");
    VU_STORE(6, v0, 0);
}

void sceVu0MulVector(float v0[4], float v1[4], float v2[4])
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_OP("vmul.xyzw $vf6,$vf4,$vf5");
    VU_STORE(6, v0, 0);
}

void sceVu0ScaleVector(float v0[4], float v1[4], float t)
{
    VU_LOAD(4, v1, 0);
    VU_SET_FLOAT(5, t);
    VU_OP("vmulx.xyzw $vf6,$vf4,$vf5x");
    VU_STORE(6, v0, 0);
}

#ifdef NON_MATCHING
void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float tv[4])
{
    u_long128* out = (u_long128*)m0;
    const u_long128* in = (const u_long128*)m1;
    u_long128 a, b, c;

    VU_LOAD(4, tv, 0);
    VU_LOAD(5, m1, 48);
    a = in[0];
    b = in[1];
    c = in[2];
    VU_OP("vadd.xyz $vf5,$vf5,$vf4");
    out[0] = a;
    out[1] = b;
    out[2] = c;
    VU_STORE(5, m0, 48);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0TransMatrix);
#endif

#ifdef NON_MATCHING
void sceVu0CopyVector(float v0[4], float v1[4])
{
    *(u_long128*)v0 = *(const u_long128*)v1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0CopyVector);
#endif

#ifdef NON_MATCHING
void sceVu0CopyMatrix(float m0[4][4], float m1[4][4])
{
    u_long128* out = (u_long128*)m0;
    const u_long128* in = (const u_long128*)m1;
    u_long128 a = in[0];
    u_long128 b = in[1];
    u_long128 c = in[2];
    u_long128 d = in[3];

    out[0] = a;
    out[1] = b;
    out[2] = c;
    out[3] = d;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0CopyMatrix);
#endif

void sceVu0FTOI4Vector(int v0[4], float v1[4])
{
    VU_LOAD(4, v1, 0);
    VU_OP("vftoi4.xyzw $vf5,$vf4");
    VU_STORE(5, v0, 0);
}

void sceVu0FTOI0Vector(int v0[4], float v1[4])
{
    VU_LOAD(4, v1, 0);
    VU_OP("vftoi0.xyzw $vf5,$vf4");
    VU_STORE(5, v0, 0);
}

void sceVu0ITOF4Vector(float v0[4], int v1[4])
{
    VU_LOAD(4, v1, 0);
    VU_OP("vitof4.xyzw $vf5,$vf4");
    VU_STORE(5, v0, 0);
}

void sceVu0ITOF0Vector(float v0[4], int v1[4])
{
    VU_LOAD(4, v1, 0);
    VU_OP("vitof0.xyzw $vf5,$vf4");
    VU_STORE(5, v0, 0);
}

void sceVu0UnitMatrix(float m[4][4])
{
    VU_OP("vsub.xyzw $vf4,$vf0,$vf0");
    VU_OP("vadd.w $vf4,$vf4,$vf0");
    VU_OP("vmr32.xyzw $vf5,$vf4");
    VU_OP("vmr32.xyzw $vf6,$vf5");
    VU_OP("vmr32.xyzw $vf7,$vf6");
    VU_STORE(4, m, 48);
    VU_STORE(5, m, 32);
    VU_STORE(6, m, 16);
    VU_STORE(7, m, 0);
}

#ifdef NON_MATCHING
// VF6.x supplies the adjusted angle; VF4.xy returns sine/cosine and VF5 is cleared.
// Retail passes the sign in a3; this draft uses the C argument convention.
static void _sceVu0ecossin(int negative)
{
    VU_LOAD(5, S5432, 0);
    VU_OP("vmr32.w $vf6,$vf6");
    VU_OP("vaddx.x $vf4,$vf0,$vf6x");
    VU_OP("vmul.x $vf6,$vf6,$vf6");
    VU_OP("vmulx.yzw $vf4,$vf4,$vf0x");
    VU_OP("vmulw.xyzw $vf8,$vf5,$vf6w");
    VU_OP("vsub.xyzw $vf5,$vf0,$vf0");
    VU_OP("vmulx.xyzw $vf8,$vf8,$vf6x");
    VU_OP("vmulx.xyz $vf8,$vf8,$vf6x");
    VU_OP("vaddw.x $vf4,$vf4,$vf8w");
    VU_OP("vmulx.xy $vf8,$vf8,$vf6x");
    VU_OP("vaddz.x $vf4,$vf4,$vf8z");
    VU_OP("vmulx.x $vf8,$vf8,$vf6x");
    VU_OP("vaddy.x $vf4,$vf4,$vf8y");
    VU_OP("vaddx.x $vf4,$vf4,$vf8x");
    VU_OP("vaddx.xy $vf4,$vf5,$vf4x");
    VU_OP("vmul.x $vf7,$vf4,$vf4");
    VU_OP("vsubx.w $vf7,$vf0,$vf7x");
    VU_OP("vsqrt Q,$vf7w");
    VU_OP("vwaitq");
    VU_OP("vaddq.x $vf7,$vf0,Q");
    if (negative) {
        VU_OP("vsubx.x $vf4,$vf5,$vf7x");
    }
    else {
        VU_OP("vaddx.x $vf4,$vf5,$vf7x");
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", _sceVu0ecossin);
#endif

#ifdef NON_MATCHING
void sceVu0RotMatrixZ(float m0[4][4], float m1[4][4], float angle)
{
    int i;
    int negative = angle < 0.0f;
    float adjusted;
    unsigned int word;

    if (negative) {
        adjusted = 1.57079637050628662109375f + angle;
    }
    else {
        adjusted = 1.57079637050628662109375f - angle;
    }
    word = vu_float_word(adjusted);
    VU_SET(6, word);
    _sceVu0ecossin(negative);
    VU_OP("vmove.xyzw $vf6,$vf5");
    VU_OP("vmove.xyzw $vf7,$vf5");
    VU_OP("vmove.xyzw $vf9,$vf0");
    VU_OP("vsub.xyz $vf9,$vf9,$vf9");
    VU_OP("vmr32.xyzw $vf8,$vf9");
    VU_OP("vsub.zw $vf4,$vf4,$vf4");
    VU_OP("vaddx.y $vf6,$vf5,$vf4x");
    VU_OP("vaddy.x $vf6,$vf5,$vf4y");
    VU_OP("vsubx.x $vf7,$vf5,$vf4x");
    VU_OP("vaddy.y $vf7,$vf5,$vf4y");
    for (i = 0; i < 4; i++) {
        VU_LOAD(4, m1[i], 0);
        VU_OP("vmulax.xyzw ACC,$vf6,$vf4x");
        VU_OP("vmadday.xyzw ACC,$vf7,$vf4y");
        VU_OP("vmaddaz.xyzw ACC,$vf8,$vf4z");
        VU_OP("vmaddw.xyzw $vf5,$vf9,$vf4w");
        VU_STORE(5, m0[i], 0);
    }
}
#endif

#ifdef NON_MATCHING
void sceVu0RotMatrixX(float m0[4][4], float m1[4][4], float angle)
{
    int i;
    int negative = angle < 0.0f;
    float adjusted;
    unsigned int word;

    if (negative) {
        adjusted = 1.57079637050628662109375f + angle;
    }
    else {
        adjusted = 1.57079637050628662109375f - angle;
    }
    word = vu_float_word(adjusted);
    VU_SET(6, word);
    _sceVu0ecossin(negative);
    VU_OP("vmove.xyzw $vf6,$vf5");
    VU_OP("vmove.xyzw $vf7,$vf5");
    VU_OP("vmove.xyzw $vf8,$vf5");
    VU_OP("vmove.xyzw $vf9,$vf5");
    VU_OP("vaddw.x $vf6,$vf5,$vf0w");
    VU_OP("vaddw.w $vf9,$vf5,$vf0w");
    VU_OP("vsub.zw $vf4,$vf4,$vf4");
    VU_OP("vaddx.z $vf7,$vf5,$vf4x");
    VU_OP("vaddy.y $vf7,$vf5,$vf4y");
    VU_OP("vsubx.y $vf8,$vf5,$vf4x");
    VU_OP("vaddy.z $vf8,$vf5,$vf4y");
    for (i = 0; i < 4; i++) {
        VU_LOAD(4, m1[i], 0);
        VU_OP("vmulax.xyzw ACC,$vf6,$vf4x");
        VU_OP("vmadday.xyzw ACC,$vf7,$vf4y");
        VU_OP("vmaddaz.xyzw ACC,$vf8,$vf4z");
        VU_OP("vmaddw.xyzw $vf5,$vf9,$vf4w");
        VU_STORE(5, m0[i], 0);
    }
}
#endif

#ifdef NON_MATCHING
void sceVu0RotMatrixY(float m0[4][4], float m1[4][4], float angle)
{
    int i;
    int negative = angle < 0.0f;
    float adjusted;
    unsigned int word;

    if (negative) {
        adjusted = 1.57079637050628662109375f + angle;
    }
    else {
        adjusted = 1.57079637050628662109375f - angle;
    }
    word = vu_float_word(adjusted);
    VU_SET(6, word);
    _sceVu0ecossin(negative);
    VU_OP("vmove.xyzw $vf6,$vf5");
    VU_OP("vmove.xyzw $vf7,$vf5");
    VU_OP("vmove.xyzw $vf8,$vf5");
    VU_OP("vmove.xyzw $vf9,$vf5");
    VU_OP("vaddw.y $vf7,$vf5,$vf0w");
    VU_OP("vaddw.w $vf9,$vf5,$vf0w");
    VU_OP("vsub.zw $vf4,$vf4,$vf4");
    VU_OP("vsubx.z $vf6,$vf5,$vf4x");
    VU_OP("vaddy.x $vf6,$vf5,$vf4y");
    VU_OP("vaddx.x $vf8,$vf5,$vf4x");
    VU_OP("vaddy.z $vf8,$vf5,$vf4y");
    for (i = 0; i < 4; i++) {
        VU_LOAD(4, m1[i], 0);
        VU_OP("vmulax.xyzw ACC,$vf6,$vf4x");
        VU_OP("vmadday.xyzw ACC,$vf7,$vf4y");
        VU_OP("vmaddaz.xyzw ACC,$vf8,$vf4z");
        VU_OP("vmaddw.xyzw $vf5,$vf9,$vf4w");
        VU_STORE(5, m0[i], 0);
    }
}
#endif

void sceVu0RotMatrix(float m0[4][4], float m1[4][4], float rot[4])
{
    sceVu0RotMatrixZ(m0, m1, rot[2]);
    sceVu0RotMatrixY(m0, m0, rot[1]);
    sceVu0RotMatrixX(m0, m0, rot[0]);
}

void sceVu0ClampVector(float v0[4], float v1[4], float min, float max)
{
    __asm__ volatile(
        "mfc1 $8,%0\n\t"
        "mfc1 $9,%1\n\t"
        "lqc2 $vf6,0(%2)\n\t"
        "qmtc2 $8,$vf4\n\t"
        "qmtc2 $9,$vf5"
        :
        : "f"(min), "f"(max), "r"(v1)
        : "$8", "$9", "memory");
    VU_OP("vmaxx.xyzw $vf6,$vf6,$vf4x");
    VU_OP("vminix.xyzw $vf6,$vf6,$vf5x");
    VU_STORE(6, v0, 0);
}

void sceVu0CameraMatrix(float m[4][4], float p[4], float zd[4], float yd[4])
{
    sceVu0FMATRIX camera;
    sceVu0FVECTOR right;

    sceVu0UnitMatrix(camera);
    sceVu0OuterProduct(right, yd, zd);
    sceVu0Normalize(camera[0], right);
    sceVu0Normalize(camera[2], zd);
    sceVu0OuterProduct(camera[1], camera[2], camera[0]);
    sceVu0TransMatrix(camera, camera, p);
    sceVu0InversMatrix(m, camera);
}

void sceVu0NormalLightMatrix(float m[4][4], float l0[4], float l1[4], float l2[4])
{
    sceVu0FVECTOR work;

    sceVu0ScaleVector(work, l0, -1.0f);
    sceVu0Normalize(m[0], work);
    sceVu0ScaleVector(work, l1, -1.0f);
    sceVu0Normalize(m[1], work);
    sceVu0ScaleVector(work, l2, -1.0f);
    sceVu0Normalize(m[2], work);
    m[3][0] = m[3][1] = m[3][2] = 0.0f;
    m[3][3] = 1.0f;
    sceVu0TransposeMatrix(m, m);
}

void sceVu0LightColorMatrix(float m[4][4], float c0[4], float c1[4], float c2[4], float a[4])
{
    sceVu0CopyVector(m[0], c0);
    sceVu0CopyVector(m[1], c1);
    sceVu0CopyVector(m[2], c2);
    sceVu0CopyVector(m[3], a);
}

#ifdef NON_MATCHING
void sceVu0ViewScreenMatrix(float m[4][4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    sceVu0FMATRIX viewport;
    float p, q;

    p = (farz * nearz * (-zmin + zmax)) / (-nearz + farz);
    q = ((-zmax * nearz) + (zmin * farz)) / (-nearz + farz);
    sceVu0UnitMatrix(m);
    m[1][1] = scrz;
    m[0][0] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[2][3] = 1.0f;
    m[3][2] = 1.0f;
    sceVu0UnitMatrix(viewport);
    viewport[0][0] = ax;
    viewport[1][1] = ay;
    viewport[2][2] = p;
    viewport[3][0] = cx;
    viewport[3][1] = cy;
    viewport[3][2] = q;
    sceVu0MulMatrix(m, viewport, m);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0ViewScreenMatrix);
#endif

#ifdef NON_MATCHING
void sceVu0DropShadowMatrix(float m[4][4], float lp[4], float a, float b, float c, int mode)
{
    if (mode != 0) {
        float x = lp[0];
        float y = lp[1];
        float z = lp[2];
        float ax = a * x;
        float by = b * y;
        float cz = c * z;
        float d = 1.0f - (ax + by + cz);

        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][0] = -x;
        m[3][1] = -y;
        m[3][2] = -z;
        m[1][0] = b * x;
        m[0][1] = a * y;
        m[2][0] = c * x;
        m[2][1] = c * y;
        m[3][3] = d - 1.0f;
        m[0][0] = ax + d;
        m[1][1] = by + d;
        m[2][2] = cz + d;
        m[0][2] = a * z;
        m[1][2] = b * z;
    }
    else {
        float x = lp[0];
        float y = lp[1];
        float z = lp[2];
        float ax = a * x;
        float by = b * y;
        float cz = c * z;
        float d = ax + by + cz;
        float k = -1.0f / d;

        m[0][3] = 0.0f;
        m[1][3] = 0.0f;
        m[2][3] = 0.0f;
        m[3][3] = k * -d;
        m[0][0] = k * (ax - d);
        m[1][0] = k * (b * x);
        m[2][0] = k * (c * x);
        m[3][0] = k * -x;
        m[0][1] = k * (a * y);
        m[1][1] = k * (by - d);
        m[2][1] = k * (c * y);
        m[3][1] = k * -y;
        m[0][2] = k * (a * z);
        m[1][2] = k * (b * z);
        m[2][2] = k * (cz - d);
        m[3][2] = k * -z;
    }
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0DropShadowMatrix);
#endif

#ifdef NON_MATCHING
// Counts are positive; retail executes the first vector before decrementing n.
void sceVu0RotTransPersN(int v0[][4], float m0[4][4], float v1[][4], int n, int mode)
{
    VU_LOAD(4, m0, 0);
    VU_LOAD(5, m0, 16);
    VU_LOAD(6, m0, 32);
    VU_LOAD(7, m0, 48);
    do {
        VU_LOAD(8, v1, 0);
        VU_OP("vmulax.xyzw ACC,$vf4,$vf8x");
        VU_OP("vmadday.xyzw ACC,$vf5,$vf8y");
        VU_OP("vmaddaz.xyzw ACC,$vf6,$vf8z");
        VU_OP("vmaddw.xyzw $vf9,$vf7,$vf8w");
        VU_OP("vdiv Q,$vf0w,$vf9w");
        VU_OP("vwaitq");
        VU_OP("vmulq.xyz $vf9,$vf9,Q");
        VU_OP("vftoi4.xyzw $vf10,$vf9");
        if (mode) {
            VU_OP("vftoi0.zw $vf10,$vf9");
        }
        VU_STORE(10, v0, 0);
        v1++;
        v0++;
    } while (--n != 0);
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0RotTransPersN);
#endif

void sceVu0RotTransPers(int v0[4], float m0[4][4], float v1[4], int mode)
{
    VU_LOAD(4, m0, 0);
    VU_LOAD(5, m0, 16);
    VU_LOAD(6, m0, 32);
    VU_LOAD(7, m0, 48);
    VU_LOAD(8, v1, 0);
    VU_OP("vmulax.xyzw ACC,$vf4,$vf8x");
    VU_OP("vmadday.xyzw ACC,$vf5,$vf8y");
    VU_OP("vmaddaz.xyzw ACC,$vf6,$vf8z");
    VU_OP("vmaddw.xyzw $vf9,$vf7,$vf8w");
    VU_OP("vdiv Q,$vf0w,$vf9w");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyz $vf9,$vf9,Q");
    VU_OP("vftoi4.xyzw $vf10,$vf9");
    if (mode) {
        VU_OP("vftoi0.zw $vf10,$vf9");
    }
    VU_STORE(10, v0, 0);
}

void sceVu0CopyVectorXYZ(float v0[4], float v1[4])
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
}

// XYZ interpolation retains v1.w.
void sceVu0InterVectorXYZ(float v0[4], float v1[4], float v2[4], float r)
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_SET_FLOAT(6, r);
    VU_OP("vmove.w $vf9,$vf4");
    VU_OP("vaddw.x $vf7,$vf0,$vf0w");
    VU_OP("vsub.x $vf8,$vf7,$vf6");
    VU_OP("vmulax.xyz ACC,$vf4,$vf6x");
    VU_OP("vmaddx.xyz $vf9,$vf5,$vf8x");
    VU_STORE(9, v0, 0);
}

void sceVu0ScaleVectorXYZ(float v0[4], float v1[4], float t)
{
    VU_LOAD(4, v1, 0);
    VU_SET_FLOAT(5, t);
    VU_OP("vmulx.xyz $vf4,$vf4,$vf5x");
    VU_STORE(4, v0, 0);
}

#ifdef NON_MATCHING
int sceVu0ClipScreen(float v0[4])
{
    unsigned long long bounds = 0x4580000045800000ULL;
    unsigned int status;

    VU_OP("vsub.xyzw $vf4,$vf0,$vf0");
    VU_LOAD(7, v0, 0);
    VU_SET(6, bounds);
    VU_OP("ctc2 $0,$16");
    VU_OP("vsub.xyw $vf5,$vf7,$vf4");
    VU_OP("vsub.xy $vf5,$vf6,$vf7");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vnop");
    __asm__ volatile("cfc2 %0,$16" : "=r"(status));
    return status & 0xC0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0ClipScreen);
#endif

#ifdef NON_MATCHING
int sceVu0ClipScreen3(float v0[4], float v1[4], float v2[4])
{
    unsigned long long bounds = 0x4580000045800000ULL;
    unsigned int status;

    VU_OP("vsub.xyzw $vf4,$vf0,$vf0");
    VU_LOAD(6, v0, 0);
    VU_LOAD(8, v1, 0);
    VU_LOAD(9, v2, 0);
    VU_SET(7, bounds);
    VU_OP("ctc2 $0,$16");
    VU_OP("vsub.xyw $vf5,$vf6,$vf4");
    VU_OP("vsub.xy $vf5,$vf7,$vf6");
    VU_OP("vsub.xyw $vf5,$vf8,$vf4");
    VU_OP("vsub.xy $vf5,$vf7,$vf8");
    VU_OP("vsub.xyw $vf5,$vf9,$vf4");
    VU_OP("vsub.xy $vf5,$vf7,$vf9");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vnop");
    __asm__ volatile("cfc2 %0,$16" : "=r"(status));
    return status & 0xC0;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0ClipScreen3);
#endif

#ifdef NON_MATCHING
int sceVu0ClipAll(float minv[4], float maxv[4], float ms[4][4], float vm[][4], int n)
{
    unsigned int status;

    VU_LOAD(8, vm, 0);
    VU_LOAD(4, ms, 0);
    VU_LOAD(5, ms, 16);
    VU_LOAD(6, ms, 32);
    VU_LOAD(7, ms, 48);
    VU_LOAD(9, minv, 0);
    VU_LOAD(10, maxv, 0);
    VU_LOAD(11, minv, 0);
    VU_LOAD(12, maxv, 0);
    do {
        VU_OP("vmulax.xyzw ACC,$vf4,$vf8x");
        VU_OP("vmadday.xyzw ACC,$vf5,$vf8y");
        VU_OP("vmaddaz.xyzw ACC,$vf6,$vf8z");
        VU_OP("vmaddw.xyzw $vf8,$vf7,$vf8w");
        VU_OP("vmulw.xyz $vf11,$vf9,$vf8w");
        VU_OP("vmulw.xyz $vf12,$vf10,$vf8w");
        VU_OP("vnop");
        VU_OP("vnop");
        VU_OP("ctc2 $0,$16");
        VU_OP("vsub.xyw $vf11,$vf8,$vf11");
        VU_OP("vsub.xyw $vf12,$vf12,$vf8");
        VU_OP("vmove.w $vf11,$vf9");
        VU_OP("vmove.w $vf12,$vf10");
        VU_OP("vnop");
        // Retail prefetches the following vector before testing the current clip flags.
        vm++;
        VU_LOAD(8, vm, 0);
        n--;
        __asm__ volatile("cfc2 %0,$16" : "=r"(status));
        if (!(status & 0xC0)) {
            return 0;
        }
    } while (n != 0);
    return 1;
}
#else
INCLUDE_ASM("asm/main/nonmatchings/sdk/sceVu0ApplyMatrix", sceVu0ClipAll);
#endif

void sceVpu0Reset(void)
{
    static unsigned int init_vif_regs[8] __attribute__((aligned(16))) = {
        0x01000404, 0x20000000, 0, 0x05000000,
        0x04000000, 0, 0, 0
    };
    *VIF0_MARK = 0;
    *VIF0_ERR = 0;
    *VIF0_FBRST = 1;
    __asm__ volatile(
        "cfc2 $8,$28\n\t"
        "ori $8,$8,2\n\t"
        "ctc2 $8,$28\n\t"
        "sync.p"
        :
        :
        : "$8", "memory");
    *VIF0_FIFO = ((u_long128*)init_vif_regs)[0];
    *VIF0_FIFO = ((u_long128*)init_vif_regs)[1];
}
