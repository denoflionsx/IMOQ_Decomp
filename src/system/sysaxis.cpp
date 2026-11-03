// D:\usr\RpgUS\prog\system\sysaxis.cpp
// Rotation matrices <-> axis and angle (a = {x, y, z, angle}).
// Status: 3 of 4 functions match; EigenVector is linked from its original
// assembly (INCLUDE_ASM) until it does.

#include "system/sysaxis.h"
#include "include_asm.h"
#include "libvu0.h"
#include "math.h"

// Find the rotation axis of m: the eigenvector for eigenvalue 1, i.e. the
// null vector of m - I. It is the cross product of two rows of m - I, picked
// by the largest 2x2 cofactor. Returns -1 when m - I is too close to zero
// (no usable axis), else 1.
// NONMATCHING: 15 instructions differ, all register choices in the cofactor's
// index temporaries: every one sits two registers higher in the game ($a2 $a3
// $t0 for our $a0 $a1 $a2; $v0/$v1 agree). The allocator gives each value the
// lowest free register (docs/mwcc/regalloc.md), so in the game two values
// coloured earlier held $a0/$a1 across the whole index calculation, yet no
// instruction there uses them: they were removed after allocation. Not
// operand order, local order, flags, compiler build, fabs forms, inline
// helpers (with or without reassigned parameters) or array-access spellings;
// the permuter found nothing in 21,000 tries.
#ifdef NON_MATCHING
int EigenVector(float* t, float* v0, float (*m)[4])
{
    float me[4][4];
    float v1[4];
    float nv[4];
    int i;
    int j;
    int maxcol;
    float f;
    float maxf;

    sceVu0CopyMatrix(me, m);
    me[0][0] -= 1.0f;
    me[1][1] -= 1.0f;
    me[2][2] -= 1.0f;
    maxf = -1.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            f = fabs(me[(i + 1) % 3][(j + 1) % 3] * me[(i + 2) % 3][(j + 2) % 3] -
                     me[(i + 1) % 3][(j + 2) % 3] * me[(i + 2) % 3][(j + 1) % 3]);
            if (f > maxf) {
                maxf = f;
                maxcol = i;
            }
        }
    }
    for (i = 0; i < 3; i++) {
        v0[i] = me[(maxcol + 1) % 3][i];
        v1[i] = me[(maxcol + 2) % 3][i];
    }
    v0[3] = v1[3] = 1.0f;
    sceVu0OuterProduct(nv, v0, v1);
    sceVu0Normalize(t, nv);
    return maxf < 1e-11f ? -1 : 1;
}
#else
INCLUDE_ASM("asm/nonmatchings/system/sysaxis/EigenVector__FPfPfPA4_f.s")
#endif

// Build an orthonormal basis with ev and t as its first two columns.
void EigenVec2Mat(float (*smat)[4], float* ev, float* t)
{
    float mv0[4];
    float mv1[4];
    float mv2[4];

    sceVu0UnitMatrix(smat);
    sceVu0Normalize(mv0, ev);
    sceVu0Normalize(mv1, t);
    sceVu0OuterProduct(mv2, mv0, mv1);
    sceVu0Normalize(mv2, mv2);
    smat[0][0] = mv0[0];
    smat[1][0] = mv0[1];
    smat[2][0] = mv0[2];
    smat[0][1] = mv1[0];
    smat[1][1] = mv1[1];
    smat[2][1] = mv1[2];
    smat[0][2] = mv2[0];
    smat[1][2] = mv2[1];
    smat[2][2] = mv2[2];
}

// Matrix to axis and angle: the axis from EigenVector, the angle from m seen
// in a basis whose first axis is the rotation axis. No axis gives all zeros.
void m2a(float* a, float (*m)[4])
{
    float r1[4][4];
    float eig[4][4];
    float ieig[4][4];
    float xrot[4][4];
    float vt[4];

    if (EigenVector(a, vt, m) < 0) {
        a[0] = 0.0f;
        a[1] = 0.0f;
        a[2] = 0.0f;
        a[3] = 0.0f;
    } else {
        EigenVec2Mat(eig, a, vt);
        sceVu0TransposeMatrix(ieig, eig);
        sceVu0MulMatrix(r1, m, ieig);
        sceVu0MulMatrix(xrot, eig, r1);
        a[3] = atan2(xrot[1][2], xrot[1][1]);
    }
}

// Axis and angle to matrix (Rodrigues): cos * I + sin * [axis] + (1 - cos) *
// axis * axis^T.
void a2m(float (*m)[4], float* a)
{
    float xyz[3][4];
    float s[4];
    int i;
    int j;
    float c;

    sceVu0UnitMatrix(m);
    sceVu0ScaleVector(s, a, sinf(a[3]));
    c = cosf(a[3]);
    for (i = 0; i < 3; i++) {
        sceVu0ScaleVector(xyz[i], a, a[i]);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (i == j) {
                m[i][j] = c;
            } else if ((i - j + 3) % 3 == 1) {
                m[i][j] = -s[3 - (i + j)];
            } else {
                m[i][j] = s[3 - (i + j)];
            }
        }
    }
    c = 1.0f - c;
    for (i = 0; i < 3; i++) {
        sceVu0ScaleVector(xyz[i], xyz[i], c);
    }
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            m[i][j] += xyz[i][j];
        }
    }
}
