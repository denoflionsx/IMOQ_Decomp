#include "eetypes.h"
#include "libvu0.h"
#include "ieee_words.h"
#include "eeregs.h"

// Uses caller-saved VF4-VF12, ACC, Q and status flags
#define VU_OP(op) __asm__ volatile(op)
#define VU_LOAD(reg, ptr, offset) __asm__ volatile("lqc2 $vf" #reg "," #offset "(%0)" : : "r"(ptr) : "memory")
#define VU_STORE(reg, ptr, offset) __asm__ volatile("sqc2 $vf" #reg "," #offset "(%0)" : : "r"(ptr) : "memory")
// The library uses t0 ($8) as scratch
#define VU_SET_FLOAT(reg, value) __asm__ volatile("mfc1 $8,%0\n\tqmtc2 $8,$vf" #reg : : "f"(value) : "$8")
#define VU_SET(reg, value) __asm__ volatile("qmtc2 %0,$vf" #reg : : "r"(value))
// The SDK assembler takes ACC and Q without `$`; current ones need it
#if __GNUC__ < 3
#define VU_ACC "ACC"
#define VU_Q "Q"
#define VU_LABEL(name) #name
#else
#define VU_ACC "$ACC"
#define VU_Q "$Q"
// Current GCC can inline a block more than once.
#define VU_LABEL(name) #name "%="
#endif

// Reached only from inline assembly; current GCC would drop them
#if __GNUC__ < 3
#define ASM_USED
#else
#define ASM_USED __attribute__((used))
#endif

void sceVu0DivVectorXYZ(float v0[4], float v1[4], float q);
void sceVu0InterVector(float v0[4], float v1[4], float v2[4], float r);
void sceVu0MulVector(float v0[4], float v1[4], float v2[4]);
void sceVu0ITOF4Vector(float v0[4], int v1[4]);
void sceVu0ClampVector(float v0[4], float v1[4], float min, float max);
void sceVu0CameraMatrix(float m[4][4], float p[4], float zd[4], float yd[4]);
void sceVu0ViewScreenMatrix(float m[4][4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz);
void sceVu0DropShadowMatrix(float m[4][4], float lp[4], float a, float b, float c, int mode);
// Needs n > 0: the loop runs before testing n
void sceVu0RotTransPersN(int v0[][4], float m0[4][4], float v1[][4], int n, int mode);
void sceVu0CopyVectorXYZ(float v0[4], float v1[4]);
void sceVu0InterVectorXYZ(float v0[4], float v1[4], float v2[4], float r);
void sceVu0ScaleVectorXYZ(float v0[4], float v1[4], float s);
int sceVu0ClipScreen(float v0[4]);
int sceVu0ClipScreen3(float v0[4], float v1[4], float v2[4]);
int sceVu0ClipAll(float minv[4], float maxv[4], float ms[4][4], float vm[][4], int n);
void sceVpu0Reset(void);

void sceVu0ApplyMatrix(float v0[4], float m0[4][4], float v1[4])
{
    VU_LOAD(4, m0, 0);
    VU_LOAD(5, m0, 16);
    VU_LOAD(6, m0, 32);
    VU_LOAD(7, m0, 48);
    VU_LOAD(8, v1, 0);
    VU_OP("vmulax.xyzw " VU_ACC ",$vf4,$vf8x");
    VU_OP("vmadday.xyzw " VU_ACC ",$vf5,$vf8y");
    VU_OP("vmaddaz.xyzw " VU_ACC ",$vf6,$vf8z");
    VU_OP("vmaddw.xyzw $vf9,$vf7,$vf8w");
    VU_STORE(9, v0, 0);
}

// Whole-routine assembly: the library's registers and trapping addi
void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4])
{
    __asm__ volatile(
        "lqc2 $vf4,0x0(%2)\n\t"
        "lqc2 $vf5,0x10(%2)\n\t"
        "lqc2 $vf6,0x20(%2)\n\t"
        "lqc2 $vf7,0x30(%2)\n\t"
        "li $7,4\n"
        VU_LABEL(_loopMulMatrix) ":\n"
        "lqc2 $vf8,0x0(%1)\n\t"
        "vmulax.xyzw " VU_ACC ",$vf4,$vf8x\n\t"
        "vmadday.xyzw " VU_ACC ",$vf5,$vf8y\n\t"
        "vmaddaz.xyzw " VU_ACC ",$vf6,$vf8z\n\t"
        "vmaddw.xyzw $vf9,$vf7,$vf8w\n\t"
        "sqc2 $vf9,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        "addi %0,%0,0x10\n\t"
        "bne $0,$7," VU_LABEL(_loopMulMatrix)
        : "+r"(m0), "+r"(m2) : "r"(m1) : "$7", "memory"
    );
}

