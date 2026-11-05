// The C library's math functions (MSL), only what the game's code uses so far.
#ifndef MATH_H
#define MATH_H

#ifdef __cplusplus
extern "C" {
#endif
double fabs(double x);
double sqrt(double x);
double atan2(double y, double x);
float atan2f(float y, float x);
double cos(double x);
double sin(double x);
float sinf(float x);
float sqrtf(float x);
float cosf(float x);
float tanf(float x);
float fmodf(float x, float y);
#ifdef __cplusplus
}
#endif

#endif
