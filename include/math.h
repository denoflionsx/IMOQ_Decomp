// The C library's math functions (MSL), only what the game's code uses so far.
#ifndef MATH_H
#define MATH_H

extern "C" {
double fabs(double x);
double atan2(double y, double x);
float sinf(float x);
float cosf(float x);
}

#endif