void sceVu0OuterProduct(float v0[4], float v1[4], float v2[4])
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_OP("vopmula.xyz " VU_ACC ",$vf4,$vf5");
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

void sceVu0Normalize(float v0[4], float v1[4])
{
    VU_LOAD(4, v1, 0);
    VU_OP("vmul.xyz $vf5,$vf4,$vf4");
    VU_OP("vaddy.x $vf5,$vf5,$vf5y");
    VU_OP("vaddz.x $vf5,$vf5,$vf5z");
    VU_OP("vsqrt " VU_Q ",$vf5x");
    VU_OP("vwaitq");
    VU_OP("vaddq.x $vf5,$vf0," VU_Q);
    VU_OP("vnop");
    VU_OP("vnop");
    VU_OP("vdiv " VU_Q ",$vf0w,$vf5x");
    VU_OP("vsub.xyzw $vf6,$vf0,$vf0");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyz $vf6,$vf4," VU_Q);
    VU_STORE(6, v0, 0);
}

void sceVu0TransposeMatrix(float m0[4][4], float m1[4][4])
{
    __asm__ __volatile__(
        "lq $8,0x0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lq $11,0x30(%1)\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "pcpyud $11,$13,$15\n\t"
        "sq $8,0x0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sq $11,0x30(%0)"
        :
        : "r"(m0), "r"(m1)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory"
    );
}

// Inverts rigid transforms only (rotation + translation)
void sceVu0InversMatrix(float m0[4][4], float m1[4][4])
{
    __asm__ volatile(
        "lq $8,0x0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lqc2 $vf4,0x30(%1)\n\t"
        "vmove.xyzw $vf5,$vf4\n\t"
        "vsub.xyz $vf4,$vf4,$vf4\n\t"
        "vmove.xyzw $vf9,$vf4\n\t"
        "qmfc2 $11,$vf4\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "qmtc2 $8,$vf6\n\t"
        "qmtc2 $9,$vf7\n\t"
        "qmtc2 $10,$vf8\n\t"
        "vmulax.xyz " VU_ACC ",$vf6,$vf5x\n\t"
        "vmadday.xyz " VU_ACC ",$vf7,$vf5y\n\t"
        "vmaddz.xyz $vf4,$vf8,$vf5z\n\t"
        "vsub.xyz $vf4,$vf9,$vf4\n\t"
        "sq $8,0x0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sqc2 $vf4,0x30(%0)"
        : : "r"(m0), "r"(m1) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory"
    );
}

void sceVu0DivVector(float v0[4], float v1[4], float q)
{
    VU_LOAD(4, v1, 0);
    VU_SET_FLOAT(5, q);
    VU_OP("vdiv " VU_Q ",$vf0w,$vf5x");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyzw $vf4,$vf4," VU_Q);
    VU_STORE(4, v0, 0);
}

void sceVu0DivVectorXYZ(float v0[4], float v1[4], float q)
{
    VU_LOAD(4, v1, 0);
    VU_SET_FLOAT(5, q);
    VU_OP("vdiv " VU_Q ",$vf0w,$vf5x");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyz $vf4,$vf4," VU_Q);
    VU_STORE(4, v0, 0);
}

void sceVu0InterVector(float v0[4], float v1[4], float v2[4], float r)
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_SET_FLOAT(6, r);
    VU_OP("vaddw.x $vf7,$vf0,$vf0w");
    VU_OP("vsub.x $vf8,$vf7,$vf6");
    VU_OP("vmulax.xyzw " VU_ACC ",$vf4,$vf6x");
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

