#line 2 "include/libvu0.h"
#ifndef LIBVU0_H
#define LIBVU0_H

typedef float sceVu0FVECTOR[4] __attribute__((aligned(16)));
typedef float sceVu0FMATRIX[4][4] __attribute__((aligned(16)));
typedef int sceVu0IVECTOR[4] __attribute__((aligned(16)));

#ifdef __cplusplus
extern "C" {
#endif
void sceVu0UnitMatrix(float m[4][4]);
void sceVu0CopyMatrix(float m0[4][4], float m1[4][4]);
void sceVu0TransposeMatrix(float m0[4][4], float m1[4][4]);
void sceVu0MulMatrix(float m0[4][4], float m1[4][4], float m2[4][4]);
void sceVu0ScaleVector(float v0[4], float v1[4], float t);
void sceVu0ScaleVectorXYZ(float v0[4], float v1[4], float t);
void sceVu0OuterProduct(float v0[4], float v1[4], float v2[4]);
void sceVu0Normalize(float v0[4], float v1[4]);
void sceVu0FTOI0Vector(int v0[4], float v1[4]);
void sceVu0FTOI4Vector(int v0[4], float v1[4]);
void sceVu0ITOF0Vector(float v0[4], int v1[4]);
void sceVu0ITOF4Vector(float v0[4], int v1[4]);
void sceVu0RotMatrixX(float m0[4][4], float m1[4][4], float rx);
void sceVu0RotMatrixY(float m0[4][4], float m1[4][4], float ry);
void sceVu0RotMatrixZ(float m0[4][4], float m1[4][4], float rz);
void sceVu0InversMatrix(float m0[4][4], float m1[4][4]);
void sceVu0CopyVector(float v0[4], float v1[4]);
void sceVu0SubVector(float v0[4], float v1[4], float v2[4]);
void sceVu0MulVector(float v0[4], float v1[4], float v2[4]);
float sceVu0InnerProduct(float v0[4], float v1[4]);
void sceVu0TransMatrix(float m0[4][4], float m1[4][4], float tv[4]);
void sceVu0AddVector(float v0[4], float v1[4], float v2[4]);
void sceVu0DivVector(float v0[4], float v1[4], float q);
void sceVu0RotMatrix(float m0[4][4], float m1[4][4], float rot[4]);
void sceVu0ApplyMatrix(float v0[4], float m0[4][4], float v1[4]);
void sceVu0RotTransPers(int v0[4], float m0[4][4], float v1[4], int mode);
void sceVu0NormalLightMatrix(float m[4][4], float l0[4], float l1[4], float l2[4]);
void sceVu0LightColorMatrix(float m[4][4], float c0[4], float c1[4], float c2[4], float a[4]);
void sceVu0CameraMatrix(float m[4][4], float p[4], float zd[4], float yd[4]);
#ifdef __cplusplus
}
#endif

#endif
