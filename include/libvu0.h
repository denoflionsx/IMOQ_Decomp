// VU0 vector/matrix library from the PS2 SDK's libvu0.h (only what the game's
// code uses so far).
#ifndef LIBVU0_H
#define LIBVU0_H

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));

#ifdef __cplusplus
extern "C" {
#endif
void sceVu0UnitMatrix(float m[4][4]);
void sceVu0CopyMatrix(float m0[4][4], float m1[4][4]);
void sceVu0TransposeMatrix(float m0[4][4], float m1[4][4]);
void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4]);
void sceVu0ScaleVector(float v0[4], float v1[4], float t);
void sceVu0OuterProduct(float v0[4], float v1[4], float v2[4]);
void sceVu0Normalize(float v0[4], float v1[4]);
#ifdef __cplusplus
}
#endif

#endif