void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float tv[4])
{
    __asm__ __volatile__(
        "lqc2 $vf4,0x0(%2)\n\t"
        "lqc2 $vf5,0x30(%1)\n\t"
        "lq $7,0x0(%1)\n\t"
        "lq $8,0x10(%1)\n\t"
        "lq $9,0x20(%1)\n\t"
        "vadd.xyz $vf5,$vf5,$vf4\n\t"
        "sq $7,0x0(%0)\n\t"
        "sq $8,0x10(%0)\n\t"
        "sq $9,0x20(%0)\n\t"
        "sqc2 $vf5,0x30(%0)"
        :
        : "r"(m0), "r"(m1), "r"(tv)
        : "$7", "$8", "$9", "memory"
    );
}

void sceVu0CopyVector(float v0[4], float v1[4])
{
    __asm__ __volatile__("lq $6,0(%1)\n\tsq $6,0(%0)" : : "r"(v0), "r"(v1) : "$6", "memory");
}

void sceVu0CopyMatrix(float m0[4][4], float m1[4][4])
{
    __asm__ __volatile__(
        "lq $6,0x0(%1)\n\t"
        "lq $7,0x10(%1)\n\t"
        "lq $8,0x20(%1)\n\t"
        "lq $9,0x30(%1)\n\t"
        "sq $6,0x0(%0)\n\t"
        "sq $7,0x10(%0)\n\t"
        "sq $8,0x20(%0)\n\t"
        "sq $9,0x30(%0)"
        :
        : "r"(m0), "r"(m1)
        : "$6", "$7", "$8", "$9", "memory"
    );
}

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

__asm__(
    ".data\n"
    ".align 4\n"
    "S5432:\n"
    ".word 0x362e9c14, 0xb94fb21f, 0x3c08873e, 0xbe2aaaa4\n"
    ".text\n"
);

// In: VF6.x angle, $7 cosine sign. Out: VF4.xy sine/cosine; clears VF5
static void ASM_USED _sceVu0ecossin(void)
{
    __asm__ volatile(
        "la $8,S5432\n\t"
        "lqc2 $vf5,0x0($8)\n\t"
        "vmr32.w $vf6,$vf6\n\t"
        "vaddx.x $vf4,$vf0,$vf6x\n\t"
        "vmul.x $vf6,$vf6,$vf6\n\t"
        "vmulx.yzw $vf4,$vf4,$vf0x\n\t"
        "vmulw.xyzw $vf8,$vf5,$vf6w\n\t"
        "vsub.xyzw $vf5,$vf0,$vf0\n\t"
        "vmulx.xyzw $vf8,$vf8,$vf6x\n\t"
        "vmulx.xyz $vf8,$vf8,$vf6x\n\t"
        "vaddw.x $vf4,$vf4,$vf8w\n\t"
        "vmulx.xy $vf8,$vf8,$vf6x\n\t"
        "vaddz.x $vf4,$vf4,$vf8z\n\t"
        "vmulx.x $vf8,$vf8,$vf6x\n\t"
        "vaddy.x $vf4,$vf4,$vf8y\n\t"
        "vaddx.x $vf4,$vf4,$vf8x\n\t"
        "vaddx.xy $vf4,$vf5,$vf4x\n\t"
        "vmul.x $vf7,$vf4,$vf4\n\t"
        "vsubx.w $vf7,$vf0,$vf7x\n\t"
        "vsqrt " VU_Q ",$vf7w\n\t"
        "vwaitq\n\t"
        "vaddq.x $vf7,$vf0," VU_Q "\n\t"
        "bne $7,$0," VU_LABEL(_ecossin_01) "\n\t"
        "vaddx.x $vf4,$vf5,$vf7x\n\t"
        "b " VU_LABEL(_ecossin_02) "\n"
        VU_LABEL(_ecossin_01) ":\n"
        "vsubx.x $vf4,$vf5,$vf7x\n"
        VU_LABEL(_ecossin_02) ":\n"
        : : : "$8"
    );
}

