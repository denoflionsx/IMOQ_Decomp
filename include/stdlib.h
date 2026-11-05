// The C library's general utilities (MSL), only what the game's code uses so far.
#ifndef STDLIB_H
#define STDLIB_H

#ifdef __cplusplus
extern "C" {
#endif
int abs(int n);
int rand(void);
void srand(unsigned int seed);
void abort(void);
#ifdef __cplusplus
}
#endif

#endif