// $6 holds ra; $7 is cosine flag, then row count
void sceVu0RotMatrixZ(float m0[4][4], float m1[4][4], float angle)
{
    __asm__ volatile(
        "mtc1 $0,$f0\n\t"
        "c.lt.s %2,$f0\n\t"
        "li.s $f0,1.57079637050628662109e0\n\t"
        "bc1f " VU_LABEL(_RotMatrixZ_01) "\n\t"
        "add.s %2,$f0,%2\n\t"
        "li $7,1\n\t"
        "j " VU_LABEL(_RotMatrixZ_02) "\n"
        VU_LABEL(_RotMatrixZ_01) ":\n"
        "sub.s %2,$f0,%2\n\t"
        "move $7,$0\n"
        VU_LABEL(_RotMatrixZ_02) ":\n"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,$vf6\n\t"
        "move $6,$31\n\t"
        "jal _sceVu0ecossin\n\t"
        "move $31,$6\n\t"
        "vmove.xyzw $vf6,$vf5\n\t"
        "vmove.xyzw $vf7,$vf5\n\t"
        "vmove.xyzw $vf9,$vf0\n\t"
        "vsub.xyz $vf9,$vf9,$vf9\n\t"
        "vmr32.xyzw $vf8,$vf9\n\t"
        "vsub.zw $vf4,$vf4,$vf4\n\t"
        "vaddx.y $vf6,$vf5,$vf4x\n\t"
        "vaddy.x $vf6,$vf5,$vf4y\n\t"
        "vsubx.x $vf7,$vf5,$vf4x\n\t"
        "vaddy.y $vf7,$vf5,$vf4y\n\t"
        "li $7,4\n"
        VU_LABEL(_loopRotMatrixZ) ":\n"
        "lqc2 $vf4,0x0(%1)\n\t"
        "vmulax.xyzw " VU_ACC ",$vf6,$vf4x\n\t"
        "vmadday.xyzw " VU_ACC ",$vf7,$vf4y\n\t"
        "vmaddaz.xyzw " VU_ACC ",$vf8,$vf4z\n\t"
        "vmaddw.xyzw $vf5,$vf9,$vf4w\n\t"
        "sqc2 $vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        "addi %0,%0,0x10\n\t"
        "bne $0,$7," VU_LABEL(_loopRotMatrixZ)
        : "+r"(m0), "+r"(m1), "+f"(angle) : : "$6", "$7", "$8", "$f0", "memory"
    );
}

// $6 holds ra; $7 is cosine flag, then row count
void sceVu0RotMatrixX(float m0[4][4], float m1[4][4], float angle)
{
    __asm__ volatile(
        "mtc1 $0,$f0\n\t"
        "c.lt.s %2,$f0\n\t"
        "li.s $f0,1.57079637050628662109e0\n\t"
        "bc1f " VU_LABEL(_RotMatrixX_01) "\n\t"
        "add.s %2,$f0,%2\n\t"
        "li $7,1\n\t"
        "j " VU_LABEL(_RotMatrixX_02) "\n"
        VU_LABEL(_RotMatrixX_01) ":\n"
        "sub.s %2,$f0,%2\n\t"
        "move $7,$0\n"
        VU_LABEL(_RotMatrixX_02) ":\n"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,$vf6\n\t"
        "move $6,$31\n\t"
        "jal _sceVu0ecossin\n\t"
        "move $31,$6\n\t"
        "vmove.xyzw $vf6,$vf5\n\t"
        "vmove.xyzw $vf7,$vf5\n\t"
        "vmove.xyzw $vf8,$vf5\n\t"
        "vmove.xyzw $vf9,$vf5\n\t"
        "vaddw.x $vf6,$vf5,$vf0w\n\t"
        "vaddw.w $vf9,$vf5,$vf0w\n\t"
        "vsub.zw $vf4,$vf4,$vf4\n\t"
        "vaddx.z $vf7,$vf5,$vf4x\n\t"
        "vaddy.y $vf7,$vf5,$vf4y\n\t"
        "vsubx.y $vf8,$vf5,$vf4x\n\t"
        "vaddy.z $vf8,$vf5,$vf4y\n\t"
        "li $7,4\n"
        VU_LABEL(_loopRotMatrixX) ":\n"
        "lqc2 $vf4,0x0(%1)\n\t"
        "vmulax.xyzw " VU_ACC ",$vf6,$vf4x\n\t"
        "vmadday.xyzw " VU_ACC ",$vf7,$vf4y\n\t"
        "vmaddaz.xyzw " VU_ACC ",$vf8,$vf4z\n\t"
        "vmaddw.xyzw $vf5,$vf9,$vf4w\n\t"
        "sqc2 $vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        "addi %0,%0,0x10\n\t"
        "bne $0,$7," VU_LABEL(_loopRotMatrixX)
        : "+r"(m0), "+r"(m1), "+f"(angle) : : "$6", "$7", "$8", "$f0", "memory"
    );
}

// $6 holds ra; $7 is cosine flag, then row count
void sceVu0RotMatrixY(float m0[4][4], float m1[4][4], float angle)
{
    __asm__ volatile(
        "mtc1 $0,$f0\n\t"
        "c.lt.s %2,$f0\n\t"
        "li.s $f0,1.57079637050628662109e0\n\t"
        "bc1f " VU_LABEL(_RotMatrixY_01) "\n\t"
        "add.s %2,$f0,%2\n\t"
        "li $7,1\n\t"
        "j " VU_LABEL(_RotMatrixY_02) "\n"
        VU_LABEL(_RotMatrixY_01) ":\n"
        "sub.s %2,$f0,%2\n\t"
        "move $7,$0\n"
        VU_LABEL(_RotMatrixY_02) ":\n"
        "mfc1 $8,%2\n\t"
        "qmtc2 $8,$vf6\n\t"
        "move $6,$31\n\t"
        "jal _sceVu0ecossin\n\t"
        "move $31,$6\n\t"
        "vmove.xyzw $vf6,$vf5\n\t"
        "vmove.xyzw $vf7,$vf5\n\t"
        "vmove.xyzw $vf8,$vf5\n\t"
        "vmove.xyzw $vf9,$vf5\n\t"
        "vaddw.y $vf7,$vf5,$vf0w\n\t"
        "vaddw.w $vf9,$vf5,$vf0w\n\t"
        "vsub.zw $vf4,$vf4,$vf4\n\t"
        "vsubx.z $vf6,$vf5,$vf4x\n\t"
        "vaddy.x $vf6,$vf5,$vf4y\n\t"
        "vaddx.x $vf8,$vf5,$vf4x\n\t"
        "vaddy.z $vf8,$vf5,$vf4y\n\t"
        "li $7,4\n"
        VU_LABEL(_loopRotMatrixY) ":\n"
        "lqc2 $vf4,0x0(%1)\n\t"
        "vmulax.xyzw " VU_ACC ",$vf6,$vf4x\n\t"
        "vmadday.xyzw " VU_ACC ",$vf7,$vf4y\n\t"
        "vmaddaz.xyzw " VU_ACC ",$vf8,$vf4z\n\t"
        "vmaddw.xyzw $vf5,$vf9,$vf4w\n\t"
        "sqc2 $vf5,0x0(%0)\n\t"
        "addi $7,$7,-1\n\t"
        "addi %1,%1,0x10\n\t"
        "addi %0,%0,0x10\n\t"
        "bne $0,$7," VU_LABEL(_loopRotMatrixY)
        : "+r"(m0), "+r"(m1), "+f"(angle) : : "$6", "$7", "$8", "$f0", "memory"
    );
}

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

void sceVu0ViewScreenMatrix(float m[4][4], float scrz, float ax, float ay, float cx, float cy, float zmin, float zmax, float nearz, float farz)
{
    float az, cz;
    sceVu0FMATRIX mt;

    cz = ((-zmax * nearz) + (zmin * farz)) / (-nearz + farz);
    az = (farz * nearz * (-zmin + zmax)) / (-nearz + farz);
    sceVu0UnitMatrix(m);
    m[0][0] = scrz;
    m[1][1] = scrz;
    m[2][2] = 0.0f;
    m[3][3] = 0.0f;
    m[3][2] = 1.0f;
    m[2][3] = 1.0f;
    sceVu0UnitMatrix(mt);
    mt[0][0] = ax;
    mt[1][1] = ay;
    mt[2][2] = az;
    mt[3][0] = cx;
    mt[3][1] = cy;
    mt[3][2] = cz;
    sceVu0MulMatrix(m, mt, m);
}

void sceVu0DropShadowMatrix(float m[4][4], float lp[4], float a, float b, float c, int mode)
{
    if (mode) {
        // Point light at lp
        float x = lp[0];
        float y = lp[1];
        float z = lp[2];
        float d = (float)1 - (a * x + b * y + c * z);

        m[0][0] = a * x + d;
        m[1][0] = b * x;
        m[2][0] = c * x;
        m[3][0] = -x;
        m[0][1] = a * y;
        m[1][1] = b * y + d;
        m[2][1] = c * y;
        m[3][1] = -y;
        m[0][2] = a * z;
        m[1][2] = b * z;
        m[2][2] = c * z + d;
        m[3][2] = -z;
        m[0][3] = a;
        m[1][3] = b;
        m[2][3] = c;
        m[3][3] = d - (float)1;
    }
    else {
        // Parallel light along lp
        float p = lp[0];
        float q = lp[1];
        float r = lp[2];
        float n = a * p + b * q + c * r;
        float nr = -(float)1.0 / n;

        m[0][0] = nr * (a * p - n);
        m[1][0] = nr * (b * p);
        m[2][0] = nr * (c * p);
        m[3][0] = nr * (-p);
        m[0][1] = nr * (a * q);
        m[1][1] = nr * (b * q - n);
        m[2][1] = nr * (c * q);
        m[3][1] = nr * (-q);
        m[0][2] = nr * (a * r);
        m[1][2] = nr * (b * r);
        m[2][2] = nr * (c * r - n);
        m[3][2] = nr * (-r);
        m[0][3] = (float)0;
        m[1][3] = (float)0;
        m[2][3] = (float)0;
        m[3][3] = nr * (-n);
    }
}

void sceVu0RotTransPersN(int v0[][4], float m0[4][4], float v1[][4], int n, int mode)
{
    __asm__ volatile(
        "lqc2 $vf4,0x0(%3)\n\t"
        "lqc2 $vf5,0x10(%3)\n\t"
        "lqc2 $vf6,0x20(%3)\n\t"
        "lqc2 $vf7,0x30(%3)\n"
        VU_LABEL(_rotTPN_loop) ":\n"
        "lqc2 $vf8,0x0(%1)\n\t"
        "vmulax.xyzw " VU_ACC ",$vf4,$vf8x\n\t"
        "vmadday.xyzw " VU_ACC ",$vf5,$vf8y\n\t"
        "vmaddaz.xyzw " VU_ACC ",$vf6,$vf8z\n\t"
        "vmaddw.xyzw $vf9,$vf7,$vf8w\n\t"
        "vdiv " VU_Q ",$vf0w,$vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf9,$vf9," VU_Q "\n\t"
        "vftoi4.xyzw $vf10,$vf9\n\t"
        "beqz %4," VU_LABEL(_rotTPN) "\n\t"
        "vftoi0.zw $vf10,$vf9\n"
        VU_LABEL(_rotTPN) ":\n"
        "sqc2 $vf10,0x0(%0)\n\t"
        "addi %2,%2,-1\n\t"
        "addi %1,%1,0x10\n\t"
        "addi %0,%0,0x10\n\t"
        "bne $0,%2," VU_LABEL(_rotTPN_loop)
        : "+r"(v0), "+r"(v1), "+r"(n) : "r"(m0), "r"(mode) : "memory"
    );
}

void sceVu0RotTransPers(int v0[4], float m0[4][4], float v1[4], int mode)
{
    VU_LOAD(4, m0, 0);
    VU_LOAD(5, m0, 16);
    VU_LOAD(6, m0, 32);
    VU_LOAD(7, m0, 48);
    VU_LOAD(8, v1, 0);
    VU_OP("vmulax.xyzw " VU_ACC ",$vf4,$vf8x");
    VU_OP("vmadday.xyzw " VU_ACC ",$vf5,$vf8y");
    VU_OP("vmaddaz.xyzw " VU_ACC ",$vf6,$vf8z");
    VU_OP("vmaddw.xyzw $vf9,$vf7,$vf8w");
    VU_OP("vdiv " VU_Q ",$vf0w,$vf9w");
    VU_OP("vwaitq");
    VU_OP("vmulq.xyz $vf9,$vf9," VU_Q);
    VU_OP("vftoi4.xyzw $vf10,$vf9");
    if (mode) {
        VU_OP("vftoi0.zw $vf10,$vf9");
    }

    __asm__ volatile(VU_LABEL(_rotTP) ":" : :);
    VU_STORE(10, v0, 0);
}

void sceVu0CopyVectorXYZ(float v0[4], float v1[4])
{
    v0[0] = v1[0];
    v0[1] = v1[1];
    v0[2] = v1[2];
}

// Result keeps v1.w
void sceVu0InterVectorXYZ(float v0[4], float v1[4], float v2[4], float r)
{
    VU_LOAD(4, v1, 0);
    VU_LOAD(5, v2, 0);
    VU_SET_FLOAT(6, r);
    VU_OP("vmove.w $vf9,$vf4");
    VU_OP("vaddw.x $vf7,$vf0,$vf0w");
    VU_OP("vsub.x $vf8,$vf7,$vf6");
    VU_OP("vmulax.xyz " VU_ACC ",$vf4,$vf6x");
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

int sceVu0ClipScreen(float v0[4])
{
    unsigned long long bounds;
    unsigned int status;

    VU_OP("vsub.xyzw $vf4,$vf0,$vf0");
    bounds = 0x4580000045800000ULL;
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

int sceVu0ClipScreen3(float v0[4], float v1[4], float v2[4])
{
    unsigned long long bounds;
    unsigned int status;

    VU_OP("vsub.xyzw $vf4,$vf0,$vf0");
    bounds = 0x4580000045800000ULL;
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

int sceVu0ClipAll(float minv[4], float maxv[4], float ms[4][4], float vm[][4], int n)
{
    register int ret;

    __asm__ volatile(
        "lqc2 $vf8,0x0(%1)\n\t"
        "lqc2 $vf4,0x0(%5)\n\t"
        "lqc2 $vf5,0x10(%5)\n\t"
        "lqc2 $vf6,0x20(%5)\n\t"
        "lqc2 $vf7,0x30(%5)\n\t"
        "lqc2 $vf9,0x0(%3)\n\t"
        "lqc2 $vf10,0x0(%4)\n\t"
        "lqc2 $vf11,0x0(%3)\n\t"
        "lqc2 $vf12,0x0(%4)\n"
        VU_LABEL(loop_clip_all) ":\n"
        "vmulax.xyzw " VU_ACC ",$vf4,$vf8x\n\t"
        "vmadday.xyzw " VU_ACC ",$vf5,$vf8y\n\t"
        "vmaddaz.xyzw " VU_ACC ",$vf6,$vf8z\n\t"
        "vmaddw.xyzw $vf8,$vf7,$vf8w\n\t"
        "vmulw.xyz $vf11,$vf9,$vf8w\n\t"
        "vmulw.xyz $vf12,$vf10,$vf8w\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "ctc2 $0,$16\n\t"
        "vsub.xyw $vf11,$vf8,$vf11\n\t"
        "vsub.xyw $vf12,$vf12,$vf8\n\t"
        "vmove.w $vf11,$vf9\n\t"
        "vmove.w $vf12,$vf10\n\t"
        "vnop\n\t"
        "addi %1,%1,0x10\n\t"
        "lqc2 $vf8,0x0(%1)\n\t"
        "addi %2,%2,-1\n\t"
        "cfc2 %0,$16\n\t"
        "andi %0,%0,0xc0\n\t"
        "beqz %0," VU_LABEL(end_clip_all) "\n\t"
        "bne $0,%2," VU_LABEL(loop_clip_all) "\n\t"
        "addi %0,$0,1\n"
        VU_LABEL(end_clip_all) ":\n"
        : "=&r"(ret), "+r"(vm), "+r"(n) : "r"(minv), "r"(maxv), "r"(ms) : "memory"
    );
    return ret;
}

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
